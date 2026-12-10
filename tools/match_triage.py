"""Rank retained C++ candidates using their actual linked instruction bytes.

    python -B decomp/tools/match_triage.py --limit 20

Reads source-sweep reports under build/ by default. No compiler is run and no
candidate is installed. An exact artifact still needs a source rebuild.
"""

import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import struct

import dwarf1
import match_lab as lab
from source_sweep import inventory


def current_artifact(raw):
    """Rebase an artifact path recorded before the project moved."""
    if not raw:
        return Path("")
    path = Path(str(raw))
    if path.exists():
        return path
    text = str(raw).replace("\\", "/")
    marker = text.lower().find("/decomp/")
    if marker >= 0:
        candidate = lab.DECOMP.parent / text[marker + 1:]
        if candidate.exists():
            return candidate
    return path


LOADS = {
    0x20: 'signed byte', 0x24: 'unsigned byte',
    0x21: 'signed halfword', 0x25: 'unsigned halfword',
    0x23: 'word', 0x27: 'unsigned word', 0x37: 'doubleword',
    0x1e: 'quadword', 0x31: 'float',
}
STORES = {
    0x28: 'byte', 0x29: 'halfword', 0x2b: 'word',
    0x3f: 'doubleword', 0x1f: 'quadword', 0x39: 'float',
}


def compare(expected, actual, address):
    retail = [w for w, in struct.iter_unpack('<I', expected)]
    built = [w for w, in struct.iter_unpack('<I', actual)]
    edits = []
    changes = []
    # An opcode-only match at the same address is evidence of a type problem.
    # Require equal function lengths to avoid reporting a shifted instruction.
    for i, (want, got) in enumerate(zip(retail, built)):
        if want == got:
            continue
        pc = hex(address + i * 4)
        changes.append(pc)
        if len(retail) != len(built) or want & 0x03ffffff != got & 0x03ffffff:
            continue
        for access, ops in (('load', LOADS), ('store', STORES)):
            if want >> 26 in ops and got >> 26 in ops:
                edits.append(dict(pc=pc, access=access, retail=ops[want >> 26],
                                  build=ops[got >> 26], base=(want >> 21) & 31,
                                  displacement=struct.unpack('<h', struct.pack('<H', want & 0xffff))[0]))
    words = len(changes) + abs(len(retail) - len(built))
    return words, changes[:16], edits


def collect(paths, retail, backlog):
    digest = retail.sha256
    candidates = {}
    counts = Counter()
    for path in paths:
        try:
            report = json.loads(path.read_text(encoding='utf-8-sig'))
        except (OSError, ValueError):
            counts['unreadable_reports'] += 1
            continue
        if not isinstance(report, dict) or report.get('retail_sha256') != digest:
            continue
        counts['matching_reports'] += 1
        for row in report.get('functions', []):
            address = row.get('address')
            best = row.get('best') or {}
            if address not in backlog or not best.get('elf') or not best.get('source'):
                continue
            elf_key = str(current_artifact(best['elf']))
            candidates.setdefault(address, {})[(elf_key, best.get('sha256'))] = (path, best)

    ranked = []
    for address, artifacts in candidates.items():
        entry = backlog[address]
        start = int(address, 16)
        expected = retail.loaded_bytes(start, entry['size'])
        builds = []
        for path, best in artifacts.values():
            try:
                source = current_artifact(best['source'])
                if not source.is_file():
                    raise ValueError('source file missing')
                elf_path = current_artifact(best['elf'])
                elf = lab.Elf(elf_path)
                actual_start, size = elf.function(entry['symbol'])
                actual = elf.loaded_bytes(actual_start, size)
                if actual_start != start or (best.get('sha256') and sha256(actual).hexdigest() != best['sha256']):
                    raise ValueError('artifact differs from reported build')
                words, pcs, edits = compare(expected, actual, start)
            except (OSError, ValueError, struct.error):
                counts['skipped_artifacts'] += 1
                continue
            counts['checked_artifacts'] += 1
            builds.append(dict(address=address, symbol=entry['symbol'], retail_size=len(expected),
                               build_size=size, words=words, differing_pcs=pcs, type_edits=edits,
                               report=str(path), source=str(source), elf=str(elf_path),
                               compiler=best.get('compiler'), opt=best.get('opt'),
                               defsyms=best.get('defsyms', [])))
        if builds:
            ranked.append(min(builds, key=lambda x: (
                x['words'], abs(x['retail_size'] - x['build_size']), -len(x['type_edits']))))
    for row in ranked:
        row['other_words'] = row['words'] - len(row['type_edits'])
    ranked.sort(key=lambda x: (x['words'] != 0, not x['type_edits'],
                               x['other_words'], -x['retail_size'], x['words']))
    return ranked, counts


def add_debug(rows, retail):
    inventory_rows = json.loads(lab.RETAIL.read_text(encoding='utf-8'))['functions']
    offsets = {row['address']: row.get('subprogram_offsets', []) for row in inventory_rows}
    debug = retail.section_data(retail.sections[retail.names.index('.debug')])
    for row in rows:
        for offset in offsets.get(row['address'], []):
            scope = dwarf1.subprogram(debug, int(offset, 16), codewarrior=True, include_locals=True)
            if scope.get('linkage_name') == row['symbol']:
                row['parameters'] = scope['formal_parameters']
                row['locals'] = scope['local_variables']
                break


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('reports', nargs='*', type=Path)
    parser.add_argument('--limit', type=int, default=20, help='rows to print and annotate with DWARF')
    parser.add_argument('--output', type=Path, default=lab.DECOMP / 'build' / 'match-triage.json')
    args = parser.parse_args()
    if args.limit < 0:
        parser.error('--limit must be nonnegative')
    retail = lab.Elf(lab.ELF_PATH)
    backlog = {row['address']: row for row in inventory(retail, [])}
    paths = args.reports or sorted((lab.DECOMP / 'build').rglob('*report.json'))
    rows, counts = collect(paths, retail, backlog)
    add_debug(rows[:args.limit], retail)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(dict(counts=counts, candidates=rows), indent=2) + '\n',
                           encoding='utf-8')
    print(f'{len(rows)} unmatched functions with checked builds; {counts["checked_artifacts"]} artifacts checked')
    for row in rows[:args.limit]:
        print(f'{row["address"]} {row["words"]:>3} words off, '
              f'{len(row["type_edits"])} type clues  {row["symbol"]}')
        for edit in row['type_edits'][:4]:
            print(f'  {edit["pc"]} {edit["access"]}: {edit["build"]} -> {edit["retail"]}')
    print(args.output)


if __name__ == '__main__':
    main()
