"""Near-miss parks with drafts built for an old compiler or with hand-rotated loops, rebuilt with 3.0b50.

The project switched to mwcps2 3.0b50 on 2026-12-06.  A park whose build.py
still pins another compiler, such as 3.0-011126, scores against the wrong
code generator; Fable matched a big10 park that was 42 words off only for
that reason.  Drafts written for the old compiler also carry hand-rotated
loops (`if (c) do { ... } while (c);`) that 3.0b50 rotates by itself.

For every unregistered row of build/*/near*miss*.txt this collects every
build/<dir>/<addr>/build.py and build/<dir>/<sub>/<addr>/build.py of the
address, plus the ledger's own draft, and flags
  old compiler   a build.py whose CONFIG names another compiler than 3.0b50
  do-while       `if (...) do {` / `if (...) { do {` loops in the draft
then rebuilds each flagged draft twice, with its own config and with 3.0b50
(same flags, defsyms, gp):
  own            words with the build.py as written
  b50            words with 3.0b50
-> build/stale_parks/REPORT.md and report.json, best gain first.  Owners
rewrite the ones that improve (drop the hand rotation, keep the logic).

  python -B tools/stale_parks.py            list and rebuild
  python -B tools/stale_parks.py --no-build list only
"""
import argparse
import json
import os
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
import shuffle  # noqa: E402
import workbench as wb  # noqa: E402

B50 = DECOMP / 'build' / 'toolchains' / 'mwcps2-3.0b50-030527' / 'mwccps2.exe'
OUT = DECOMP / 'build' / 'stale_parks'
SKIP = {'toolchains', 'shuffle', 'stale_parks', 'ipa_parks', 'rank', 'kit'}
DO_WHILE = re.compile(r'\bif\s*\([^;{]*\)\s*(?:\{\s*)?do\s*\{', re.S)


def compiler_name(path):
    text = str(path).replace('\\', '/')
    m = re.search(r'toolchains/([^/]+)/', text)
    return m.group(1) if m else text


def build_scripts():
    """{address: [build.py, ...]} for build/<dir>/<addr>/ and build/<dir>/<sub>/<addr>/."""
    found = {}
    root = DECOMP / 'build'
    for top in os.scandir(root):
        if not top.is_dir() or top.name in SKIP:
            continue
        for level1 in os.scandir(top.path):
            if not level1.is_dir():
                continue
            for folder in [level1] + [d for d in os.scandir(level1.path) if d.is_dir()]:
                script = Path(folder.path) / 'build.py'
                if re.fullmatch(r'[0-9a-f]{5,6}', folder.name) and script.exists():
                    found.setdefault(int(folder.name, 16), []).append(script)
    return found


def score(source, function, config, work):
    result = wb.build_score(source, function, config, work=work)
    if result.get('error'):
        return None
    return 0 if result['ok'] else result['diff']


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--no-build', action='store_true')
    args = parser.parse_args(argv)
    rows = shuffle.ledger_rows(sorted(set((DECOMP / 'build').glob('*/near*miss*.txt'))))
    registered = set(wb.manifest_by_address())
    scripts = build_scripts()
    report = []
    for address, row in sorted(rows.items()):
        if address in registered:
            continue
        try:
            function = wb.resolve(hex(address), quiet=True)
        except SystemExit:
            continue
        drafts = []                       # (label, source, config)
        for script in scripts.get(address, []):
            try:
                source, config, _ = shuffle.load_build_py(script)
            except Exception:  # noqa: BLE001
                continue
            drafts.append((str(script.relative_to(DECOMP)).replace('\\', '/'), source, config))
        target, _ = shuffle.target_for_row(row)
        if target is not None and not any(d[1] == target.source for d in drafts):
            drafts.append(('ledger ' + str(target.source.relative_to(DECOMP)).replace('\\', '/'),
                           target.source, target.config))
        for label, source, config in drafts:
            compiler = compiler_name(config.get('compiler', ''))
            try:
                loops = len(DO_WHILE.findall(Path(source).read_text(encoding='utf-8', errors='replace')))
            except OSError:
                continue
            old = '3.0b50' not in compiler
            if not (old or loops):
                continue
            entry = {'address': wb.hexaddr(address), 'name': function.get('name'),
                     'ledger_words': row.get('words'), 'draft': label,
                     'source': str(Path(source).relative_to(DECOMP)).replace('\\', '/'),
                     'compiler': compiler, 'do_while': loops,
                     'ledger_source': row.get('source')}
            if not args.no_build:
                work = OUT / ('%x' % address) / ('%d' % len([e for e in report if e['address'] == entry['address']]))
                entry['own'] = score(source, function, config, work / 'own')
                entry['b50'] = entry['own'] if not old else \
                    score(source, function, dict(config, compiler=str(B50)), work / 'b50')
            report.append(entry)
            print('%s %-30s ledger %5s  own %5s  b50 %5s  %-22s do-while=%d  %s' % (
                entry['address'], (entry['name'] or '')[:30], entry['ledger_words'],
                entry.get('own', '-'), entry.get('b50', '-'), compiler, loops, label), flush=True)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'report.json').write_text(json.dumps(report, indent=1), encoding='utf-8')

    def best(e):
        return e['b50'] if e.get('b50') is not None else 10 ** 6

    def beats_ledger(e):
        return e.get('b50') is not None and e['ledger_words'] is not None and e['b50'] < e['ledger_words']
    lines = ['# Park drafts on an old compiler or with hand-rotated loops (tools/stale_parks.py)', '',
             '%d drafts of %d parks; %d pin another compiler than 3.0b50, %d have `if (...) do {` loops; '
             '%d beat the ledger figure when built with 3.0b50.' % (
                 len(report), len({e['address'] for e in report}),
                 sum(1 for e in report if '3.0b50' not in e['compiler']),
                 sum(1 for e in report if e['do_while']), sum(1 for e in report if beats_ledger(e))), '',
             '| park | ledger | own build | 3.0b50 | compiler | do-while | draft |',
             '|---|---:|---:|---:|---|---:|---|']
    for e in sorted(report, key=lambda e: (not beats_ledger(e), best(e) - (e['ledger_words'] or 0), e['address'])):
        lines.append('| %s %s | %s | %s | %s%s | %s | %d | `%s` |' % (
            e['address'], e['name'], e['ledger_words'],
            'err' if e.get('own') is None else e['own'],
            'err' if e.get('b50') is None else e['b50'], ' **better**' if beats_ledger(e) else '',
            e['compiler'], e['do_while'], e['draft']))
    (OUT / 'REPORT.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('%d drafts listed; wrote build/stale_parks/REPORT.md' % len(report))


if __name__ == '__main__':
    main()
