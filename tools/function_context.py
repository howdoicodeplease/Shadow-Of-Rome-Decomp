"""Inspect DWARF function ranges and direct MIPS J/JAL references."""

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import json
from pathlib import Path
import struct
import subprocess
import tempfile

from dwarf1 import inventory, line_rows, subprogram
from match import Elf
from pilot_sample import sample_groups
from r5900 import disassemble


def jump_target(word, pc):
    return ((pc + 4) & 0xF0000000) | ((word & 0x03FFFFFF) << 2)


def function_index(ranges):
    entries = defaultdict(set)
    starts = []
    ends = []
    for item in ranges:
        start = int(item["address"], 16)
        entries[start].update(item["names"])
        end = start + item["size"]
        if ends and start <= ends[-1]:
            ends[-1] = max(ends[-1], end)
        else:
            starts.append(start)
            ends.append(end)
    return entries, starts, ends


def outgoing_calls(code, start, entries, interval_starts, interval_ends):
    calls = []
    for index, (word,) in enumerate(struct.iter_unpack("<I", code)):
        if word >> 26 != 3:
            continue
        pc = start + index * 4
        target = jump_target(word, pc)
        entry_names = entries.get(target)
        interval = bisect_right(interval_starts, target) - 1
        inside = interval >= 0 and target < interval_ends[interval]
        status = "entry" if entry_names else "interior" if inside else "outside-inventory"
        calls.append({"address": hex(pc), "target": hex(target), "status": status,
                      "target_names": sorted(entry_names or ())})
    return calls


def indirect_calls(code, start, disassembly):
    calls = []
    for index, (word,) in enumerate(struct.iter_unpack("<I", code)):
        source = (word >> 21) & 31
        link = (word >> 11) & 31
        if word >> 26 == 0 and word & 63 == 9 and link:
            calls.append({
                "address": hex(start + index * 4),
                "source_register": source,
                "link_register": link,
                "preceding_instructions": disassembly[max(0, index - 2):index],
                "instruction": disassembly[index],
            })
    return calls


def add_table_context(report, typed_tables, table_references, summary):
    if any(source is not None and source["sha256"] != report["sha256"]
           for source in (typed_tables, table_references)):
        raise ValueError("table evidence is for a different executable revision")
    incoming = defaultdict(list)
    outgoing = defaultdict(list)
    if typed_tables is not None:
        for table in typed_tables["tables"]:
            names = sorted({item["name"] for item in table["variable_records"]})
            for entry in table["entries"]:
                if entry["status"] == "dwarf-entry":
                    incoming[entry["value"]].append({
                        "table_address": table["address"], "table_names": names,
                        "slot_address": entry["address"], "index": entry["index"],
                    })
    if table_references is not None:
        for reference in table_references["references"]:
            outgoing[reference["function_address"]].append(reference)

    for item in report["functions"]:
        address = item["address"]
        if typed_tables is not None:
            if summary:
                item["typed_incoming_slot_count"] = len(incoming[address])
            else:
                item["typed_incoming_slots"] = incoming[address]
        if table_references is not None:
            if summary:
                item["typed_table_address_site_count"] = len(outgoing[address])
                item["typed_table_indexed_call_count"] = sum(
                    any(key in reference for key in ("adjacent_indexed_call", "gapped_indexed_call",
                                                       "interleaved_indexed_call"))
                    for reference in outgoing[address]
                )
            else:
                item["typed_outgoing_table_references"] = outgoing[address]


def add_data_context(report, gp_references, absolute_references, summary):
    if any(source is not None and source["sha256"] != report["sha256"]
           for source in (gp_references, absolute_references)):
        raise ValueError("data evidence is for a different executable revision")
    by_function = defaultdict(dict)
    if gp_references is not None:
        targets = {item["address"]: item for item in gp_references["targets"]}
        for reference in gp_references["references"]:
            target = targets[reference["target_if_declared_gp"]]
            by_function[reference["function_address"]][reference["site"], "gp-relative"] = {
                "method": "gp-relative", "site": reference["site"],
                "instruction": reference["instruction"], "address": target["address"],
                "storage": target["storage"], "assumed_gp": gp_references["declared_gp"],
                "variable_names": sorted({
                    item["name"] for item in target["variables_at_address"]
                }),
            }
    if absolute_references is not None:
        for reference in absolute_references["references"]:
            by_function[reference["function_address"]][reference["site"], "adjacent-lui"] = {
                "method": "adjacent-lui", "site": reference["site"],
                "instruction": reference["instruction"], "address": reference["address"],
                "storage": reference["storage"], "variable_names": reference["variable_names"],
                "lui_site": reference["lui_site"],
            }
    for item in report["functions"]:
        evidence = by_function[item["address"]]
        entries = [evidence[key] for key in sorted(evidence, key=lambda key: (int(key[0], 16), key[1]))]
        if summary:
            item["data_reference_counts"] = dict(Counter(entry["method"] for entry in entries))
            item["data_references_with_names"] = sum(bool(entry["variable_names"]) for entry in entries)
        else:
            item["data_references"] = entries


