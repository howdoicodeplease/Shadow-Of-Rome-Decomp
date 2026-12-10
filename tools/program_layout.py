"""Describe the retail program layout and the translation-unit map.

Whole-program matching needs two things the per-function pipeline never had:
the exact section layout to place a linked image, and the mapping from original
source file to the functions it contained.  Both are in the executable's
headers and debug data.

    python decomp/tools/program_layout.py

Writes:

  decomp/build/program-layout.json   sections, segments, gp, entry
  decomp/build/translation-units.json  source file -> functions (address, size,
                                        verified, recovered)
  decomp/build/retail-layout.ld      linker-script skeleton for a whole build
"""

import json
import struct
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

from match import Elf  # noqa: E402
import ghidra_pipeline as g  # noqa: E402

ELF_PATH = DECOMP.parent / 'SLES_529.50'
OUT = DECOMP / 'build'


def main():
    elf = Elf(str(ELF_PATH))
    manifest = json.loads((DECOMP / 'config' / 'retail-functions.json')
                          .read_text(encoding='utf-8'))['functions']
    ledger = json.loads((DECOMP / 'build' / 'retail-functions.results.json')
                        .read_text(encoding='utf-8'))
    verified = set()
    for function in ledger['functions']:
        if (function.get('retained_best') or function.get('best') or {}).get('match'):
            verified.add(int(function['id'].split(':')[0], 16))
    configured = {int(entry['address'], 16) for entry in manifest}

    sections = []
    for index, section in enumerate(elf.sections):
        name = elf.names[index] if index < len(elf.names) else ''
        sections.append({
            'name': name,
            'type': section[1],
            'flags': section[2],
            'address': '0x%x' % section[3],
            'offset': section[4],
            'size': section[5],
        })

    segments = []
    for kind, offset, virtual, mem_size, file_size, _, flags, _ in elf.segments:
        segments.append({
            'type': kind, 'offset': offset, 'virtual': '0x%x' % virtual,
            'mem_size': mem_size, 'file_size': file_size, 'flags': flags,
        })

    gp = json.loads((DECOMP / 'build' / 'retail-gp.json').read_text(
        encoding='utf-8')).get('declared_gp')

    entry = struct.unpack_from('<I', elf.data, 0x18)[0] if len(elf.data) >= 0x1c else 0
    layout = {
        'entry': '0x%x' % entry,
        'gp': gp,
        'sections': sections,
        'segments': segments,
    }
    (OUT / 'program-layout.json').write_text(json.dumps(layout, indent=1) + '\n',
                                             encoding='utf-8')

    reference, functions, _ = g.load_tables()
    units = {}
    for address, entry in functions.items():
        source = (entry.get('compilation_units') or [{}])[0].get('source') or '<unknown>'
        units.setdefault(source, []).append({
            'address': entry['address'],
            'size': entry['size'],
            'name': entry['names'][0],
            'configured': address in configured,
            'verified': address in verified,
        })
    for items in units.values():
        items.sort(key=lambda item: int(item['address'], 16))
    report = {
        'units': len(units),
        'functions': sum(len(items) for items in units.values()),
        'verified': sum(1 for items in units.values() for item in items if item['verified']),
        'map': units,
    }
    (OUT / 'translation-units.json').write_text(json.dumps(report, indent=1) + '\n',
                                                encoding='utf-8')

    script = [
        '/* Skeleton derived from SLES_529.50 section headers.',
        ' * Fill in the per-section addresses from program-layout.json; the',
        ' * retail image is a single load segment beginning at 0x100000. */',
        'SECTIONS',
        '{',
        '  . = 0x100000;',
        '  .text : { *(.text) }',
    ]
    for section in sections:
        if section['type'] == 8 or section['size'] == 0:  # NOBITS or empty
            continue
        name = section['name']
        if not name or name.startswith('.') is False:
            continue
        if name in ('.text', '.comment', '.shstrtab', '.symtab', '.strtab'):
            continue
        script.append('  %s 0x%x : { *(%s) }' % (name, int(section['address'], 16), name))
    if gp:
        script.append('  _gp = %s;' % gp)
    script += ['}', '']
    (OUT / 'retail-layout.ld').write_text('\n'.join(script), encoding='utf-8')

    print('sections:', len(sections), 'segments:', len(segments), 'gp:', gp)
    print('translation units:', len(units),
          'functions:', report['functions'], 'verified:', report['verified'])
    best = sorted(units.items(), key=lambda item: -sum(1 for f in item[1] if f['verified']))[:5]
    for name, items in best:
        print('  %-28s %3d/%3d verified' % (
            name, sum(1 for f in items if f['verified']), len(items)))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
