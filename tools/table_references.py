"""Find adjacent MIPS address constructions for known function-pointer tables."""

import argparse
from collections import defaultdict
import json
from pathlib import Path
import struct

from dwarf1 import inventory
from match import Elf


def is_index_shift(word):
    return word >> 21 == 0 and word & 0x7FF == 0x80


def indexed_call(words, first, table_register, shift=None):
    if shift is None:
        if first >= len(words):
            return False
        shift = words[first]
        first += 1
    if first + 3 >= len(words):
        return False
    add, load, call = words[first:first + 3]
    index_register = (shift >> 11) & 31
    if not index_register or index_register == table_register:
        return False
    if not is_index_shift(shift):
        return False
    operands = {(add >> 21) & 31, (add >> 16) & 31}
    if (add >> 26 or add & 0x7FF != 0x21 or (add >> 11) & 31 != table_register
            or operands != {table_register, index_register}):
        return False
    if (load >> 26 != 0x23 or (load >> 21) & 31 != table_register
            or load & 0xFFFF != 0):
        return False
    callee_register = (load >> 16) & 31
    return bool(callee_register and call == ((callee_register << 21) | 0xF809))


def address_pair(words, index):
    low = words[index]
    opcode = low >> 26
    source = (low >> 21) & 31
    destination = (low >> 16) & 31
    if index < 1 or opcode not in (9, 13) or not (source and destination):
        return None
    high_index = index - 1
    shift = None
    if is_index_shift(words[high_index]) and index >= 2:
        shift = words[high_index]
        if (shift >> 11) & 31 == source:
            return None
        high_index -= 1
    high = words[high_index]
    if high >> 21 != 0x1E0 or (high >> 16) & 31 != source:
        return None
    immediate = low & 0xFFFF
    if opcode == 9:
        immediate = (immediate & 0x7FFF) - (immediate & 0x8000)
    address = (((high & 0xFFFF) << 16) + immediate) & 0xFFFFFFFF
    return high_index, address, destination, shift


def preserves_register(word, register):
    opcode = word >> 26
    if opcode == 0 and word & 63 in (
        0, 2, 3, 4, 6, 7, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
        0x2A, 0x2B, 0x2D, 0x2F,
    ):
        return (word >> 11) & 31 != register
    if opcode in (8, 9, 10, 11, 12, 13, 14, 15, 0x18, 0x19, 0x1A, 0x1B, 0x1E,
                  0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x37):
        return (word >> 16) & 31 != register
    return opcode in (0x1F, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x3F)


def find_call(words, first, register):
    for index in range(first, min(first + 5, len(words))):
        if indexed_call(words, index, register):
            return index
        if not preserves_register(words[index], register):
            break
    return None


def references(elf, tables):
    report = inventory(elf)
    if tables["sha256"] != report["sha256"]:
        raise ValueError("typed table report is for a different executable revision")
    names = defaultdict(set)
    for item in tables["tables"]:
        names[int(item["address"], 16)].update(
            variable["name"] for variable in item["variable_records"]
        )
    sites = {}
    for item in report["functions"]:
        start = int(item["address"], 16)
        words = [word for word, in struct.iter_unpack("<I", elf.code(start, item["size"]))]
        for index, word in enumerate(words):
            pair = address_pair(words, index)
            if pair is None:
                continue
            high, address, register, shift = pair
            if address not in names:
                continue
            site = start + high * 4
            reference = sites.setdefault(site, {
                "site": hex(site), "low_instruction": "addiu" if word >> 26 == 9 else "ori",
                "table_address": hex(address), "table_names": sorted(names[address]),
                "function_address": item["address"], "function_names": item["names"],
            })
            if shift is not None:
                reference["low_address"] = hex(start + index * 4)
                if indexed_call(words, index + 1, register, shift):
                    reference["interleaved_indexed_call"] = {
                        "load_address": hex(start + (index + 2) * 4),
                        "jalr_address": hex(start + (index + 3) * 4),
                    }
                continue
            first = find_call(words, index + 1, register)
            if first is not None:
                call = {"load_address": hex(start + (first + 2) * 4),
                        "jalr_address": hex(start + (first + 3) * 4)}
                if first == index + 1:
                    reference["adjacent_indexed_call"] = call
                else:
                    reference["gapped_indexed_call"] = {
                        **call, "intervening_words": first - index - 1,
                    }
    return {"sha256": report["sha256"], "scanned_ranges": report["function_ranges"],
            "sites": len(sites),
            "tables_with_sites": len({item["table_address"] for item in sites.values()}),
            "adjacent_indexed_calls": sum("adjacent_indexed_call" in item for item in sites.values()),
            "gapped_indexed_calls": sum("gapped_indexed_call" in item for item in sites.values()),
            "interleaved_indexed_calls": sum(
                "interleaved_indexed_call" in item for item in sites.values()
            ),
            "references": [sites[site] for site in sorted(sites)]}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--tables", required=True, type=Path)
    args = parser.parse_args()
    try:
        tables = json.loads(args.tables.read_text(encoding="utf-8-sig"))
        print(json.dumps(references(Elf(args.elf), tables), indent=2))
    except (OSError, KeyError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
