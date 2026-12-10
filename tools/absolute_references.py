"""Find adjacent high-address loads and memory accesses to named variables."""

import argparse
from collections import Counter
import json
from pathlib import Path
import struct

from dwarf1 import inventory
from gp_references import MEMORY_OPS
from match import Elf


def scan(elf, variables):
    report = inventory(elf)
    if variables["sha256"] != report["sha256"]:
        raise ValueError("variable inventory is for a different executable revision")
    known = {
        int(item["address"], 16): item
        for item in variables["locations"] if item["storage"] in ("file-backed", "zero-fill")
    }
    references = {}
    for function in report["functions"]:
        start = int(function["address"], 16)
        previous = 0
        for index, (word,) in enumerate(struct.iter_unpack("<I", elf.code(start, function["size"]))):
            operation = MEMORY_OPS.get(word >> 26)
            base = (word >> 21) & 31
            if operation and base and previous >> 21 == 0x1E0 and (previous >> 16) & 31 == base:
                displacement = (word & 0x7FFF) - (word & 0x8000)
                address = (((previous & 0xFFFF) << 16) + displacement) & 0xFFFFFFFF
                item = known.get(address)
                if item:
                    site = start + index * 4
                    references.setdefault(site, {
                        "site": hex(site), "lui_site": hex(site - 4), "instruction": operation,
                        "address": item["address"], "storage": item["storage"],
                        "variable_names": sorted({variable["name"] for variable in item["variables"]}),
                        "function_address": function["address"], "function_names": function["names"],
                    })
            previous = word
    return {"sha256": report["sha256"], "scanned_ranges": report["function_ranges"],
            "sites": len(references),
            "distinct_addresses": len({item["address"] for item in references.values()}),
            "site_storage_counts": dict(Counter(item["storage"] for item in references.values())),
            "references": [references[site] for site in sorted(references)]}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--variables", required=True, type=Path)
    args = parser.parse_args()
    try:
        variables = json.loads(args.variables.read_text(encoding="utf-8-sig"))
        print(json.dumps(scan(Elf(args.elf), variables), indent=2))
    except (OSError, KeyError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
