"""Group byte-identical DWARF ranges to avoid redundant analysis."""

import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path

from dwarf1 import inventory
from match import Elf


def duplicates(elf):
    report = inventory(elf)
    by_code = defaultdict(list)
    for item in report["functions"]:
        code = elf.code(int(item["address"], 16), item["size"])
        by_code[code].append(item)
    groups = [
        {"sha256": hashlib.sha256(code).hexdigest(), "size": len(code),
         "ranges": items}
        for code, items in by_code.items() if len(items) > 1
    ]
    groups.sort(key=lambda group: (
        -(len(group["ranges"]) - 1) * group["size"],
        int(group["ranges"][0]["address"], 16),
    ))
    return {
        "sha256": report["sha256"],
        "total_ranges": report["function_ranges"],
        "duplicate_groups": len(groups),
        "ranges_in_duplicate_groups": sum(len(group["ranges"]) for group in groups),
        "extra_ranges": sum(len(group["ranges"]) - 1 for group in groups),
        "extra_range_bytes": sum(
            (len(group["ranges"]) - 1) * group["size"] for group in groups
        ),
        "groups": groups,
    }


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    args = parser.parse_args()
    print(json.dumps(duplicates(Elf(args.elf)), indent=2))
