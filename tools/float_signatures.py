"""Inventory floating-point types in recorded DWARF function signatures."""

import argparse
from collections import Counter
import json
from pathlib import Path
import struct

from dwarf1 import inventory, subprogram
from match import Elf
from pilot_sample import sample_groups


FLOATS = {"float", "double precision float", "extended precision float"}
INTEGERS = {
    "char", "signed char", "unsigned char", "short", "signed short", "unsigned short",
    "integer", "signed integer", "unsigned integer", "long", "signed long", "unsigned long",
    "boolean",
}


def unmodified_type(type_info):
    return None if type_info.get("modifiers") else type_info.get("fundamental_type")


def scan(elf, pilot=None):
    report = inventory(elf)
    if pilot is not None and pilot["sha256"] != report["sha256"]:
        raise ValueError("pilot sample is for a different executable revision")
    pilot_addresses = {
        item["address"] for group in sample_groups(pilot)
        for item in group["sample"]
    } if pilot is not None else set()
    debug = elf.section_data(elf.sections[elf.names.index(".debug")])
    matches = []
    for function in report["functions"]:
        for offset in function["subprogram_offsets"]:
            signature = subprogram(debug, int(offset, 16))
            args = [
                unmodified_type(parameter["type"])
                for parameter in signature["formal_parameters"]
            ]
            return_type = unmodified_type(signature["return_type"])
            if return_type not in FLOATS and not FLOATS.intersection(args):
                continue
            matches.append({
                "address": function["address"], "size": function["size"],
                "name": signature["name"], "linkage_name": signature["linkage_name"],
                "float_arguments": sum(argument in FLOATS for argument in args),
                "integer_arguments": sum(argument in INTEGERS for argument in args),
                "float_return": return_type if return_type in FLOATS else None,
                "parameter_types": args,
            })
    matches.sort(key=lambda item: (item["size"], int(item["address"], 16)))
    mixed = [item for item in matches if item["float_arguments"] and item["integer_arguments"]]
    return {
        "sha256": report["sha256"], "scanned_ranges": report["function_ranges"],
        "floating_signature_records": len(matches),
        "mixed_argument_records": len(mixed),
        "float_argument_type_counts": dict(Counter(
            name for item in matches for name in item["parameter_types"] if name in FLOATS
        )),
        "pilot_floating_signatures": [item for item in matches if item["address"] in pilot_addresses],
        "signatures": matches,
    }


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
