"""Batch bounded control-flow traces of untracked direct-call targets."""

import argparse
from bisect import bisect_right
from collections import Counter
import json
from pathlib import Path
import struct

from dwarf1 import inventory
from function_context import jump_target
from leaf_candidates import RETURN, control_transfer
from match import Elf
from trace_range import read_jump_table, syscall_stub, trace


def jump_wrapper(elf, address, stop):
    if stop - address < 20:
        return None
    allocate, save, restore, jump, slot = struct.unpack("<5I", elf.code(address, 20))
    if ((allocate, save, restore, slot) != (0x27BDFFF0, 0xFFBF0000, 0xDFBF0000, 0x27BD0010)
            or jump >> 26 != 2):
        return None
    destination = jump_target(jump, address + 12)
    if address <= destination < stop:
        return None
    try:
        elf.code(destination, 4)
    except ValueError:
        return None
    return {"size": 20, "jump_address": hex(address + 12), "target": hex(destination),
            "jump_delay_slot_word": "0x27bd0010"}


def scan(elf, calls, max_words, reviewed=None):
    digest = elf.sha256
    if calls["sha256"] != digest:
        raise ValueError("call inventory is for a different executable revision")
    reviewed_by_entry = {}
    reviewed_entries = {}
    syscall_by_entry = {}
    if reviewed is not None:
        if reviewed["sha256"] != digest:
            raise ValueError("reviewed jump tables are for a different executable revision")
        for table in reviewed["tables"]:
            entry = int(table["entry"], 0)
            if entry in reviewed_by_entry:
                raise ValueError(f"duplicate reviewed jump table for {entry:#x}")
            reviewed_by_entry[entry] = table
        for item in reviewed.get("external_entries", []):
            address = int(item["address"], 0)
            if address in reviewed_entries:
                raise ValueError(f"duplicate reviewed external entry at {address:#x}")
            ret, slot, _ = struct.unpack("<3I", elf.code(address - 8, 12))
            if ret != RETURN or control_transfer(slot):
                raise ValueError(f"reviewed entry at {address:#x} does not follow a return delay slot")
            reviewed_entries[address] = item["evidence"]
        for item in reviewed.get("syscall_continuations", []):
            entry, site = int(item["entry"], 0), int(item["site"], 0)
            if entry in syscall_by_entry:
                raise ValueError(f"duplicate reviewed syscall for {entry:#x}")
            load, syscall = struct.unpack("<2I", elf.code(site - 4, 8))
            selector = (load & 0x7FFF) - (load & 0x8000)
            if load >> 16 != 0x2403 or syscall != 0xC or selector != item["selector_immediate"]:
                raise ValueError(f"reviewed syscall selector does not match at {site:#x}")
            syscall_by_entry[entry] = (site, item)
    known = {int(item["address"], 16) for item in inventory(elf)["functions"]}
    targets = calls["targets"]
    indexed_entries = known | {
        int(item["address"], 16) for item in targets if item["file_backed_executable_mapping"]
    }
    starts = sorted(indexed_entries)
    results = []
    stubs = []
    wrappers = []
    for target in targets:
        address = int(target["address"], 16)
        if address in known or not target["file_backed_executable_mapping"]:
            continue
        following = bisect_right(starts, address)
        stop = address + 4 * max_words
        if following < len(starts):
            stop = min(stop, starts[following])
        for kind, _, virtual, _, file_size, _, flags, _ in elf.segments:
            if kind == 1 and flags & 1 and virtual <= address < virtual + file_size:
                stop = min(stop, (virtual + file_size) & ~3)
        table = reviewed_by_entry.pop(address, None)
        jump_tables = {}
        if table is not None:
            site, base = int(table["site"], 0), int(table["base"], 0)
            jump_tables[site] = read_jump_table(elf, base, table["count"], address, stop)
        reviewed_syscall = syscall_by_entry.pop(address, None)
        result = trace(elf, address, stop, indexed_entries, jump_tables, reviewed_entries,
                       [reviewed_syscall[0]] if reviewed_syscall else ())
        if reviewed_syscall:
            result["reviewed_syscall"] = reviewed_syscall[1]
        if table is not None:
            result["reviewed_jump_table"] = {
                **table, "distinct_targets": len(jump_tables[site]),
            }
        results.append({"call_sites": target["call_sites"], **result})
        stub = syscall_stub(elf, address, stop)
        if stub:
            stubs.append({"entry": hex(address), "call_sites": target["call_sites"], **stub})
        wrapper = jump_wrapper(elf, address, stop)
        if wrapper:
            wrappers.append({"entry": hex(address), "call_sites": target["call_sites"],
                             "target_is_indexed_entry": int(wrapper["target"], 16) in indexed_entries,
                             **wrapper})
    if reviewed_by_entry:
        raise ValueError("a reviewed jump table has no corresponding untracked call target")
    if syscall_by_entry:
        raise ValueError("a reviewed syscall has no corresponding untracked call target")
    used_reviewed_entries = {
        int(edge["target"], 16) for item in results for edge in item["edges"]
        if edge["type"] == "jump-to-reviewed-entry"
    }
    if reviewed_entries.keys() - used_reviewed_entries:
        raise ValueError("a reviewed external entry has no traced out-of-window jump")
    size_candidates = [item for item in results if item["candidate_size"] is not None]
    tail_candidates = [item for item in results if item["tail_transfer_candidate_size"] is not None]
    gapped_candidates = [item for item in results if item["gapped_return_candidate"]]
    break_candidates = [item for item in results if item["break_return_candidate"]]
    cycle_candidates = [item for item in results if item["closed_cycle_candidate"]]
    indirect_candidates = [item for item in results if item["indirect_exit_candidate"]]
    blockers = Counter(
        issue["reason"] for item in results for issue in item["unresolved"]
    )
    report = {
        "sha256": digest,
        "traced_targets": len(results),
        "candidate_ranges": len(size_candidates),
        "candidate_bytes": sum(item["candidate_size"] for item in size_candidates),
        "tail_transfer_candidates": len(tail_candidates),
        "tail_transfer_candidate_bytes": sum(
            item["tail_transfer_candidate_size"] for item in tail_candidates
        ),
        "gapped_return_candidates": len(gapped_candidates),
        "gapped_return_reachable_bytes": sum(
            4 * item["reachable_words"] for item in gapped_candidates
        ),
        "break_return_candidates": len(break_candidates),
        "break_return_reachable_bytes": sum(
            4 * item["reachable_words"] for item in break_candidates
        ),
        "closed_cycle_candidates": len(cycle_candidates),
        "closed_cycle_reachable_bytes": sum(
            4 * item["reachable_words"] for item in cycle_candidates
        ),
        "indirect_exit_candidates": len(indirect_candidates),
        "indirect_exit_reachable_bytes": sum(
            4 * item["reachable_words"] for item in indirect_candidates
        ),
        "syscall_stub_candidates": len(stubs),
        "syscall_stub_bytes": sum(item["size"] for item in stubs),
        "syscall_stubs": stubs,
        "jump_wrapper_candidates": len(wrappers),
        "jump_wrapper_bytes": sum(item["size"] for item in wrappers),
        "jump_wrappers": wrappers,
        "unresolved_edge_counts": dict(blockers),
        "traces": results,
    }
    if reviewed_entries:
        report["reviewed_external_entries"] = [
            {"address": hex(address), "evidence": evidence}
            for address, evidence in reviewed_entries.items()
        ]
    if any("reviewed_syscall" in item for item in results):
        conditional_sizes = [item["syscall_continuation_candidate_size"] for item in results
                             if item.get("syscall_continuation_candidate_size")]
        report["syscall_continuation_candidates"] = len(conditional_sizes)
        report["syscall_continuation_candidate_bytes"] = sum(conditional_sizes)
    return report


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--calls", type=Path, required=True)
    parser.add_argument("--max-words", type=int, default=512)
    parser.add_argument("--reviewed-jump-tables", type=Path)
    args = parser.parse_args()
    if args.max_words < 2:
        parser.error("--max-words must be at least two")
    try:
        calls = json.loads(args.calls.read_text(encoding="utf-8-sig"))
        reviewed = (json.loads(args.reviewed_jump_tables.read_text(encoding="utf-8-sig"))
                    if args.reviewed_jump_tables else None)
        print(json.dumps(scan(Elf(args.elf), calls, args.max_words, reviewed), indent=2))
    except (OSError, KeyError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
