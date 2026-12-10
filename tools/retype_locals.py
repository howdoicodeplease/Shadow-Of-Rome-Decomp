"""Retype draft locals from DWARF and measure the effect.

Ghidra names temporaries `iVar1`, `uVar2`, ... and types them from the code it
saw.  The DWARF record for the same function still carries the original local
names, types and registers.  Where a Ghidra local and a DWARF local occupy the
same register with the same width, the draft can use the original name and
type.  This tool performs that substitution and reports the resulting word diff
against the base draft, so the payoff can be measured before it is wired into
the pipeline.

    python decomp/tools/retype_locals.py --dump decomp/build/pipeline/mid513-dump.txt \
        --drafts decomp/build/pipeline/mid513-drafts --limit 20
"""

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

import dwarf1  # noqa: E402
import match_lab as lab  # noqa: E402
import match_batch as mb  # noqa: E402
import ghidra_pipeline as g  # noqa: E402
from decode import dump  # noqa: E402

REGISTERS = {
    2: 'v0', 3: 'v1', 4: 'a0', 5: 'a1', 6: 'a2', 7: 'a3',
    8: 't0', 9: 't1', 10: 't2', 11: 't3', 12: 't4', 13: 't5', 14: 't6', 15: 't7',
    16: 's0', 17: 's1', 18: 's2', 19: 's3', 20: 's4', 21: 's5', 22: 's6', 23: 's7',
    24: 't8', 25: 't9', 28: 'gp', 29: 'sp', 30: 'fp', 31: 'ra',
}
FUNDAMENTAL = {
    'char': 'char', 'signed char': 'signed char', 'unsigned char': 'unsigned char',
    'short': 'short', 'signed short': 'short', 'unsigned short': 'unsigned short',
    'integer': 'int', 'signed integer': 'int', 'unsigned integer': 'unsigned int',
    'long': 'long', 'signed long': 'long', 'unsigned long': 'unsigned long',
    'pointer': 'void*', 'float': 'float', 'double precision float': 'double',
    'boolean': 'bool', 'void': 'void',
}


def spell(type_info):
    if not type_info:
        return None
    if 'fundamental_type' in type_info:
        return FUNDAMENTAL.get(type_info['fundamental_type'])
    ref = type_info.get('type_reference')
    if ref and ref.get('name'):
        base = ref['name']
        pointer = 'pointer' in (type_info.get('modifiers') or [])
        return base + ('*' if pointer else '')
    return None


def dwarf_local_map(elf, entry, data):
    offsets = entry.get('subprogram_offsets') or []
    mapping = {}
    for offset in offsets:
        try:
            sub = dwarf1.subprogram(data, int(offset, 16), codewarrior=True,
                                    include_locals=True)
        except Exception:  # noqa: BLE001
            continue
        for local in sub.get('local_variables') or []:
            location = local.get('location') or {}
            register = REGISTERS.get(location.get('register'))
            spelling = spell(local.get('type'))
            if register and spelling and local.get('name'):
                mapping.setdefault(register, (local['name'], spelling))
    return mapping


DECL = re.compile(r'^([ \t]*)([A-Za-z_][\w ]*?)\s+([A-Za-z_]\w*)\s*;', re.MULTILINE)


def retype(source, dwarf, ghidra_locals):
    renames = []
    for local in ghidra_locals:
        storage = local.get('storage') or ''
        register = storage.split('_')[0].split(':')[0]
        if register not in dwarf:
            continue
        name, spelling = dwarf[register]
        if name == local['name']:
            continue
        renames.append((local['name'], name, spelling))
    for old, new, spelling in renames:
        pattern = re.compile(r'^([ \t]*)%s\s+%s\s*;'
                             % (r'[A-Za-z_][\w ]*?', re.escape(old)), re.MULTILINE)
        source = pattern.sub(lambda m: '%s%s %s;' % (m.group(1), spelling, new), source)
        source = re.sub(r'\b%s\b' % re.escape(old), new, source)
    # Forward-declare any class type introduced above.
    for _, _, spelling in renames:
        base = spelling.rstrip('*').strip()
        if base.startswith('class') and ('class %s;' % base) not in source:
            source = 'class %s;\n' % base + source
    return source


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--dump', type=Path, required=True)
    parser.add_argument('--drafts', type=Path, required=True)
    parser.add_argument('--limit', type=int, default=20)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--write', action='store_true',
                        help='keep the retyped sources next to the originals')
    args = parser.parse_args(argv)

    retail = json.loads(lab.RETAIL.read_text(encoding='utf-8'))
    elf = lab.Elf(str(lab.ELF_PATH))
    data = elf.section_data(elf.sections[elf.names.index('.debug')])
    records = g.parse_drafts(args.dump)
    improved = 0
    measured = 0
    for address, record in sorted(records.items(), key=lambda item: int(item[0], 16))[:args.limit]:
        key = int(address, 16)
        entry = mb.load_entry(retail, key)
        draft = args.drafts / ('0x%x.cpp' % key)
        if entry is None or not draft.exists():
            continue
        dwarf = dwarf_local_map(elf, next(f for f in retail['functions']
                                          if int(f['address'], 16) == key), data)
        if not dwarf:
            continue
        defsyms = tuple(line.strip() for line in
                        draft.with_suffix('.defsyms').read_text().splitlines()
                        if line.strip())
        base_text, extra = lab.apply_transforms(draft.read_text(encoding='utf-8'),
                                                ('addr-symbols', 'float-literals'))
        defsyms += tuple(extra)
        work = DECOMP / 'build' / 'retype' / ('0x%x' % key)
        work.mkdir(parents=True, exist_ok=True)
        base_source = work / 'base.cpp'
        base_source.write_text(base_text)
        retyped = retype(base_text, dwarf, record.get('locals') or [])
        if retyped == base_text:
            continue
        new_source = work / 'retyped.cpp'
        new_source.write_text(retyped)
        base = lab.compare(base_source, entry, work, lab.TOOLCHAINS['3.0'], '-O3', defsyms)
        test = lab.compare(new_source, entry, work, lab.TOOLCHAINS['3.0'], '-O3', defsyms)
        base_diff = base.get('diff', 10 ** 9)
        test_diff = test.get('diff', 10 ** 9)
        measured += 1
        if test_diff < base_diff:
            improved += 1
        if args.write and test_diff < base_diff:
            (args.drafts / ('0x%x.dwarf.cpp' % key)).write_text(retyped)
        print('%s %-34s base %-6s dwarf %-6s' % (
            address, entry['retail_name'][:34],
            'ERR' if base_diff > 10 ** 8 else base_diff,
            'ERR' if test_diff > 10 ** 8 else test_diff))
    print('measured %d, improved %d' % (measured, improved))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
