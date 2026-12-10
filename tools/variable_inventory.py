"""Inventory named DWARF variables with recorded absolute addresses."""

import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import struct

from dwarf1 import absolute_variables
from gp_references import storage
from match import Elf


def inventory(elf, addresses=None):
    debug = elf.section_data(elf.sections[elf.names.index(".debug")])
    groups = defaultdict(list)
    for address, variable in absolute_variables(debug, addresses):
        groups[address].append(variable)
    locations = [
        {"address": hex(address), **storage(elf, address), "variables": variables}
        for address, variables in sorted(groups.items())
    ]
    return {
        "sha256": elf.sha256,
        "addresses": len(locations),
        "variable_records": sum(len(location["variables"]) for location in locations),
        "storage_counts": dict(Counter(location["storage"] for location in locations)),
        "locations": locations,
    }


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--address", action="append", type=lambda value: int(value, 0))
    args = parser.parse_args()
    try:
        addresses = set(args.address) if args.address else None
        print(json.dumps(inventory(Elf(args.elf), addresses), indent=2))
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
