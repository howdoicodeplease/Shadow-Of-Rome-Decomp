"""Propagate retail global load/store types and rebuild affected C++ drafts."""

import argparse
from collections import defaultdict
import json
from pathlib import Path
import re
import struct
from time import monotonic

import match_lab as lab
from match_triage import LOADS, STORES


LOAD_TYPES = {
    'signed byte': 'signed char', 'unsigned byte': 'unsigned char',
    'signed halfword': 'short', 'unsigned halfword': 'unsigned short',
    'word': 'unsigned int', 'unsigned word': 'unsigned int',
    'doubleword': 'unsigned long', 'quadword': '__int128', 'float': 'float',
}
STORE_TYPES = {**LOAD_TYPES, 'byte': 'unsigned char', 'halfword': 'unsigned short'}
GLOBAL = re.compile(r'\*\(\s*(?:unsigned\s+|signed\s+)?(?:char|short|int|long|float|__int128)\s*\*\s*\)'
                    r'\s*(?:\(\s*(?:unsigned\s+|signed\s+)?(?:char|short|int|long|float|__int128)\s*\*\s*\)\s*)?'
                    r'(?P<name>[A-Za-z_]\w*)\b(?!\s*\[)')


def symbols(row):
    return {name: int(address, 0) for definition in row.get('defsyms', [])
            for name, address in [definition.split('=', 1)]
            if re.fullmatch(r'0x[0-9a-fA-F]+', address)}


def global_address(retail, start, edit):
    pc = int(edit['pc'], 16)
    base = edit['base']
    if pc < start + 4 or base == 0:
        return None
    prior, = struct.unpack('<I', retail.loaded_bytes(pc - 4, 4))
    if prior >> 26 == 0x0f and (prior >> 16) & 31 == base:
        return (((prior & 0xffff) << 16) + edit['displacement']) & 0xffffffff
    return None


def learned_types(rows, retail):
    evidence = defaultdict(list)
    for row in rows:
        known = set(symbols(row).values())
        for edit in row['type_edits']:
            address = global_address(retail, int(row['address'], 16), edit)
            if address not in known:
                continue
            access = edit['access']
            types = LOAD_TYPES if access == 'load' else STORE_TYPES
            evidence[address, access].append(dict(pc=edit['pc'], type=types[edit['retail']]))
    return evidence


def verified_types(retail, backlog, addresses, evidence):
    manifest = json.loads(lab.MANIFEST.read_text(encoding='utf-8-sig'))['functions']
    for row in manifest:
        start = int(row['address'], 16)
        if hex(start) in backlog:
            continue
        code = retail.loaded_bytes(start, row['size'])
        prior = 0
        for i, (word,) in enumerate(struct.iter_unpack('<I', code)):
            base = (word >> 21) & 31
            op = word >> 26
            if base and prior >> 26 == 0x0f and (prior >> 16) & 31 == base:
                offset = (word & 0xffff) - (0x10000 if word & 0x8000 else 0)
                address = (((prior & 0xffff) << 16) + offset) & 0xffffffff
                if address in addresses:
                    if op in LOADS:
                        evidence[address, 'load'].append(
                            dict(pc=hex(start + 4 * i), type=LOAD_TYPES[LOADS[op]], verified=True))
                    elif op in STORES:
                        evidence[address, 'store'].append(
                            dict(pc=hex(start + 4 * i), type=STORE_TYPES[STORES[op]], verified=True))
            prior = word


def rewrite(source, names, types):
    changes = []

    def replace(match):
        name = match['name']
        address = names.get(name)
        if address is None:
            return match[0]
        suffix = source[match.end():].lstrip()
        if suffix.startswith(('++', '--', '+=', '-=', '*=', '/=', '&=', '|=', '^=', '<<=', '>>=', '%=')):
            return match[0]
        access = 'store' if suffix.startswith('=') and not suffix.startswith('==') else 'load'
        new_type = types.get((address, access))
        if new_type is None:
            return match[0]
        replacement = f'*({new_type}*){name}'
        if replacement != match[0]:
            changes.append(dict(symbol=name, address=hex(address), access=access, type=new_type))
        return replacement

    return GLOBAL.sub(replace, source), changes


def main():
    from concurrent.futures import ThreadPoolExecutor
    from source_sweep import inventory, search

    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--queue', type=Path, default=lab.DECOMP / 'build' / 'match-triage.json')
    parser.add_argument('--output', type=Path, default=lab.DECOMP / 'build' / 'type-repair-batch')
    parser.add_argument('--jobs', type=int, default=6)
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error('--jobs must be positive')
    started = monotonic()
    retail = lab.Elf(lab.ELF_PATH)
    rows = json.loads(args.queue.read_text(encoding='utf-8'))['candidates']
    evidence = learned_types(rows, retail)
    backlog = {row['address']: row for row in inventory(retail, [])}
    known_globals = {address for row in rows for address in symbols(row).values()}
    verified_types(retail, backlog, known_globals, evidence)
    types = {}
    for key, observations in evidence.items():
        choices = {item['type'] for item in observations}
        if len(choices) == 1:
            types[key] = choices.pop()
    out = args.output.resolve()
    drafts = out / 'drafts'
    matches = out / 'matches'
    drafts.mkdir(parents=True, exist_ok=True)
    matches.mkdir(exist_ok=True)
    work = []
    for row in rows:
        address = row['address']
        source = Path(row['source'])
        if address not in backlog or not source.is_file():
            continue
        patched, changes = rewrite(source.read_text(encoding='utf-8-sig'), symbols(row), types)
        if changes:
            path = drafts / f'{address}.cpp'
            path.write_text(patched, encoding='utf-8')
            path.with_suffix('.defsyms').write_text('\n'.join(row['defsyms']) + '\n', encoding='utf-8')
            work.append((dict(backlog[address], drafts=[str(path)]), row, changes))

    def build(item):
        entry, prior, changes = item
        return dict(search(entry, retail, matches, 3), previous_words=prior['words'], changes=changes)

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = list(pool.map(build, work))
    exact = [r for r in results if r['status'] == 'exact']
    improved = [r for r in results if r.get('best', {}).get('words', r['previous_words']) < r['previous_words']]
    report = dict(retail_sha256=retail.sha256, functions=results,
                  exact_bytes=sum(r['size'] for r in exact), improved=len(improved),
                  elapsed_seconds=round(monotonic() - started, 2),
                  type_index=[dict(address=hex(address), access=access, type=types.get((address, access)),
                                   evidence=observations)
                              for (address, access), observations in sorted(evidence.items())])
    (out / 'report.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(f'{len(types)} global access types, {len(results)} rebuilds, {len(improved)} improved, '
          f'{len(exact)} exact ({report["exact_bytes"]} bytes), {report["elapsed_seconds"]} seconds')
    print(out / 'report.json')


if __name__ == '__main__':
    main()
