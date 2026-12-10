"""Benchmark shared source repairs against the same unmodified drafts."""

import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re
import struct
import time

import source_sweep as sweep


SQRT_HELPER = '''static inline float retail_sqrt_s(float value)
{
    float result;
    asm("sqrt.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

'''


def repair(text, code, retail):
    changes = []
    definitions = []

    def replace(pattern, replacement, name):
        nonlocal text
        text, hits = re.subn(pattern, replacement, text)
        if hits:
            changes.append({'rule': name, 'edits': hits})

    replace(r'\bunsigned[ \t]+unsigned[ \t]+(?=(?:char|short|int|long)\b)',
            'unsigned ', 'duplicate unsigned qualifier')
    if re.search(r'\bsbyte\b', text) and not re.search(r'\b(?:typedef|using)\b[^;]*\bsbyte\b', text):
        text = 'typedef signed char sbyte;\n' + text
        changes.append({'rule': 'Ghidra signed byte alias', 'edits': 1})
    if re.search(r'\bCONCAT22\s*\(', text) and not re.search(
            r'\b(?:int|long|short)\s+CONCAT22\s*\(', text):
        replace(r'\bCONCAT22(?=\s*\()', 'retail_concat22', 'Ghidra two-halfword concatenation')
        text = (
            'static inline unsigned int retail_concat22(unsigned short high, unsigned short low)\n'
            '{\n'
            '    return (static_cast<unsigned int>(high) << 16) | low;\n'
            '}\n\n' + text
        )
    # These drafts spell the EE single-precision instruction as a Ghidra pseudo-op.
    has_sqrt = any(word & 0xffe0003f == 0x46000004
                   for word, in struct.iter_unpack('<I', code))
    if has_sqrt and not re.search(r'\b(?:float|double)\s+SQRT\s*\(', text):
        prior = text
        replace(r'\bSQRT(?=\s*\()', 'retail_sqrt_s', 'EE square-root pseudo-op')
        if text != prior:
            text = SQRT_HELPER + text

    # Ghidra sometimes casts scalar words to the pointer type of a double
    # indirection. The final lvalue in these assignments is unsigned long.
    replace(r'(\*\*\(\s*unsigned long\s*\*\s*\*\s*\)[^;=\n]*=\s*)'
            r'\(\s*unsigned long\s*\*\s*\)(?=\s*\([^;]*(?:\||0x[\da-fA-F]+))',
            r'\1(unsigned long)', 'quadword packet scalar value')
    replace(r'\(char\s*\*\)\s*([A-Za-z_]\w*)\s*\|\s*(0x[\da-fA-F]+)',
            r'(unsigned int)(char*)\1 | \2', '32-bit pointer bitwise operand')
    replace(r'(\*\(\s*int\s*\*\s*\)[^;=\n]*=\s*)'
            r'(\(\(char\s*\*\)\w+\s*\+\s*0x[\da-fA-F]+\))(?=\s*;)',
            r'\1(int)\2', '32-bit stored address')

    returned = re.search(r'^([A-Za-z_]\w*)[ \t]*\*[ \t]*(?:\w+::)?\w+\([^;{}]*\)'
                         r'\s*\{', text, re.M)
    if returned and returned[1] not in {'void', 'char'}:
        for variable in sorted(set(re.findall(
                r'\b(?:void|char|unsigned char)\s*\*\s*(\w+)\s*;', text))):
            replace(r'\breturn\s+' + re.escape(variable) + r'\s*;',
                    f'return ({returned[1]}*){variable};', 'recovered pointer return type')

    declarations = []
    for name in sorted(set(re.findall(
            r'\(unsigned long\)\s*(_DAT_[\da-fA-F]{8})\s*>>\s*(?:0x20|32)\b', text))):
        if not re.search(r'\(unsigned int\)\s*' + re.escape(name) + r'\b', text):
            continue
        if re.search(r'\bextern\b[^;\n]*\b' + re.escape(name) + r'\b', text):
            continue
        address = int(name.rsplit('_', 1)[1], 16)
        if address % 8:
            continue
        try:
            retail.loaded_bytes(address, 8)
        except ValueError:
            continue
        declarations.append(f'extern "C" const unsigned long {name};')
        definitions.append(f'{name}={address:#x}')
    if declarations:
        changes.append({'rule': 'file-backed split 64-bit constant', 'edits': len(declarations)})
        text = '\n'.join(declarations) + '\n' + text
    return text, changes, definitions


