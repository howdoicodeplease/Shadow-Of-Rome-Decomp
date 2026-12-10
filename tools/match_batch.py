"""Batch runner for match_lab.

Runs the match_lab variant search over many candidates and reports exact
matches.  Base sources come from three places, in order:

  * `--partials`   every manifest entry that is not yet verified
  * `--drafts`     Ghidra drafts under decomp/build/ghidra-pipeline/drafts
  * `--addresses`  an explicit comma-separated list

Only a small variant set is used by default (`--max-subset 1`) because the
point is breadth: find candidates that are one transform away, then re-run
`match_lab.py` on those with a deeper subset.

    python decomp/tools/match_batch.py --partials --jobs 8
    python decomp/tools/match_batch.py --drafts --limit 60 --jobs 8
"""

import argparse
import concurrent.futures
import json
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))

import match_lab as lab  # noqa: E402


def load_entry(retail, address):
    found = next((f for f in retail['functions'] if int(f['address'], 16) == address), None)
    if found is None:
        return None
    symbol = found['names'][0]
    try:
        import dwarf1
        elf = lab.Elf(str(lab.ELF_PATH))
        data = elf.section_data(elf.sections[elf.names.index('.debug')])
        sub = dwarf1.subprogram(data, int(found['subprogram_offsets'][0], 16),
                                codewarrior=True, include_locals=True)
        symbol = sub.get('linkage_name') or symbol
    except Exception:  # noqa: BLE001
        pass
    return {
        'address': found['address'],
        'size': int(found['size']),
        'symbol': symbol,
        'retail_name': found['names'][0],
        'unit': (found.get('compilation_units') or [{}])[0].get('source', 'c_recovered.cpp'),
    }


def candidate_sources(args):
    retail = json.loads(lab.RETAIL.read_text(encoding='utf-8'))
    manifest = json.loads(lab.MANIFEST.read_text(encoding='utf-8'))
    configured = {int(e['address'], 16) for e in manifest['functions']}
    ledger = json.loads((DECOMP / 'build' / 'retail-functions.results.json').read_text(encoding='utf-8'))
    verified = set()
    for f in ledger['functions']:
        if (f.get('retained_best') or f.get('best') or {}).get('match'):
            verified.add(int(f['id'].split(':')[0], 16))
    results = {}

    def add(address, path, defsyms=()):
        if address in verified or address in results:
            return
        results[address] = (path, tuple(defsyms))

    if args.partials:
        for entry in manifest['functions']:
            address = int(entry['address'], 16)
            source = DECOMP / Path(entry['variants'][0]['source']).relative_to('../')
            if source.exists():
                add(address, source)

    if args.drafts:
        for path in sorted((DECOMP / 'build' / 'ghidra-pipeline' / 'drafts').glob('*.base.cpp')):
            m = re.match(r'(0x[0-9a-f]+)', path.name)
            if m:
                add(int(m.group(1), 16), path)

    if args.call_drafts:
        folder = Path(args.call_drafts)
        wanted = None
        if args.addresses:
            wanted = {int(t.strip(), 16) for t in args.addresses.split(',') if t.strip()}
        for path in sorted(folder.glob('*.cpp')):
            m = re.match(r'(0x[0-9a-f]+)', path.name)
            if not m:
                continue
            address = int(m.group(1), 16)
            if wanted is not None and address not in wanted:
                continue
            defsyms = ()
            side = path.with_suffix('.defsyms')
            if side.exists():
                defsyms = tuple(line.strip() for line in side.read_text(encoding='utf-8').splitlines()
                                 if line.strip())
            add(address, path, defsyms)

    if args.addresses:
        for token in args.addresses.split(','):
            address = int(token.strip(), 16)
            entry = next((e for e in manifest['functions']
                          if int(e['address'], 16) == address), None)
            if entry is not None:
                add(address, DECOMP / Path(entry['variants'][0]['source']).relative_to('../'))
                continue
            draft = DECOMP / 'build' / 'ghidra-pipeline' / 'drafts' / ('0x%x.base.cpp' % address)
            if draft.exists():
                add(address, draft)

    return retail, results


