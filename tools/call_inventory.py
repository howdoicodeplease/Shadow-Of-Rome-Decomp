"""Count direct calls and rank call targets absent from DWARF ranges."""

import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import struct

from dwarf1 import inventory
from function_context import function_index, outgoing_calls
from match import Elf


def scan(elf):
    debug = inventory(elf)
    ranges = debug["functions"]
    index = function_index(ranges)
    seen = set()
    totals = Counter()
    known_targets = Counter()
    outside = defaultdict(list)
    for function in ranges:
        start = int(function["address"], 16)
        for call in outgoing_calls(elf.code(start, function["size"]), start, *index):
            site = call["address"]
            if site in seen:
                continue
            seen.add(site)
            totals[call["status"]] += 1
            if call["status"] == "entry":
                known_targets[call["target"]] += 1
            if call["status"] == "outside-inventory":
                outside[call["target"]].append({
                    "site": site, "function_address": function["address"],
                    "function_names": function["names"],
                })
    targets = []
    for address, sites in sorted(outside.items(), key=lambda item: (
        -len(item[1]), int(item[0], 16)
    )):
        try:
            elf.code(int(address, 16), 4)
            executable_mapping = True
        except ValueError:
            executable_mapping = False
        targets.append({"address": address, "call_sites": len(sites),
                        "file_backed_executable_mapping": executable_mapping,
                        "callers": sites})
    return {"sha256": debug["sha256"], "scanned_ranges": len(ranges),
            "direct_call_sites": len(seen), "site_counts": dict(totals),
            "dwarf_entry_call_counts": dict(sorted(
                known_targets.items(), key=lambda item: int(item[0], 16)
            )),
            "outside_targets": len(targets), "targets": targets}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    args = parser.parse_args()
    try:
        print(json.dumps(scan(Elf(args.elf)), indent=2))
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
