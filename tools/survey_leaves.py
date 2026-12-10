"""Survey the retail executable for leaves that need no external resolution.

A range qualifies when it is at most `--max-bytes`, word aligned, and contains
nothing that would need an address, a register we cannot reconstruct, or an
expensive operation:

  * no `j`, `jal`, `jalr` or `jr` except the final return,
  * no `lui` (absolute address construction),
  * no load or store based on `gp`, `sp` or `fp`,
  * no multiply, divide or branch-likely delay-slot trap,
  * no COP0/COP1/COP2 operand.

Survivors are ranked smallest first and written to two files:

  * a candidates report with the raw instruction words, and disassembly for
    the first `--disassemble` of them,
  * a signatures report that adds the DWARF linkage name and return type that
    derive_trivial.py and derive_stores.py need.

Both files carry the executable SHA-256 so a stale report is detectable.
"""

import argparse
import json
from pathlib import Path
import struct
import sys
import tempfile

from dwarf1 import inventory, subprogram
from match import Elf
from r5900 import disassemble

LOAD_STORE = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2A, 0x2B,
              0x2C, 0x2D, 0x2E, 0x2F, 0x31, 0x39, 0x35, 0x3D, 0x0F}
MULTIPLY = {0x18, 0x19, 0x1A, 0x1B}
FORBIDDEN_OPCODES = {2, 3, 0x10, 0x11, 0x12, 0x1F}
GP, SP, FP = 28, 29, 30


def rejects(word):
    """Return a reason when `word` disqualifies a range, else None."""
    op = word >> 26
    rs = (word >> 21) & 31
    funct = word & 63
    if op == 0x0F:
        return "lui absolute address"       # rs is part of the immediate here
    if op in FORBIDDEN_OPCODES:
        return "unconditional jump or coprocessor"
    if op == 0 and funct in MULTIPLY:
        return "multiply or divide"
    if op in LOAD_STORE and rs in (GP, SP, FP):
        return "stack, frame or gp relative"
    if op == 0 and funct in (0x0C, 0x0D, 0x0F, 0x1C, 0x1D):
        return "trap or system"
    return None


def survey(elf, reference, maximum):
    kept = []
    scanned = 0
    for function in reference["functions"]:
        size = function["size"]
        if size > maximum or size % 4:
            continue
        scanned += 1
        address = int(function["address"], 16)
        try:
            code = elf.loaded_bytes(address, size)
        except ValueError:
            continue
        reason = None
        words = list(struct.unpack(f"<{size // 4}I", code))
        for index, word in enumerate(words):
            last = index == len(words) - 1
            funct = word & 63
            if (word >> 26) == 0 and funct in (8, 9):
                # Retail leaves are written `jr ra` first with the delay slot
                # after it, so the final transfer may occupy either of the last
                # two words.
                if index < len(words) - 2:
                    reason = "register jump before the end"
                    break
                continue
            reason = rejects(word)
            if reason:
                break
        if reason is None:
            kept.append((size, address, function, words))
    kept.sort(key=lambda item: (item[0], item[1]))
    return scanned, kept


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--max-bytes", type=int, default=48)
    parser.add_argument("--limit", type=int, default=0,
                        help="cap the kept list; 0 means no cap")
    parser.add_argument("--disassemble", type=int, default=12,
                        help="how many of the ranked survivors to disassemble")
    parser.add_argument("--objdump", type=Path)
    parser.add_argument("--candidates", type=Path, required=True)
    parser.add_argument("--signatures", type=Path, required=True)
    args = parser.parse_args()

    elf = Elf(args.elf)
    reference = inventory(elf)
    data = elf.section_data(elf.sections[elf.names.index(".debug")])
    scanned, kept = survey(elf, reference, args.max_bytes)
    if args.limit:
        kept = kept[:args.limit]

    records = []
    for size, address, function, words in kept:
        record_offset = int(function["subprogram_offsets"][0], 16)
        info = subprogram(data, record_offset, codewarrior=True)
        unit = (function["compilation_units"][0]
                if function["compilation_units"] else None)
        records.append({
            "address": hex(address),
            "size": size,
            "names": function["names"],
            "source": (unit or {}).get("source"),
            "producer": (unit or {}).get("producer"),
            "linkage": info.get("linkage_name"),
            "return": (info.get("return_type") or {}).get("fundamental_type"),
            "nparams": len(info.get("formal_parameters") or []),
            "words": [f"{word:08x}" for word in words],
        })

    disassembled = 0
    if args.disassemble and args.objdump:
        with tempfile.TemporaryDirectory(prefix="survey-") as folder:
            for record_ in records[:args.disassemble]:
                address = int(record_["address"], 16)
                code = elf.loaded_bytes(address, record_["size"])
                record_["disassembly"] = disassemble(
                    args.objdump, folder, code, address)
                disassembled += 1

    candidates = {
        "sha256": elf.sha256,
        "scanned_ranges": scanned,
        "kept": len(records),
        "disassembled": disassembled,
        "candidates": records,
    }
    signatures = {"sha256": elf.sha256, "signatures": records}

    for path, payload in ((args.candidates, candidates),
                          (args.signatures, signatures)):
        path.parent.mkdir(parents=True, exist_ok=True)
        text = json.dumps(payload, indent=1)
        path.write_text(text + "\n", encoding="utf-8")

    # Both derive_* consumers read this file as a list or as the wrapper
    # written here, and check the executable hash when it is present.
    print(json.dumps({"scanned": scanned, "kept": len(records),
                      "disassembled": disassembled,
                      "candidates": str(args.candidates),
                      "signatures": str(args.signatures)}, indent=2))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, TypeError, IndexError,
            struct.error) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
