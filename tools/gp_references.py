"""List MIPS load/store displacements based on the ELF's declared $gp."""

import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import struct

from dwarf1 import absolute_variables, inventory
from match import Elf


MEMORY_OPS = {
    0x1A: "ldl", 0x1B: "ldr", 0x1E: "lq", 0x1F: "sq",
    0x20: "lb", 0x21: "lh", 0x22: "lwl", 0x23: "lw",
    0x24: "lbu", 0x25: "lhu", 0x26: "lwr", 0x27: "lwu",
    0x28: "sb", 0x29: "sh", 0x2A: "swl", 0x2B: "sw",
    0x2C: "sdl", 0x2D: "sdr", 0x2E: "swr", 0x31: "lwc1",
    0x36: "lqc2", 0x37: "ld", 0x39: "swc1", 0x3E: "sqc2", 0x3F: "sd",
}


def storage(elf, address):
    segments = [
        (offset + address - virtual, address - virtual < file_size)
        for kind, offset, virtual, _, file_size, memory_size, _, _ in elf.segments
        if kind == 1 and virtual <= address < virtual + memory_size
    ]
    if len(segments) != 1:
        return {"storage": "unmapped" if not segments else "ambiguous"}
    offset, file_backed = segments[0]
    if file_backed:
        return {"storage": "file-backed", "file_offset": hex(offset)}
    return {"storage": "zero-fill"}


def references(elf):
    records = elf.register_info()
    if len(records) != 1:
        raise ValueError("expected one MIPS .reginfo record")
    gp = int(records[0]["gp_value"], 16)
    report = inventory(elf)
    matches = []
    sites = set()
    targets = Counter()
    for item in report["functions"]:
        start = int(item["address"], 16)
        code = elf.code(start, item["size"])
        for index, (word,) in enumerate(struct.iter_unpack("<I", code)):
            operation = MEMORY_OPS.get(word >> 26)
            if operation is None or (word >> 21) & 31 != 28:
                continue
            site = start + index * 4
            if site in sites:
                continue
            sites.add(site)
            offset = (word & 0x7FFF) - (word & 0x8000)
            target = (gp + offset) & 0xFFFFFFFF
            targets[hex(target)] += 1
            matches.append({"site": hex(site), "function_address": item["address"],
                            "function_names": item["names"], "instruction": operation,
                            "offset": offset, "target_if_declared_gp": hex(target)})
    locations = [
        {"address": address, "site_count": count, **storage(elf, int(address, 16))}
        for address, count in sorted(targets.items(), key=lambda item: int(item[0], 16))
    ]
    debug = elf.section_data(elf.sections[elf.names.index(".debug")])
    variables = defaultdict(list)
    for address, variable in absolute_variables(debug, {int(address, 16) for address in targets}):
        variables[hex(address)].append(variable)
    for location in locations:
        location["variables_at_address"] = variables.get(location["address"], [])
    return {"sha256": report["sha256"], "declared_gp": hex(gp),
            "scanned_ranges": report["function_ranges"], "sites": len(matches),
            "unique_targets": len(targets), "target_site_counts": dict(targets),
            "storage_counts": dict(Counter(item["storage"] for item in locations)),
            "targets_with_variable_records": len(variables),
            "targets": locations,
            "references": matches}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    args = parser.parse_args()
    try:
        print(json.dumps(references(Elf(args.elf)), indent=2))
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
