"""Find aligned data words equal to exact DWARF function entries."""

import argparse
from bisect import bisect_right
from collections import defaultdict
import json
from pathlib import Path
import struct

from dwarf1 import absolute_variables, inventory
from function_context import function_index
from match import Elf


def scan(elf):
    debug = inventory(elf)
    entries, starts, ends = function_index(debug["functions"])
    sites = {}
    for kind, offset, virtual, _, file_size, _, _, _ in elf.segments:
        if kind != 1:
            continue
        aligned = (virtual + 3) & ~3
        size = (virtual + file_size - aligned) & ~3
        if size <= 0:
            continue
        words = elf.read(offset + aligned - virtual, size)
        for index, (target,) in enumerate(struct.iter_unpack("<I", words)):
            if target not in entries:
                continue
            address = aligned + index * 4
            interval = bisect_right(starts, address) - 1
            if interval >= 0 and address < ends[interval]:
                continue
            if address in sites and sites[address] != target:
                raise ValueError(f"ambiguous file-backed pointer word at {address:#x}")
            sites[address] = target
    variables = defaultdict(set)
    data = elf.section_data(elf.sections[elf.names.index(".debug")])
    for address, variable in absolute_variables(data, sites):
        variables[address].add(variable["name"])
    references = [
        {"address": hex(address), "target": hex(target), "target_names": sorted(entries[target]),
         "variables_at_address": sorted(variables[address])}
        for address, target in sorted(sites.items())
    ]
    return {"sha256": debug["sha256"], "candidate_words": len(sites),
            "distinct_targets": len(set(sites.values())),
            "sites_with_named_variable": sum(bool(item["variables_at_address"]) for item in references),
            "references": references}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    args = parser.parse_args()
    try:
        print(json.dumps(scan(Elf(args.elf)), indent=2))
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
