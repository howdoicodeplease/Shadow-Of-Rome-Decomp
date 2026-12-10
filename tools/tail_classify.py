"""Decide whether a retail function really needs the assembly track.

The earlier rule treated every `jr v0` as a tail call.  That also matches an
ordinary `switch`: the jump-table dispatch ends in `jr v0` and the case bodies
follow it.  Recovering those as assembly hid compilable C functions in the
assembly corpus and inflated the count of "compiler-blocked" functions.

A function is genuinely blocked only when it has no C equivalent with the
available compilers:

  * direct tail call   - a `j` whose target lies outside the function
  * indirect tail call - a `jr rs` (rs != ra) that is the last control transfer
  * veneer             - `j target` with no other control transfer at all; these
                         are linker-style stubs, not source functions

Everything else, including a switch with case bodies, is C-recoverable.

    python decomp/tools/tail_classify.py            # report
    python decomp/tools/tail_classify.py --check    # exit 1 if a C entry is blocked
"""

import argparse
import json
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))

from match import Elf  # noqa: E402

ELF_PATH = DECOMP.parent / 'SLES_529.50'
RETAIL = DECOMP / 'build' / 'retail-functions.json'
C_MANIFEST = DECOMP / 'config' / 'retail-functions.json'
ASM_MANIFEST = DECOMP / 'config' / 'asm-functions.json'


def words_of(elf, address, size):
    data = elf.code(address, size)
    return [int.from_bytes(data[i:i + 4], 'little')
            for i in range(0, len(data) - 3, 4)]


def jump_target(address, word):
    return ((address + 4) & 0xf0000000) | ((word & 0x03ffffff) << 2)


def classify(address, size, code):
    """Return (blocked, kind, detail)."""
    if not code:
        return False, 'empty', ''
    transfers = []
    for index, word in enumerate(code):
        opcode = word >> 26
        funct = word & 0x3f
        if opcode == 2:
            transfers.append((index, 'j', jump_target(address + index * 4, word)))
        elif opcode == 3:
            transfers.append((index, 'jal', 0))
        elif opcode == 0 and funct == 8:
            transfers.append((index, 'jr', (word >> 21) & 31))
        elif opcode == 0 and funct == 9:
            transfers.append((index, 'jalr', 0))
        elif opcode in (1, 4, 5, 6, 7):
            transfers.append((index, 'branch', 0))
    if not transfers:
        return False, 'no-transfer', ''
    last_index, last_kind, last_arg = transfers[-1]

    # A pure jump stub: the only transfer is a j at/near the start.
    only_j = len(transfers) == 1 and last_kind == 'j'
    if only_j and len(code) <= 6:
        return False, 'veneer', ''

    # Indirect tail: the function ends in jr <not ra>.
    if last_kind == 'jr' and last_arg not in (0, 31):
        return True, 'indirect-tail', 'jr $%d' % last_arg

    # Direct tail: any j that leaves the function.  A j inside the function is
    # a far local goto, which the compiler can also emit for very large bodies.
    for index, kind, target in transfers:
        if kind != 'j':
            continue
        if target < address or target >= address + size:
            if len(code) <= 6 and index == 0:
                return False, 'veneer', ''
            return True, 'direct-tail', 'j %#x at +%#x' % (target, index * 4)

    if last_kind == 'jal':
        return True, 'call-at-end', 'jal at +%#x' % (last_index * 4)
    return False, 'normal', ''


def load_entries():
    return json.loads(RETAIL.read_text(encoding='utf-8'))['functions']


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args(argv)
    elf = Elf(str(ELF_PATH))
    entries = load_entries()
    c_entries = {entry['address'] for entry in
                 json.loads(C_MANIFEST.read_text(encoding='utf-8'))['functions']}
    asm_entries = {entry['address'] for entry in
                   json.loads(ASM_MANIFEST.read_text(encoding='utf-8'))['functions']} \
        if ASM_MANIFEST.exists() else set()
    blocked = {}
    problems = []
    for entry in entries:
        address = int(entry['address'], 16)
        size = int(entry['size'])
        code = words_of(elf, address, size)
        is_blocked, kind, detail = classify(address, size, code)
        if is_blocked:
            blocked[entry['address']] = (kind, detail, size)
        if entry['address'] in c_entries and is_blocked:
            problems.append((entry['address'], kind, detail))
    print('genuine tail-call functions: %d (%d bytes)' % (
        len(blocked), sum(item[2] for item in blocked.values())))
    print('currently in C corpus: %d' % len(c_entries))
    print('currently in assembly corpus: %d' % len(asm_entries))
    print('assembly entries that are C-recoverable: %d' % len(
        [a for a in asm_entries if a not in blocked]))
    print('genuine blocked functions missing from assembly: %d' % len(
        [a for a in blocked if a not in asm_entries]))
    if problems:
        print('C entries now classified as blocked:')
        for address, kind, detail in problems[:20]:
            print('  %s %-14s %s' % (address, kind, detail))
    return 1 if args.check and problems else 0


if __name__ == '__main__':
    raise SystemExit(main())
