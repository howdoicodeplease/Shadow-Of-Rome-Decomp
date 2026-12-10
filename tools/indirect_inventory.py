"""Count indirect calls and a common two-load dispatch pattern."""

import argparse
from collections import Counter
import json
from pathlib import Path
import struct

from dwarf1 import inventory
from match import Elf


def is_word_load(word, base, destination):
    return word >> 26 == 0x23 and (word >> 21) & 31 == base and (word >> 16) & 31 == destination


def scan(elf):
    report = inventory(elf)
    seen = set()
    sites = []
    registers = Counter()
    offsets = Counter()
    for function in report["functions"]:
        start = int(function["address"], 16)
        words = [word for word, in struct.iter_unpack("<I", elf.code(start, function["size"]))]
        for index, word in enumerate(words):
            link = (word >> 11) & 31
            if word >> 26 != 0 or word & 63 != 9 or not link:
                continue
            address = start + index * 4
            if address in seen:
                continue
            seen.add(address)
            source = (word >> 21) & 31
            registers[source] += 1
            site = {"address": hex(address), "function_address": function["address"],
                    "source_register": source, "link_register": link}
            if (index >= 2 and is_word_load(words[index - 2], 4, source)
                    and words[index - 2] & 0xFFFF == 0
                    and is_word_load(words[index - 1], source, source)):
                operand = words[index - 1] & 0xFFFF
                offset = (operand & 0x7FFF) - (operand & 0x8000)
                site["two_load_offset"] = offset
                offsets[offset] += 1
            sites.append(site)
    return {"sha256": report["sha256"], "scanned_ranges": report["function_ranges"],
            "indirect_calls": len(sites), "source_register_counts": dict(registers),
            "two_load_calls": sum(offsets.values()),
            "two_load_offset_counts": dict(sorted(offsets.items())), "sites": sites}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    args = parser.parse_args()
    print(json.dumps(scan(Elf(args.elf)), indent=2))
