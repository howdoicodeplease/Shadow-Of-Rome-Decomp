#!/usr/bin/env python3
"""asm_transcribe.py -- emit an assembly transcription for a retail range.

The C corpus is preferred, but a few ranges cannot be expressed in C at all
(`sync`/`ei` sequences, `syscall`, `lq`/`sq` copy blocks).  This tool reads the
retail bytes for one range and writes the usual `.word`-per-instruction source
used by the assembly corpus, optionally appending the manifest entry.

    python decomp/tools/asm_transcribe.py 0x149260
    python decomp/tools/asm_transcribe.py 0x21ed30 --add
    python decomp/tools/asm_transcribe.py --list-blockers

Without --add it only prints/writes a preview under decomp/build/asm-preview.
With --add it writes decomp/src/asm/<addr>_<name>.s and appends the entry to
decomp/config/asm-functions.json.  It never edits the C manifest or the
executable.  Always run asm_verify.py afterwards.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DECOMP = ROOT / 'decomp'
BUILD = DECOMP / 'build'
ASM_DIR = DECOMP / 'src' / 'asm'
ASM_MANIFEST = DECOMP / 'config' / 'asm-functions.json'
RANGES = BUILD / 'retail-functions.json'
SYMBOLS = BUILD / 'retail-symbols.json'
ELF_PATH = ROOT / 'SLES_529.50'

sys.path.insert(0, str(DECOMP / 'tools'))
sys.path.insert(0, str(BUILD))
from match import Elf  # noqa: E402


def load_json(path: Path):
    return json.loads(path.read_text(encoding='utf-8'))


def find_range(target: str):
    value = int(target, 0) if not target.lower().startswith('0x') else int(target, 16)
    ranges = load_json(RANGES)['functions']
    symbols = load_json(SYMBOLS).get('by_address', {})
    for item in ranges:
        if int(item['address'], 16) != value:
            continue
        name = symbols.get(item['address'], {}).get('linkage') or \
            (item.get('names') or ['func_%x' % value])[0]
        units = item.get('compilation_units') or [{}]
        return {
            'address': value,
            'size': int(item['size']),
            'symbol': name,
            'unit': units[0].get('source', ''),
        }
    return None


def safe_name(text: str) -> str:
    return re.sub(r'[^A-Za-z0-9_]+', '_', text)


def word_values(address: int, size: int) -> list[int]:
    elf = Elf(str(ELF_PATH))
    data = elf.code(address, size)
    words = []
    for offset in range(0, size, 4):
        chunk = data[offset:offset + 4]
        if len(chunk) < 4:
            break
        words.append(int.from_bytes(chunk, 'little'))
    return words


def source_text(entry: dict, words: list[int]) -> str:
    name = entry['symbol']
    lines = ['    .set noreorder', '    .text', '    .globl %s' % name,
             '%s:' % name]
    for index, word in enumerate(words):
        lines.append('L_%08x:' % (entry['address'] + index * 4))
        lines.append('    .word 0x%08x' % word)
    return '\n'.join(lines) + '\n'


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description='Emit an assembly transcription for one retail range.')
    parser.add_argument('address', nargs='?',
                        help='retail address, e.g. 0x149260')
    parser.add_argument('--symbol', default='')
    parser.add_argument('--size', type=int, default=0)
    parser.add_argument('--add', action='store_true',
                        help='write the source and append the asm manifest')
    parser.add_argument('--force', action='store_true',
                        help='overwrite an existing asm source/entry')
    args = parser.parse_args(argv)
    if not args.address:
        parser.error('address required')
    entry = find_range(args.address)
    if entry is None:
        print('address not in the retail range table', file=sys.stderr)
        return 1
    if args.size:
        entry['size'] = args.size
    if args.symbol:
        entry['symbol'] = args.symbol
    words = word_values(entry['address'], entry['size'])
    text = source_text(entry, words)
    stem = '%08x_%s' % (entry['address'], safe_name(entry['symbol']))
    target = ASM_DIR / (stem + '.s')
    print('address: 0x%08x  size: %d  words: %d' % (
        entry['address'], entry['size'], len(words)))
    print('symbol : %s' % entry['symbol'])
    print('source : %s' % target)
    if not args.add:
        preview = BUILD / 'asm-preview' / (stem + '.s')
        preview.parent.mkdir(parents=True, exist_ok=True)
        preview.write_text(text, encoding='utf-8')
        print('preview: %s (use --add to install)' % preview)
        return 0

    ASM_DIR.mkdir(parents=True, exist_ok=True)
    if target.exists() and not args.force:
        print('source already exists; use --force to overwrite', file=sys.stderr)
        return 1
    target.write_text(text, encoding='utf-8')

    data = load_json(ASM_MANIFEST)
    existing = {item['address'].lower() for item in data['functions']}
    key = '0x%x' % entry['address']
    if key.lower() in existing and not args.force:
        print('asm manifest entry already exists', file=sys.stderr)
        return 1
    if key.lower() not in existing:
        data['functions'].append({
            'address': key,
            'size': entry['size'],
            'symbol': entry['symbol'],
            'source': '../src/asm/%s.s' % stem,
        })
        ASM_MANIFEST.write_text(json.dumps(data, indent=1) + '\n',
                                encoding='utf-8')
    print('installed; run python decomp/tools/asm_verify.py')
    return 0


if __name__ == '__main__':
    sys.exit(main())
