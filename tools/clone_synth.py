#!/usr/bin/env python3
"""clone_synth.py -- copy a verified seed source and specialize it for a target.

Clone synthesis is the mechanical half of a family match: take a verified
function's source, apply symbol/constant substitutions, build the target and
report the differing-word count.  The substitutions are explicit because two
retail functions with the same shape often differ in types, member offsets and
constants; guessing them from text is unsafe.  The tool never registers
anything.

    python decomp/tools/clone_synth.py --address 0x100218 --seed 0x100290 \
        --replace FUN_1002d0=FUN_00119458 \
        --replace func_100290=func_100218 \
        --defsym FUN_00119458=0x119458

The seed's compiler, optimisation, flags, gp and defsyms are reused from its
manifest variant.  --replace substitutions whose left side is a defsym name
drop that seed defsym.  The clone is written to
decomp/build/clones/<addr>/clone.cpp with result.json and best.txt.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))
from build_function import build  # noqa: E402
from match import Elf  # noqa: E402
import match_lab as lab  # noqa: E402

ELF_PATH = DECOMP.parent / 'SLES_529.50'
MANIFEST = DECOMP / 'config' / 'retail-functions.json'


def load_entry(address: int):
    payload = json.loads(MANIFEST.read_text(encoding='utf-8'))['functions']
    for entry in payload:
        if int(entry['address'], 16) == address:
            return entry
    return None


def parse_command(command: list[str]):
    toolchain = None
    opt = '-O3'
    flags = []
    defsyms = []
    gp = None
    i = 0
    while i < len(command):
        item = command[i]
        if item.endswith('mwccps2.exe'):
            toolchain = item
        elif item.startswith('--opt='):
            opt = item.split('=', 1)[1]
        elif item.startswith('--flag='):
            flags.append(item.split('=', 1)[1])
        elif item == '--flag' and i + 1 < len(command):
            flags.append(command[i + 1])
            i += 1
        elif item.startswith('--defsym='):
            defsyms.append(item.split('=', 1)[1])
        elif item == '--defsym' and i + 1 < len(command):
            defsyms.append(command[i + 1])
            i += 1
        elif item == '--gp' and i + 1 < len(command):
            gp = command[i + 1]
            i += 1
        elif item.startswith('--gp='):
            gp = item.split('=', 1)[1]
        i += 1
    return toolchain, opt, flags, defsyms, gp


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description='Copy a verified seed source and specialize it.')
    parser.add_argument('--address', required=True,
                        help='target retail address')
    parser.add_argument('--seed', required=True,
                        help='verified seed retail address')
    parser.add_argument('--replace', action='append', default=[],
                        metavar='OLD=NEW')
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--out', type=Path, default=None)
    parser.add_argument('--keep-defsyms', action='store_true',
                        help='keep seed defsyms whose names were replaced')
    args = parser.parse_args(argv)

    target = int(args.address, 0)
    seed_address = int(args.seed, 0)
    seed = load_entry(seed_address)
    if seed is None:
        raise SystemExit('seed is not in the C manifest')
    command = seed['variants'][0]['command']
    toolchain, opt, flags, defsyms, gp = parse_command(command)
    if toolchain is None:
        raise SystemExit('could not parse the seed compiler')

    tool_path = Path(toolchain)
    if not tool_path.is_absolute():
        tool_path = (DECOMP / 'build' / tool_path).resolve()
    source_path = (DECOMP / seed['variants'][0]['source'][3:]).resolve()
    text = source_path.read_text(encoding='utf-8', errors='replace')
    replacements = []
    for value in args.replace:
        old, new = value.split('=', 1)
        replacements.append((old, new))
        text = text.replace(old, new)
    if not args.keep_defsyms:
        replaced = {old for old, _ in replacements}
        defsyms = [d for d in defsyms if d.split('=', 1)[0] not in replaced]
    defsyms += list(args.defsym)

    out_dir = args.out or (DECOMP / 'build' / 'clones' / ('%08x' % target))
    out_dir.mkdir(parents=True, exist_ok=True)
    clone_path = out_dir / 'clone.cpp'
    clone_path.write_text(text, encoding='utf-8')

    # Derive the target symbol: an explicit func name is preferred, otherwise
    # reuse the seed's mangled suffix with the target base name.
    symbol = None
    for old, new in replacements:
        if 'func_%x' % target == new or new == seed['symbol']:
            symbol = new
    if symbol is None:
        symbol = seed['symbol']
    if symbol == seed['symbol']:
        candidate = 'func_%08x' % target
        print('warning: no function rename supplied; trying', candidate)
        text = text.replace(seed['symbol'].split('__', 1)[0], candidate)
        clone_path.write_text(text, encoding='utf-8')
        symbol = candidate

    out = out_dir / 'candidate.elf'
    command = [sys.executable, str(TOOLS / 'tu_build_function.py'),
               str(tool_path), str(lab.LINKER), str(clone_path), str(out),
               '--address', hex(target), '--entry', symbol, '--opt=' + opt]
    for flag in flags:
        command += ['--flag=' + flag]
    for value in defsyms:
        command += ['--defsym=' + value]
    if gp:
        command += ['--gp=' + gp]
    built = subprocess.run(command, capture_output=True, text=True)
    if built.returncode:
        print('build failed:', (built.stdout or built.stderr)[-500:])
        return 1

    elf = Elf(str(out))
    try:
        address, _ = elf.function(symbol)
    except Exception:  # noqa: BLE001
        print('target symbol missing from the clone object')
        return 1
    size = int(seed.get('size') or 0)
    # Prefer the target range size when it is in the range table.
    ranges = json.loads((DECOMP / 'build' / 'retail-functions.json')
                        .read_text(encoding='utf-8'))['functions']
    for item in ranges:
        if int(item['address'], 16) == target:
            size = int(item['size'])
            break
    retail = Elf(str(ELF_PATH))
    available = min(size, lab.executable_available(elf, address)) & ~3
    actual = elf.code(address, available)
    expected = retail.code(target, available)
    diffs = (size - available) // 4 + sum(
        1 for i in range(0, available, 4)
        if actual[i:i + 4] != expected[i:i + 4])
    first = []
    for i in range(0, available, 4):
        if actual[i:i + 4] != expected[i:i + 4] and len(first) < 10:
            first.append('%x:%s/%s' % (target + i, expected[i:i + 4].hex(),
                                       actual[i:i + 4].hex()))
    result = {
        'target': '0x%08x' % target,
        'seed': '0x%08x' % seed_address,
        'symbol': symbol,
        'size': size,
        'diff_words': diffs,
        'exact': diffs == 0 and address == target,
        'linked_at': '0x%08x' % address,
        'clone': str(clone_path),
        'command': command,
        'first_diffs': first,
        'toolchain': tool_path.parent.name,
        'opt': opt,
        'gp': gp,
        'defsyms': defsyms,
    }
    (out_dir / 'result.json').write_text(json.dumps(result, indent=1) + '\n',
                                         encoding='utf-8')
    print('clone %s -> 0x%08x  size %d  diff %d  %s' % (
        seed['symbol'], target, size, diffs, 'EXACT' if result['exact'] else ''))
    if address != target:
        print('warning: linked at 0x%x, not the target address' % address)
    for item in first:
        print(' ', item)
    if result['exact']:
        print('exact; the wrapper command is in %s' % (out_dir / 'result.json'))
    return 0 if result['exact'] else 1


if __name__ == '__main__':
    raise SystemExit(main())
