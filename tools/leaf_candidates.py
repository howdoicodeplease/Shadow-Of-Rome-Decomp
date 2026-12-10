"""Find bounded straight-line return candidates among untracked call targets."""

import argparse
from bisect import bisect_right
import json
from pathlib import Path
import struct

from call_inventory import scan
from dwarf1 import inventory
from match import Elf


RETURN = 0x03E00008


def control_transfer(word):
    opcode = word >> 26
    if opcode == 0:
        return word & 63 in (8, 9, 12, 13) or 48 <= word & 63 <= 54
    if opcode in (0x10, 0x11, 0x12, 0x13):
        return (word >> 21) & 31 == 8 or word in (0x42000018, 0x4200001F)
    return opcode in (1, 2, 3, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17)


def candidate(elf, start, stop):
    words = []
    for pc in range(start, stop, 4):
        try:
            word, = struct.unpack("<I", elf.code(pc, 4))
        except ValueError:
            break
        if words and words[-1] == RETURN:
            if control_transfer(word):
                break
            return {"size": pc + 4 - start, "return_address": hex(pc - 4),
                    "return_delay_slot_word": f"0x{word:08x}",
                    "uses_cop2": any(item >> 26 in (0x12, 0x36, 0x3E)
                                     for item in (*words, word))}
        if word != RETURN and control_transfer(word):
            break
        words.append(word)
    return None


def candidates(elf, calls, max_words):
    if calls["sha256"] != elf.sha256:
        raise ValueError("call inventory is for a different executable revision")
    known = {int(item["address"], 16) for item in inventory(elf)["functions"]}
    targets = calls["targets"]
    starts = sorted(known | {int(item["address"], 16) for item in targets})
    results = []
    for target in targets:
        address = int(target["address"], 16)
        if address in known or not target["file_backed_executable_mapping"]:
            continue
        stop = address + 4 * max_words
        following = bisect_right(starts, address)
        if following < len(starts):
            stop = min(stop, starts[following])
        result = candidate(elf, address, stop)
        if result:
            results.append({"address": target["address"], "call_sites": target["call_sites"],
                            **result})
    return {"sha256": elf.sha256, "untracked_targets": len(targets),
            "candidate_count": len(results), "candidates": results}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--calls", type=Path, help="reuse a saved direct call inventory")
    parser.add_argument("--max-words", type=int, default=64)
    args = parser.parse_args()
    if args.max_words < 2:
        parser.error("--max-words must be at least two")
    try:
        elf = Elf(args.elf)
        calls = json.loads(args.calls.read_text(encoding="utf-8-sig")) if args.calls else scan(elf)
        print(json.dumps(candidates(elf, calls, args.max_words), indent=2))
    except (OSError, KeyError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
