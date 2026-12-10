"""Select a reproducible size-stratified sample of DWARF function ranges."""

import argparse
from collections import defaultdict
import json
from pathlib import Path
import struct

from dwarf1 import inventory
from match import Elf


BANDS = ((1, 32), (33, 128), (129, 512), (513, 2048), (2049, None))


def evenly_spaced(items, limit):
    count = min(limit, len(items))
    return [items[(2 * slot + 1) * len(items) // (2 * count)] for slot in range(count)]


def sample_groups(pilot):
    return [*pilot["bands"], *pilot.get("gp_supplement", []),
            *pilot.get("float_supplement", [])]


def sample(elf, report, per_band):
    bands = []
    for lower, upper in BANDS:
        eligible = sorted(
            (item for item in report["functions"]
             if lower <= item["size"] and (upper is None or item["size"] <= upper)),
            key=lambda item: (item["size"], int(item["address"], 16)),
        )
        selected = [describe(elf, item) for item in evenly_spaced(eligible, per_band)]
        bands.append({"minimum_bytes": lower, "maximum_bytes": upper,
                      "range_count": len(eligible),
                      "range_bytes": sum(item["size"] for item in eligible),
                      "sample": selected})
    return {"sha256": report["sha256"], "ranges": report["function_ranges"],
            "range_bytes": report["function_range_bytes"], "bands": bands}


def gp_sample(elf, report, gp_report, baseline, limit):
    if report["sha256"] != gp_report["sha256"]:
        raise ValueError("$gp report is for a different executable revision")
    excluded = {item["address"] for band in baseline["bands"] for item in band["sample"]}
    functions = {item["address"]: item for item in report["functions"]}
    targets = {item["address"]: item["storage"] for item in gp_report["targets"]}
    references = defaultdict(set)
    for item in gp_report["references"]:
        references[item["function_address"]].add(targets[item["target_if_declared_gp"]])

    groups = []
    for kinds in (("file-backed",), ("zero-fill",), ("file-backed", "zero-fill")):
        eligible = sorted(
            (functions[address] for address, backing in references.items()
             if backing == set(kinds) and address not in excluded),
            key=lambda item: (item["size"], int(item["address"], 16)),
        )
        groups.append({
            "storage": kinds,
            "eligible_ranges": len(eligible),
            "sample": [describe(elf, item) for item in evenly_spaced(eligible, limit)],
        })
    return groups


def float_sample(elf, report, float_report, baseline, limit):
    if report["sha256"] != float_report["sha256"]:
        raise ValueError("floating signature report is for a different executable revision")
    excluded = {item["address"] for group in sample_groups(baseline) for item in group["sample"]}
    functions = {(item["address"], item["size"]): item for item in report["functions"]}
    groups = {"mixed-arguments": {}, "floating-arguments": {}, "floating-return": {}}
    for signature in float_report["signatures"]:
        address, size = signature["address"], signature["size"]
        if address in excluded:
            continue
        if signature["float_arguments"]:
            name = "mixed-arguments" if signature["integer_arguments"] else "floating-arguments"
        else:
            name = "floating-return"
        groups[name][address] = functions[address, size]
    return [
        {"signature_group": name, "eligible_ranges": len(options),
         "sample": [describe(elf, item) for item in evenly_spaced(
             sorted(options.values(), key=lambda item: (item["size"], int(item["address"], 16))),
             limit,
         )]}
        for name, options in groups.items()
    ]


def describe(elf, item):
    code = elf.code(int(item["address"], 16), item["size"])
    direct = indirect = 0
    for (word,) in struct.iter_unpack("<I", code):
        if word >> 26 == 3:
            direct += 1
        elif word >> 26 == 0 and word & 63 == 9 and (word >> 11) & 31:
            indirect += 1
    return {**item, "instruction_words": len(code) // 4,
            "jal_sites": direct, "jalr_sites": indirect}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--per-band", type=int, default=5)
    parser.add_argument("--gp-report", type=Path, help="supplement with $gp-dependent ranges")
    parser.add_argument("--per-gp-group", type=int, default=3)
    parser.add_argument("--float-report", type=Path)
    parser.add_argument("--per-float-group", type=int, default=2)
    args = parser.parse_args()
    if min(args.per_band, args.per_gp_group, args.per_float_group) < 1:
        parser.error("sample counts must be positive")
    elf = Elf(args.elf)
    report = inventory(elf)
    result = sample(elf, report, args.per_band)
    try:
        if args.gp_report:
            result["gp_supplement"] = gp_sample(
                elf, report, json.loads(args.gp_report.read_text(encoding="utf-8-sig")),
                result, args.per_gp_group,
            )
        if args.float_report:
            result["float_supplement"] = float_sample(
                elf, report, json.loads(args.float_report.read_text(encoding="utf-8-sig")),
                result, args.per_float_group,
            )
    except (OSError, KeyError, ValueError) as error:
        parser.exit(2, f"error: {error}\n")
    print(json.dumps(result, indent=2))
