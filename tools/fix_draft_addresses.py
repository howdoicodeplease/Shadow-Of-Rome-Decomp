"""Rewrite raw address constants in call drafts as linker symbols.

Many drafts spell a global address as `(void *)0x4bd6c0`.  CodeWarrior then
emits `lui/ori`, while retail uses `lui/addiu` for a relocatable symbol.  This
rewrites such constants to `&DAT_00xxxxxx`, declares the symbol, and appends the
matching `--defsym` line to the draft's sidecar so the batch runner can link it.

Only the game data/BSS window (0x420000-0x570000) is rewritten.  Constants
below it (bit masks, debug magic values) and above it (hardware registers such
as 0x08000400) must stay numeric so retail's `lui`+`ori` is reproduced.  Integer
casts are preserved: `(int)(0xADDR)` becomes `(int)(&DAT_00ADDR)`.
"""

import argparse
import re
from pathlib import Path

FOLDER = Path('decomp/build/call-pipeline/drafts-256')
parser = argparse.ArgumentParser()
parser.add_argument('--folder', default=str(FOLDER))
args = parser.parse_args()
FOLDER = Path(args.folder)
PATTERNS = [
    (re.compile(r'\(void \*\)0x([0-9a-fA-F]{6,8})\b'), '&DAT_%08x'),
    (re.compile(r'\(int\)\(0x([0-9a-fA-F]{6,8})\)'), '(int)(&DAT_%08x)'),
    (re.compile(r'\(unsigned int\)\(0x([0-9a-fA-F]{6,8})\)'), '(unsigned int)(&DAT_%08x)'),
]
# Only the game's data/BSS window is relocated through a symbol.  Constants
# below it (debug magic values, bit masks) and above it (hardware registers
# such as 0x08000400) stay absolute, so retail encodes them with lui/ori.
DATA_LO = 0x420000
DATA_HI = 0x570000

patched = 0
symbols = 0
for path in sorted(FOLDER.glob('*.cpp')):
    text = path.read_text(encoding='utf-8')
    found = set()

    def make_replace(template):
        def replace(match):
            global symbols
            value = int(match.group(1), 16)
            if not DATA_LO <= value < DATA_HI:
                return match.group(0)
            found.add(value)
            return template % value
        return replace

    updated = text
    for pattern, template in PATTERNS:
        updated = pattern.sub(make_replace(template), updated)
    if updated == text:
        continue
    lines = updated.split('\n')
    index = 0
    while index < len(lines) and (lines[index].startswith('extern "C"') or
                                  lines[index].startswith('#include')):
        index += 1
    for value in sorted(found):
        declaration = 'extern unsigned char DAT_%08x;' % value
        if declaration not in updated:
            lines.insert(index, declaration)
            index += 1
    path.write_text('\n'.join(lines), encoding='utf-8')
    side = path.with_suffix('.defsyms')
    existing = set(side.read_text(encoding='utf-8').splitlines()) if side.exists() else set()
    for value in sorted(found):
        existing.add('DAT_%08x=0x%x' % (value, value))
    side.write_text('\n'.join(sorted(existing)) + '\n', encoding='utf-8')
    patched += 1
    symbols += len(found)
print('patched drafts', patched, 'address symbols', symbols)
