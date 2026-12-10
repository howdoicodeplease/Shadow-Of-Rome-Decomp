"""Document the literal addresses used by recovered sources.

The generator writes absolute addresses it recovered from `lui`/`addiu` pairs
as literals. The symbol names are not in the debug data, so this tool lists
every address with the functions that use it, giving each a stable name that a
reader or a later reconstruction can attach a real symbol to.
"""

import collections
import json
import re
from pathlib import Path

ADDRESS = re.compile(r"0x([0-9A-F]{6,8})")
CALL = re.compile(r"\b(0x[0-9A-F]{6,8})\b")


def main():
    manifest = json.load(open('decomp/config/retail-functions.json'))
    uses = collections.defaultdict(set)
    sizes = {}
    for entry in manifest['functions']:
        path = Path('decomp/src') / entry['variants'][0]['source'].replace(
            '../src/', '')
        if not path.exists():
            continue
        text = path.read_text(encoding='utf-8', errors='replace')
        code = "\n".join(line for line in text.splitlines()
                          if not line.strip().startswith('//'))
        for match in ADDRESS.finditer(code):
            uses[match.group(1)].add(entry['symbol'].split('__')[0])
    header = Path('decomp/src/include/symbols.h')
    lines = [
        '// Literal addresses used by the recovered sources.',
        '//',
        '// The retail debug data does not name these objects, so the generator',
        '// emits the absolute address it recovered from the `lui`/`addiu` pair.',
        '// Each entry records which recovered functions touch it; a later',
        '// reconstruction can attach a real symbol name and type here.',
        '#ifndef RECOVERED_SYMBOLS_H',
        '#define RECOVERED_SYMBOLS_H',
        '',
    ]
    for address in sorted(uses):
        users = sorted(uses[address])
        lines.append(f'// 0x{address} - used by: ' + ', '.join(users[:6]))
        lines.append(f'#define SYM_{address} 0x{address}')
    lines += ['', '#endif', '']
    header.write_text('\n'.join(lines), encoding='utf-8')
    print('addresses documented:', len(uses))
    for address in sorted(uses)[:12]:
        print(f'  0x{address}: {len(uses[address])} function(s)')


if __name__ == '__main__':
    main()
