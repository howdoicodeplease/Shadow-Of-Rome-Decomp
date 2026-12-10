"""Measure return delay slots and backward branches in mapped DWARF ranges."""

import argparse
from collections import Counter
import json
from pathlib import Path
import struct

from dwarf1 import inventory
from leaf_candidates import RETURN
from match import Elf
from pilot_sample import sample_groups


def is_pc_relative_branch(word):
    opcode = word >> 26
    if opcode in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17):
        return True
    if opcode == 1:
        return (word >> 16) & 31 in (0, 1, 2, 3, 16, 17, 18, 19)
    return opcode in (0x10, 0x11, 0x12) and (word >> 21) & 31 == 8 and (word >> 16) & 31 < 4


def measure(elf, function):
    address = int(function["address"], 16)
    code = elf.code(address, function["size"])
    words = [word for word, in struct.iter_unpack("<I", code)]
    metrics = Counter()
    for index, word in enumerate(words):
        if word == RETURN:
            if index + 1 == len(words):
                metrics["return_slots_outside_range"] += 1
            elif words[index + 1] == 0:
                metrics["zero_return_slots"] += 1
            else:
                metrics["nonzero_return_slots"] += 1
        if word & 0x8000 and is_pc_relative_branch(word):
            delta = (word & 0x7FFF) - 0x8000
            if 0 <= index + 1 + delta < index:
                metrics["local_backward_branches"] += 1
    return metrics


def scan(elf, pilot=None):
    report = inventory(elf)
    if pilot is not None and pilot["sha256"] != report["sha256"]:
        raise ValueError("pilot sample is for a different executable revision")
    selected = {
        (item["address"], item["size"])
        for group in sample_groups(pilot) for item in group["sample"]
    } if pilot is not None else set()
    totals = Counter()
    pilot_totals = Counter()
    for function in report["functions"]:
        metrics = measure(elf, function)
        totals.update(metrics)
        if (function["address"], function["size"]) in selected:
            pilot_totals.update(metrics)
    return {"sha256": report["sha256"], "scanned_ranges": report["function_ranges"],
            "encoded_site_counts": dict(totals), "pilot_ranges": len(selected),
            "pilot_encoded_site_counts": dict(pilot_totals)}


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
