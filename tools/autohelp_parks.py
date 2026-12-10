"""Retry near-miss parks with the vu0.h conversion helpers at their explicit cast sites.

The conversion-helper rule (TOOLS.md, build/fable/PATTERNS.md): retail often
converts through Vu0IntToFloat / Vu0FloatToInt (in-place mtc1+cvt.s.w /
cvt.w.s+mfc1, and they switch off MWCC's cross-block load CSE and sign-extend
removal), where a C cast converts through a fresh register.  This is the
tool-grade version of build/fable/autohelp.py: for every unregistered park of
build/*/near*miss*.txt whose draft has an int/float cast, it rebuilds the
draft with 3.0b50 and

  base       the draft as it is
  all        every cast site replaced
  site k     one site replaced (each site in turn)
  greedy     the improving sites combined, best first
  +strip     the best variant with `#pragma opt_*/peephole/scheduling` lines
             and `volatile ` removed (helpers make many of those workarounds
             unnecessary)

Cast sites: `(int)(` -> `Vu0FloatToInt(`, `(float)(` -> `Vu0IntToFloat(`,
`(float)name` -> `Vu0IntToFloat(name)`.  Candidates are written to
build/autohelp/<addr>/; the summary goes to build/autohelp/REPORT.md.

  python -B tools/autohelp_parks.py [--skip-ledger fable] [--max-sites 10] [--only 0xADDR ...]
"""
import argparse
import json
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
import shuffle  # noqa: E402
import workbench as wb  # noqa: E402

B50 = DECOMP / 'build' / 'toolchains' / 'mwcps2-3.0b50-030527' / 'mwccps2.exe'
OUT = DECOMP / 'build' / 'autohelp'
STRIP_PRAGMA = re.compile(r'^[ \t]*#pragma (opt_\w+|peephole|scheduling) \w+[ \t]*\r?\n', re.M)


def cast_sites(text):
    sites = [(m.start(), m.end(), 'Vu0FloatToInt(') for m in re.finditer(r'\(int\)\s*\(', text)]
    sites += [(m.start(), m.end(), 'Vu0IntToFloat') for m in re.finditer(r'\(float\)(?=\s*\()', text)]
    sites += [(m.start(), m.end(), 'Vu0IntToFloat(%s)' % m.group(1))
              for m in re.finditer(r'\(float\)\s*([A-Za-z_][\w.\->]*(?:\[[^\]]*\])*)', text)]
    sites.sort()
    return sites


def apply(text, sites, chosen):
    for i in sorted(chosen, reverse=True):
        start, end, rep = sites[i]
        text = text[:start] + rep + text[end:]
    if 'vu0.h' not in text:
        text = '#include "include/vu0.h"\n' + text
    return text


def score(target, text, name, folder):
    path = folder / (name + target.source.suffix)
    path.write_text(text, encoding='utf-8')
    config = dict(target.config, compiler=str(B50))
    result = wb.build_score(path, target.function, config, work=folder / 'build')
    if result.get('error'):
        return None
    return 0 if result['ok'] else result['diff']