def context(elf, names, addresses, pilot_ranges, objdump):
    ranges = inventory(elf)["functions"]
    requested_names = set(names)
    requested_addresses = set(addresses)
    selected = [
        item for item in ranges if requested_names.intersection(item["names"])
        or int(item["address"], 16) in requested_addresses
        or (int(item["address"], 16), item["size"]) in pilot_ranges
    ]
    missing = set(names).difference(name for item in selected for name in item["names"])
    if missing:
        raise ValueError("no mapped DWARF range for " + ", ".join(sorted(missing)))
    missing_addresses = requested_addresses.difference(
        int(item["address"], 16) for item in selected
    )
    if missing_addresses:
        raise ValueError("no mapped DWARF range at " +
                         ", ".join(hex(address) for address in sorted(missing_addresses)))
    if pilot_ranges.difference((int(item["address"], 16), item["size"]) for item in selected):
        raise ValueError("a pilot range does not match the DWARF boundaries")
    targets = {}
    for item in selected:
        start = int(item["address"], 16)
        item["direct_references"] = []
        targets.setdefault(start, []).append(item)

    entries, interval_starts, interval_ends = function_index(ranges)
    for item in ranges:
        start = int(item["address"], 16)
        code = elf.code(start, item["size"])
        for index, (word,) in enumerate(struct.iter_unpack("<I", code)):
            opcode = word >> 26
            if opcode not in (2, 3):
                continue
            pc = start + 4 * index
            target = jump_target(word, pc)
            for destination in targets.get(target, ()):
                destination["direct_references"].append({
                    "address": hex(pc),
                    "instruction": "jal" if opcode == 3 else "j",
                    "source_range": item["address"],
                    "source_names": item["names"],
                })

    line_data = elf.section_data(elf.sections[elf.names.index(".line")]) if ".line" in elf.names else None
    debug_data = elf.section_data(elf.sections[elf.names.index(".debug")]) if objdump else None
    with tempfile.TemporaryDirectory(prefix="ps2-context-") as directory:
        for item in selected:
            start = int(item["address"], 16)
            code = elf.code(start, item["size"])
            outgoing = outgoing_calls(code, start, entries, interval_starts, interval_ends)
            if objdump:
                item["disassembly"] = disassemble(objdump, directory, code, start)
                item["indirect_calls"] = indirect_calls(code, start, item["disassembly"])
                item["outgoing_direct_calls"] = outgoing
                codewarrior = any(unit["producer"] == "MW MIPS C Compiler"
                                  for unit in item["compilation_units"])
                item["subprograms"] = [
                    subprogram(debug_data, int(offset, 16), codewarrior=codewarrior,
                               include_locals=True)
                    for offset in item["subprogram_offsets"]
                ]
            else:
                item["direct_reference_count"] = len(item.pop("direct_references"))
                item["outgoing_direct_call_counts"] = dict(Counter(
                    call["status"] for call in outgoing
                ))
                item["indirect_call_count"] = sum(
                    word >> 26 == 0 and word & 63 == 9 and bool((word >> 11) & 31)
                    for word, in struct.iter_unpack("<I", code)
                )
            item["source_lines"] = []
            if line_data is not None:
                for unit in item["compilation_units"]:
                    if unit["line_offset"] is None:
                        continue
                    rows = [
                        {"address": hex(pc), "line": line, "column": column}
                        for pc, line, column in line_rows(line_data, unit["line_offset"])
                        if start <= pc < start + item["size"]
                    ]
                    if rows:
                        if objdump:
                            item["source_lines"].append({"source": unit["source"], "rows": rows})
                        else:
                            lines = {row["line"] for row in rows}
                            item["source_lines"].append({
                                "source": unit["source"], "row_count": len(rows),
                                "distinct_lines": len(lines), "minimum_line": min(lines),
                                "maximum_line": max(lines),
                            })
    return {"sha256": elf.sha256, "scanned_dwarf_ranges": len(ranges),
            "functions": selected}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--objdump", type=Path)
    parser.add_argument("--summary", action="store_true", help="omit disassembly and individual rows")
    parser.add_argument("names", nargs="*")
    parser.add_argument("--address", action="append", default=[], type=lambda value: int(value, 0))
    parser.add_argument("--pilot", type=Path, help="select ranges from a pilot sample JSON")
    parser.add_argument("--typed-tables", type=Path, help="include incoming typed table slots")
    parser.add_argument("--table-references", type=Path, help="include outgoing table references")
    parser.add_argument("--gp-references", type=Path, help="include GP-relative data references")
    parser.add_argument("--absolute-references", type=Path, help="include absolute data references")
    args = parser.parse_intermixed_args()
    if not (args.objdump or args.summary):
        parser.error("--objdump is required unless --summary is selected")
    try:
        elf = Elf(args.elf)
        pilot_ranges = set()
        if args.pilot:
            pilot = json.loads(args.pilot.read_text(encoding="utf-8-sig"))
            if pilot["sha256"] != elf.sha256:
                raise ValueError("pilot sample is for a different executable revision")
            groups = sample_groups(pilot)
            pilot_ranges = {
                (int(item["address"], 16), item["size"])
                for group in groups for item in group["sample"]
            }
        if not (args.names or args.address or pilot_ranges):
            parser.error("supply a function name, --address, or --pilot")
        objdump = None if args.summary else args.objdump.resolve()
        report = context(elf, args.names, args.address, pilot_ranges, objdump)
        typed_tables = (json.loads(args.typed_tables.read_text(encoding="utf-8-sig"))
                        if args.typed_tables else None)
        table_references = (
            json.loads(args.table_references.read_text(encoding="utf-8-sig"))
            if args.table_references else None
        )
        if typed_tables is not None or table_references is not None:
            add_table_context(report, typed_tables, table_references, args.summary)
        gp_references = (json.loads(args.gp_references.read_text(encoding="utf-8-sig"))
                         if args.gp_references else None)
        absolute_references = (
            json.loads(args.absolute_references.read_text(encoding="utf-8-sig"))
            if args.absolute_references else None
        )
        if gp_references is not None or absolute_references is not None:
            add_data_context(report, gp_references, absolute_references, args.summary)
        print(json.dumps(report, indent=2))
    except (OSError, KeyError, ValueError, subprocess.SubprocessError) as error:
        parser.exit(2, f"error: {error}\n")
