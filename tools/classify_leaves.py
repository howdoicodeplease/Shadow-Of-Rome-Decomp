"""Classify surveyed leaves by instruction shape so the next generator is chosen from evidence.

survey_leaves.py keeps every short leaf that needs no address, no `gp`/`sp`
access and no coprocessor work. The simple generators already consume the
two-word shapes; this report breaks the rest down into canonical instruction
sequences so the next generator can target the largest tractable group.

Usage:

    python decomp/tools/classify_leaves.py decomp/build/next-signatures.json
"""

import argparse
import collections
import json
from pathlib import Path
import sys

LOAD_OPS = {0x20: "lb", 0x21: "lh", 0x23: "lw", 0x24: "lbu", 0x25: "lhu"}
STORE_OPS = {0x28: "sb", 0x29: "sh", 0x2B: "sw"}
ARITH_FUNCTS = {0x21: "addu", 0x23: "subu", 0x24: "and", 0x25: "or",
                0x26: "xor", 0x27: "nor", 0x2A: "slt", 0x2B: "sltu",
                0x00: "sll", 0x02: "srl", 0x03: "sra"}
IMM_OPS = {0x08: "addi", 0x09: "addiu", 0x0A: "slti", 0x0B: "sltiu",
           0x0C: "andi", 0x0D: "ori", 0x0E: "xori"}
REGISTERS = {"zero": 0, "at": 1, "v0": 2, "v1": 3, "a0": 4, "a1": 5, "a2": 6,
             "a3": 7, "t0": 8, "t1": 9, "t2": 10, "t3": 11, "t4": 12,
             "t5": 13, "t6": 14, "t7": 15, "s0": 16, "s1": 17, "s2": 18,
             "s3": 19, "s4": 20, "s5": 21, "s6": 22, "s7": 23, "t8": 24,
             "t9": 25, "k0": 26, "k1": 27, "gp": 28, "sp": 29, "fp": 30,
             "ra": 31}
A0 = 4


def shape_of(word):
    op = word >> 26
    rs = (word >> 21) & 31
    rt = (word >> 16) & 31
    rd = (word >> 11) & 31
    funct = word & 63
    if word == 0:
        return "nop"
    if op == 0 and funct == 8:
        return "jr ra" if rs == 31 else "jr"
    if op in LOAD_OPS:
        return f"{LOAD_OPS[op]}{'' if rs == A0 else 'R'}"
    if op in STORE_OPS:
        return f"{STORE_OPS[op]}{'' if rs == A0 else 'R'}"
    if op == 0x09 and rs == 0:
        return "li"
    if op in IMM_OPS:
        return "ialu"
    if op == 0:
        return ARITH_FUNCTS.get(funct, "alu")
    if op in (0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17):
        return "branch"
    if op in (0x02, 0x03):
        return "jump"
    if op == 0x11:
        return "fpu"
    if op == 0x0F:
        return "lui"
    if op == 0:
        return "alu"
    return f"op{op:x}"


def canonical(words):
    return " ".join(shape_of(word) for word in words)


def simple(words):
    return len(words) == 2 and words[0] == 0x03E00008


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("signatures")
    parser.add_argument("--top", type=int, default=25)
    parser.add_argument("--manifest", type=Path,
                        help="restrict to ranges that are not yet in this manifest")
    args = parser.parse_args()

    payload = json.load(open(args.signatures, encoding="utf-8"))
    rows = payload["signatures"] if isinstance(payload, dict) else payload
    if args.manifest:
        manifest = json.loads(args.manifest.read_text(encoding="utf-8"))
        done = {int(entry["address"], 0) for entry in manifest["functions"]}
        rows = [row for row in rows if int(row["address"], 0) not in done]

    groups = collections.Counter()
    examples = {}
    simple_count = 0
    for row in rows:
        words = [int(word, 16) for word in row["words"]]
        if simple(words):
            simple_count += 1
            continue
        key = canonical(words)
        groups[key] += 1
        examples.setdefault(key, row)

    print(f"total rows: {len(rows)}   two-word simple leaves: {simple_count}   "
          f"multi-instruction: {sum(groups.values())}")
    print()
    for key, count in groups.most_common(args.top):
        example = examples[key]
        print(f"{count:4d}  {key}")
        print(f"       e.g. {example['address']} {example['size']}B "
              f"{example['linkage']} ({example['source']})")
    print()
    buckets = collections.Counter()
    for row in rows:
        words = [int(word, 16) for word in row["words"]]
        branches = gp = regjump = 0
        for word in words:
            op = word >> 26
            rs = (word >> 21) & 31
            funct = word & 63
            if op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17):
                branches += 1
            if op == 0x0F or (op in set(LOAD_OPS) | set(STORE_OPS)
                              and rs == 28):
                gp += 1
            if op in (0x09, 0x0D) and rs == 28:
                gp += 1
            if op == 0 and funct == 8 and rs != 31:
                regjump += 1
        if gp:
            buckets["gp-relative data"] += 1
        elif regjump:
            buckets["register-indirect jump"] += 1
        elif branches >= 2:
            buckets[f"{branches} conditional branches"] += 1
        elif branches == 1:
            buckets["1 conditional branch"] += 1
        else:
            buckets["straight line (not a store-only run)"] += 1
    print("buckets for the rows above:")
    for key, count in buckets.most_common():
        print(f"  {count:4d}  {key}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
