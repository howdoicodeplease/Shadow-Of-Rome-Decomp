"""Inventory recorded aggregate return types in legacy DWARF."""

import argparse
from collections import Counter
import json
from pathlib import Path
import struct

from dwarf1 import inventory, record, subprogram
from match import Elf
from pilot_sample import sample_groups


def scan(elf, pilot=None):
    report = inventory(elf)
    if pilot is not None and pilot["sha256"] != report["sha256"]:
        raise ValueError("pilot sample is for a different executable revision")
    selected = {
        item["address"] for group in sample_groups(pilot) for item in group["sample"]
    } if pilot is not None else set()
    debug = elf.section_data(elf.sections[elf.names.index(".debug")])
    sizes = {}
    signatures = []
    for function in report["functions"]:
        for offset in function["subprogram_offsets"]:
            item = subprogram(debug, int(offset, 16))
            result_type = item["return_type"]
            reference = result_type.get("type_reference", {})
            if result_type.get("modifiers") or reference.get("tag") not in ("0x2", "0x13", "0x17"):
                continue
            type_offset = reference["offset"]
            if type_offset not in sizes:
                _, _, attributes = record(debug, int(type_offset, 16))
                sizes[type_offset] = attributes.get(0xB6)
            signatures.append({
                "address": function["address"], "size": function["size"],
                "name": item["name"], "linkage_name": item["linkage_name"],
                "return_type": reference, "recorded_return_bytes": sizes[type_offset],
            })
    signatures.sort(key=lambda item: (item["size"], int(item["address"], 16)))
    counts = Counter(
        str(size) if size is not None else "unrecorded"
        for size in (item["recorded_return_bytes"] for item in signatures)
    )
    return {"sha256": report["sha256"], "scanned_ranges": report["function_ranges"],
            "aggregate_return_records": len(signatures),
            "return_size_counts": dict(counts),
            "pilot_aggregate_returns": [item for item in signatures if item["address"] in selected],
            "signatures": signatures}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--pilot", type=Path)
    args = parser.parse_args()
    try:
        pilot = json.loads(args.pilot.read_text(encoding="utf-8-sig")) if args.pilot else None
        print(json.dumps(scan(Elf(args.elf), pilot), indent=2))
    except (OSError, KeyError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
