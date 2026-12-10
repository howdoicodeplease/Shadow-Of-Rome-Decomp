"""Read file-backed arrays recorded as function pointers in legacy DWARF."""

import argparse
from collections import Counter
import json
from pathlib import Path
import struct

from dwarf1 import absolute_variables, inventory
from match import Elf
from type_layout import layout


def scan(elf, direct_calls=None):
    report = inventory(elf)
    if direct_calls is not None and direct_calls["sha256"] != report["sha256"]:
        raise ValueError("direct-call inventory is for a different executable revision")
    by_address = {int(item["address"], 16): item["names"] for item in report["functions"]}
    debug = elf.section_data(elf.sections[elf.names.index(".debug")])
    arrays = {}
    tables = {}
    for address, variable in absolute_variables(debug):
        variable_type = variable["type"]
        target = variable_type.get("type_reference", {})
        if variable_type.get("modifiers") or target.get("tag") != "0x1":
            continue
        offset = target["offset"]
        if offset not in arrays:
            arrays[offset] = layout(debug, int(offset, 16))["array"]
        array = arrays[offset]
        dimensions = array.get("dimensions", [])
        element = array.get("element_type", {})
        if (len(dimensions) != 1 or element.get("modifiers") != ["pointer"]
                or element.get("type_reference", {}).get("tag") != "0x15"
                or array.get("recorded_stride_bits", 32) != 32):
            continue
        count = dimensions[0]["element_count"]
        if not count or address % 4:
            continue
        lower = dimensions[0]["lower"]
        key = (address, lower, count)
        if key not in tables:
            try:
                words = elf.loaded_bytes(address, count * 4)
            except ValueError:
                continue
            entries = []
            for index, (word,) in enumerate(struct.iter_unpack("<I", words)):
                names = by_address.get(word, [])
                entries.append({"index": lower + index, "address": hex(address + index * 4),
                                "value": hex(word), "target_names": names,
                                "status": "dwarf-entry" if names else "zero" if word == 0 else "other"})
            tables[key] = {"address": hex(address), "variable_records": [], "entries": entries}
        tables[key]["variable_records"].append({
            "name": variable["name"], "record_offset": variable["record_offset"],
            "array_record_offset": offset,
        })
    ordered = [tables[key] for key in sorted(tables)]
    counts = Counter(item["status"] for table in ordered for item in table["entries"])
    result = {"sha256": report["sha256"], "file_backed_tables": len(ordered),
              "entry_counts": dict(counts), "tables": ordered}
    if direct_calls is not None:
        direct_targets = direct_calls["dwarf_entry_call_counts"]
        typed_targets = Counter(
            item["value"] for table in ordered for item in table["entries"]
            if item["status"] == "dwarf-entry"
        )
        table_only = [
            {"address": address, "names": by_address[int(address, 16)], "table_slots": slots}
            for address, slots in sorted(typed_targets.items(), key=lambda item: (
                -item[1], int(item[0], 16)
            ))
            if address not in direct_targets
        ]
        result["distinct_typed_targets"] = len(typed_targets)
        result["typed_targets_without_direct_calls"] = len(table_only)
        result["table_targets_without_direct_calls"] = table_only
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--calls", type=Path)
    args = parser.parse_args()
    try:
        direct_calls = (json.loads(args.calls.read_text(encoding="utf-8-sig"))
                        if args.calls else None)
        print(json.dumps(scan(Elf(args.elf), direct_calls), indent=2))
    except (OSError, KeyError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
