"""Survey leaves whose only excluded feature is a literal absolute address.

The main survey rejects any range containing `lui`. The functions collected
here form an address with `lui` + `addiu`/`ori` (or index a `lui` base directly
with a displacement) and use it in a load or store, so the access can be
recovered as a typed access at a literal address. Everything else follows the
main survey's restrictions: no calls, no `gp`/`sp`/`fp` base, no coprocessor
operand, no internal jump, and the final `jr ra` with its delay slot.

Written in the same shape as survey_leaves.py so derive_stores.py can consume
it directly.
"""

import argparse
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from dwarf1 import inventory, subprogram
from match import Elf
from survey_leaves import LOAD_STORE

RETURN_JR = 0x03E00008


def literal_address(words):
    """True when a `lui` value is used as an address by a load or store."""
    for word in words:
        if (word >> 26) != 0x0F:
            continue
        target = (word >> 16) & 31
        if any((other >> 26) in LOAD_STORE and ((other >> 21) & 31) == target
               for other in words):
            return True
        for other in words:
            if ((other >> 26) in (0x09, 0x0D)
                    and ((other >> 16) & 31) == target
                    and any((load >> 26) in LOAD_STORE
                            and ((load >> 21) & 31) == target
                            for load in words)):
                return True
    return False


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--max-bytes", type=int, default=96)
    parser.add_argument("--signatures", type=Path, required=True)
    args = parser.parse_args()

    elf = Elf(args.elf)
    reference = inventory(elf)
    data = elf.section_data(elf.sections[elf.names.index(".debug")])
    records = []
    for function in reference["functions"]:
        size = function["size"]
        if size > args.max_bytes or size % 4 or size < 8:
            continue
        address = int(function["address"], 16)
        try:
            words = list(struct.unpack(f"<{size // 4}I",
                                       elf.loaded_bytes(address, size)))
        except ValueError:
            continue
        if len(words) < 2 or words[-2] != RETURN_JR:
            continue
        if any((w >> 26) in (3, 0x10, 0x11, 0x12) for w in words):
            continue
        if any((w >> 26) in LOAD_STORE and ((w >> 21) & 31) in (28, 29, 30)
               for w in words):
            continue
        if any((w >> 26) == 2 for w in words[:-2]):
            continue
        if not literal_address(words):
            continue
        info = subprogram(data, int(function["subprogram_offsets"][0], 16),
                          codewarrior=True)
        unit = (function["compilation_units"][0]
                if function["compilation_units"] else None)
        records.append({
            "address": hex(address),
            "size": size,
            "names": function["names"],
            "source": (unit or {}).get("source"),
            "producer": (unit or {}).get("producer"),
            "linkage": info.get("linkage_name"),
            "return": info.get("return_type"),
            "words": [f"{word:08x}" for word in words],
        })
    payload = {"sha256": elf.sha256, "signatures": records}
    args.signatures.parent.mkdir(parents=True, exist_ok=True)
    args.signatures.write_text(json.dumps(payload, indent=1) + "\n",
                               encoding="utf-8")
    print(json.dumps({"selected": len(records)}, indent=2))


if __name__ == "__main__":
    main()