def run_park(address, row, max_sites):
    target, reason = shuffle.target_for_row(row)
    if target is None:
        return None
    target.function = wb.resolve(hex(address), quiet=True)
    text = target.source.read_text(encoding='utf-8', errors='replace')
    sites = cast_sites(text)
    if not sites:
        return None
    sites = sites[:max_sites]
    folder = OUT / ('%x' % address)
    folder.mkdir(parents=True, exist_ok=True)
    tried = {}
    base = score(target, text, 'base', folder)
    tried['base'] = base
    best = (base if base is not None else 10 ** 9, 'base', text)
    allv = apply(text, sites, range(len(sites)))
    tried['all'] = score(target, allv, 'all', folder)
    if tried['all'] is not None and tried['all'] < best[0]:
        best = (tried['all'], 'all', allv)
    singles = []
    for i in range(len(sites)):
        variant = apply(text, sites, [i])
        words = score(target, variant, 'site%d' % i, folder)
        tried['site%d' % i] = words
        if words is not None and base is not None and words < base:
            singles.append((words, i))
        if words is not None and words < best[0]:
            best = (words, 'site%d' % i, variant)
    chosen = []
    current = base
    for words, i in sorted(singles):
        variant = apply(text, sites, chosen + [i])
        got = score(target, variant, 'greedy_' + '_'.join(map(str, chosen + [i])), folder)
        if got is not None and current is not None and got < current:
            chosen.append(i)
            current = got
            if got < best[0]:
                best = (got, 'greedy ' + ','.join(map(str, chosen)), variant)
    stripped = STRIP_PRAGMA.sub('', best[2]).replace('volatile ', '')
    if stripped != best[2]:
        words = score(target, stripped, 'best_strip', folder)
        tried['best+strip'] = words
        if words is not None and words < best[0]:
            best = (words, best[1] + ' +strip', stripped)
    (folder / ('best' + target.source.suffix)).write_text(best[2], encoding='utf-8')
    return {'address': wb.hexaddr(address), 'name': target.function.get('name'),
            'ledger_words': row.get('words'), 'source': str(target.source.relative_to(DECOMP)).replace('\\', '/'),
            'sites': len(sites), 'base': base, 'best': best[0] if best[0] < 10 ** 9 else None,
            'how': best[1], 'tried': tried,
            'best_source': str((folder / ('best' + target.source.suffix)).relative_to(DECOMP)).replace('\\', '/')}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--skip-ledger', nargs='*', default=['fable'],
                        help='skip rows of ledgers under build/<name>*/ (default: fable)')
    parser.add_argument('--max-sites', type=int, default=10)
    parser.add_argument('--only', nargs='*', default=None)
    parser.add_argument('--from', dest='start', default=None, help='resume at this address')
    parser.add_argument('--append', action='store_true', help='keep the rows of build/autohelp/report.json')
    args = parser.parse_args(argv)
    rows = shuffle.ledger_rows(sorted(set((DECOMP / 'build').glob('*/near*miss*.txt'))))
    registered = set(wb.manifest_by_address())
    only = {wb.parse_int(a) for a in args.only} if args.only else None
    report = json.loads((OUT / 'report.json').read_text(encoding='utf-8')) \
        if args.append and (OUT / 'report.json').exists() else []
    start = wb.parse_int(args.start) if args.start else 0
    OUT.mkdir(parents=True, exist_ok=True)
    for address, row in sorted(rows.items()):
        if address in registered or (only and address not in only) or address < start:
            continue
        ledger_dir = Path(row['ledger']).parent.name
        if any(ledger_dir.startswith(s) for s in args.skip_ledger or []):
            continue
        try:
            entry = run_park(address, row, args.max_sites)
        except (Exception, SystemExit) as exc:  # noqa: BLE001
            print('%s error %s' % (wb.hexaddr(address), str(exc)[:100]), flush=True)
            continue
        if entry is None:
            continue
        report.append(entry)
        print('%s %-30s ledger %5s  base %5s  best %5s  (%s, %d sites)' % (
            entry['address'], (entry['name'] or '')[:30], entry['ledger_words'], entry['base'],
            entry['best'], entry['how'], entry['sites']), flush=True)
        (OUT / 'report.json').write_text(json.dumps(report, indent=1), encoding='utf-8')

    def gain(e):
        return (e['base'] or 0) - (e['best'] if e['best'] is not None else e['base'] or 0)
    lines = ['# Conversion helpers at cast sites of parked drafts (tools/autohelp_parks.py)', '',
             '%d parks with cast sites; %d improve, %d reach 0.' % (
                 len(report), sum(1 for e in report if gain(e) > 0), sum(1 for e in report if e['best'] == 0)), '',
             '| park | ledger | base | best | how | sites | best source |', '|---|---:|---:|---:|---|---:|---|']
    for e in sorted(report, key=lambda e: (e['best'] != 0, -gain(e), e['address'])):
        lines.append('| %s %s | %s | %s | %s | %s | %d | `%s` |' % (
            e['address'], e['name'], e['ledger_words'], e['base'], e['best'], e['how'], e['sites'],
            e['best_source']))
    (OUT / 'REPORT.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('wrote build/autohelp/REPORT.md')


if __name__ == '__main__':
    main()