def search(retail, item, max_subset, retry=False, prefix=()):
    """Search one candidate over every subset up to max_subset."""
    address, (source, base_defsyms) = item
    entry = load_entry(retail, address)
    if entry is None:
        return None
    base = source.read_text(encoding='utf-8')
    best = None
    seen = set()
    for names in lab.subset_variants(max_subset):
        full = tuple(prefix) + tuple(names)
        if full in seen:
            continue
        seen.add(full)
        try:
            text, extra = lab.apply_transforms(base, full)
        except Exception:  # noqa: BLE001
            continue
        defsyms = tuple(base_defsyms) + tuple(extra)
        label = '+'.join(full) if full else 'base'
        vdir = DECOMP / 'build' / 'match-batch' / ('0x%x' % address) / re.sub(r'[^\w+-]', '_', label)
        vdir.mkdir(parents=True, exist_ok=True)
        variant_source = vdir / 'source.cpp'
        variant_source.write_text(text, encoding='utf-8')
        for flags in (('-Cpp_exceptions=off',),
                      ('-Cpp_exceptions=off', '-opt', 'full')):
            for toolchain, optim, _ in lab.ATTEMPTS:
                result = lab.compare(variant_source, entry, vdir,
                                     lab.TOOLCHAINS[toolchain], optim, defsyms,
                                     extra_flags=flags)
                result.update({'toolchain': toolchain, 'opt': optim, 'label': label,
                               'source': variant_source, 'defsyms': defsyms,
                               'extra_flags': flags,
                               'address': entry['address'], 'name': entry['symbol'],
                               'size': entry['size'], 'unit': entry['unit'],
                               'retail_name': entry.get('retail_name',
                                                        entry['symbol'].split('__')[0])})
                if best is None or result['diff'] < best['diff'] or result['ok']:
                    best = result
                if result['ok']:
                    return best
    return best


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--partials', action='store_true')
    parser.add_argument('--drafts', action='store_true')
    parser.add_argument('--call-drafts', help='directory of call_draft.py outputs')
    parser.add_argument('--addresses')
    parser.add_argument('--limit', type=int, default=0)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--max-subset', type=int, default=1)
    parser.add_argument('--deepen', type=int, default=0,
                        help='re-search the N closest near-misses with a deeper subset')
    parser.add_argument('--with-transform', action='append', default=[],
                        help='transform applied to every variant (repeatable)')
    parser.add_argument('--report', type=Path,
                        default=DECOMP / 'build' / 'last-batch-report.json',
                        help='write the ranked rows as JSON for triage.py')
    parser.add_argument('--apply', action='store_true')
    args = parser.parse_args(argv)

    retail, sources = candidate_sources(args)
    items = sorted(sources.items())
    if args.limit:
        items = items[:args.limit]
    print('candidates:', len(items))

    best_rows = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for result in pool.map(
                lambda item: search(retail, item, args.max_subset,
                                    prefix=tuple(args.with_transform)), items):
            if result is not None:
                best_rows.append(result)
    best_rows.sort(key=lambda r: (not r['ok'], r['diff']))

    if args.deepen:
        near = [r for r in best_rows if not r['ok'] and r['diff'] <= 12][:args.deepen]
        if near:
            print('deepening:', len(near), 'candidates at subset', args.max_subset + 1)
            # Re-read the original draft, not the winning variant.
            originals = dict(sources)
            deepen_items = [(int(r['address'], 16), originals[int(r['address'], 16)])
                            for r in near]
            with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
                for result in pool.map(
                        lambda item: search(retail, item, args.max_subset + 1,
                                            prefix=tuple(args.with_transform)), deepen_items):
                    if result is None:
                        continue
                    for index, old in enumerate(best_rows):
                        if old['address'] == result['address'] and result['diff'] < old['diff']:
                            best_rows[index] = result
            best_rows.sort(key=lambda r: (not r['ok'], r['diff']))

    matches = [r for r in best_rows if r['ok']]
    print('exact:', len(matches), ' best-nonzero:', sum(1 for r in best_rows if not r['ok']))
    for r in best_rows[:30]:
        print('%s %4d %-8s %s %-9s %-3s %s %s' % (
            r['address'], r['size'], 'MATCH' if r['ok'] else 'diff %d' % r['diff'],
            r['label'], r['toolchain'], r['opt'], r['name'][:40], r['unit']))

    if args.report:
        rows = []
        for r in best_rows:
            row = {k: (str(v) if isinstance(v, Path) else v) for k, v in r.items()
                   if k not in ('actual', 'expected')}
            rows.append(row)
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(rows, indent=1) + '\n', encoding='utf-8')
        print('report:', args.report)

    if args.apply and matches:
        for r in matches:
            lab.apply_match(r, r, r['retail_name'])
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
