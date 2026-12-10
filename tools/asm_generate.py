#!/usr/bin/env python3
"""asm_generate.py -- rebuild the assembly corpus from your own retail executable.

The assembly transcriptions under `decomp/src/asm` are `.word`-per-instruction
copies of retail code, so they are not distributed with the repository.  This
tool regenerates every entry of `decomp/config/asm-functions.json` from a
`SLES_529.50` you extracted from your own disc.

    python decomp/tools/asm_generate.py                 # writes missing files
    python decomp/tools/asm_generate.py --force         # rewrites every file
    python decomp/tools/asm_generate.py --elf path/to/SLES_529.50

The output reassembles to exactly the retail bytes at each address; run
`asm_verify.py` afterwards to confirm.
"""
import argparse
import hashlib
import json
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
ROOT = DECOMP.parent
CONFIG = DECOMP / 'config'
MANIFEST = CONFIG / 'asm-functions.json'

sys.path.insert(0, str(TOOLS))
from match import Elf  # noqa: E402


def source_text(entry, data):
    name = entry['symbol']
    address = int(entry['address'], 16)
    lines = ['    .set noreorder', '    .text', '    .globl %s' % name,
             '%s:' % name]
    for offset in range(0, len(data), 4):
        lines.append('L_%08x:' % (address + offset))
        lines.append('    .word 0x%08x' %
                     int.from_bytes(data[offset:offset + 4], 'little'))
    return '\n'.join(lines) + '\n'


def expected_sha256():
    try:
        return json.loads((CONFIG / 'retail-functions.json').read_text(
            encoding='utf-8')).get('sha256')
    except (OSError, ValueError):
        return None


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--elf', default=str(ROOT / 'SLES_529.50'),
                        help='retail boot ELF (default: SLES_529.50 next to decomp/)')
    parser.add_argument('--force', action='store_true',
                        help='rewrite files that already exist')
    args = parser.parse_args(argv)

    elf_path = Path(args.elf)
    if not elf_path.is_file():
        print('retail executable not found: %s' % elf_path, file=sys.stderr)
        return 1
    want = expected_sha256()
    have = hashlib.sha256(elf_path.read_bytes()).hexdigest()
    if want and have != want:
        print('SHA-256 mismatch: expected %s, got %s' % (want, have), file=sys.stderr)
        return 1

    elf = Elf(str(elf_path))
    entries = json.loads(MANIFEST.read_text(encoding='utf-8'))['functions']
    written = skipped = 0
    for entry in entries:
        target = (CONFIG / entry['source']).resolve()
        if target.exists() and not args.force:
            skipped += 1
            continue
        data = elf.code(int(entry['address'], 16), int(entry['size']))
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(source_text(entry, data), encoding='utf-8', newline='\n')
        written += 1
    print('asm_generate: %d written, %d already present' % (written, skipped))
    return 0


if __name__ == '__main__':
    sys.exit(main())