def run_pair(entry, retail, output, budget):
    address = int(entry['address'], 16)
    expected = retail.loaded_bytes(address, entry['size'])
    if not entry['drafts']:
        return dict(entry, outcome='needs_draft')
    seed = Path(entry['drafts'][0])
    original = seed.read_text(encoding='utf-8-sig')
    text, changes, definitions = repair(original, expected, retail)
    target = {**entry, 'drafts': [str(seed)]}
    before = sweep.search(target, retail, output / 'baseline', budget)
    if not changes:
        return dict(entry, baseline=before, outcome='no_applicable_rule')

    seeds = output / 'repaired-drafts'
    source = seeds / seed.name
    source.write_text(text, encoding='utf-8')
    sidecar = seed.with_suffix('.defsyms')
    if sidecar.is_file() or definitions:
        original_definitions = sidecar.read_text().splitlines() if sidecar.is_file() else []
        source.with_suffix('.defsyms').write_text(
            '\n'.join(dict.fromkeys([*original_definitions, *definitions])) + '\n')
    after = sweep.search({**target, 'drafts': [str(source)]}, retail, output / 'repaired', budget)
    old = before.get('best')
    new = after.get('best')
    if after['status'] == 'exact' and before['status'] != 'exact':
        outcome = 'new_exact'
    elif not old and new:
        outcome = 'build_recovered'
    elif old and new and new['words'] < old['words']:
        outcome = 'closer'
    elif old and (not new or new['words'] > old['words']):
        outcome = 'worse'
    else:
        outcome = 'unchanged'
    return dict(entry, repairs=changes, baseline=before, repaired=after, outcome=outcome)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('backlog', type=Path, help='source sweep review report')
    parser.add_argument('--unit', action='append', required=True)
    parser.add_argument('--min-size', type=int, default=512)
    parser.add_argument('--max-size', type=int, default=2048)
    parser.add_argument('--budget', type=int, default=6)
    parser.add_argument('--jobs', type=int, default=12)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    if args.budget < 1 or args.jobs < 1 or not 0 <= args.min_size <= args.max_size:
        parser.error('invalid budget, job count, or size range')
    retail = sweep.lab.Elf(sweep.lab.ELF_PATH)
    backlog = json.loads(args.backlog.read_text(encoding='utf-8'))
    if backlog['retail_sha256'] != retail.sha256:
        parser.error('backlog describes a different retail executable')
    entries = [row for row in backlog['functions']
               if row['unit'] in args.unit and row['status'] != 'exact'
               and args.min_size <= row['size'] <= args.max_size]
    output = args.output.resolve()
    for directory in ('baseline', 'repaired', 'repaired-drafts'):
        (output / directory).mkdir(parents=True, exist_ok=True)
    started = time.monotonic()
    with ThreadPoolExecutor(max_workers=args.jobs) as jobs:
        rows = list(jobs.map(lambda row: run_pair(row, retail, output, args.budget), entries))
    compiled_before = sum('best' in row.get('baseline', {}) for row in rows)
    compiled_after = sum('best' in row.get('repaired', row.get('baseline', {})) for row in rows)
    report = dict(seconds=round(time.monotonic() - started, 2), selected=len(rows),
                  compiled_before=compiled_before, compiled_after=compiled_after,
                  outcomes=dict(Counter(row['outcome'] for row in rows)),
                  new_exact_bytes=sum(row['size'] for row in rows if row['outcome'] == 'new_exact'),
                  functions=rows)
    path = output / 'report.json'
    path.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print({key: val for key, val in report.items() if key != 'functions'})
    print(path)


if __name__ == '__main__':
    main()
