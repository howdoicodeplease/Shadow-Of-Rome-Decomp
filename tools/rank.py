"""Next-target ranker: every unmatched function's closest draft, with semdiff hints.

Drafts are spread over build/ (group ledgers, families ports, autodraft,
siblings, scaffold, big10, ...).  This finds every draft build.py, takes the
best known diff per unmatched function, and ranks what is cheapest to finish.

  python -B tools/rank.py scan [--refresh]     index drafts (build/rank/drafts.json)
  python -B tools/rank.py measure [--limit N] [--unknown]
                                               build drafts with no fresh score, closest
                                               known first (one build at a time)
  python -B tools/rank.py hints [--top N]      semdiff the top N (cached per draft)
  python -B tools/rank.py report [--top N]     write build/rank/RANK.md

Known scores come from result.json/report.json next to a draft, families
port.json, autodraft state.json, the group near-miss ledgers and earlier
measure/hints runs (build/rank/scores.json, keyed by path and mtime).
Functions already registered, queued in build/inline_miner/READY.md or listed
in build/families/claimed.txt are marked, and registered/queued ones dropped.

Hint labels (from semdiff notes):
  regs     same calls/fields/compares/frame: shuffle --preset regalloc, decl order
  frame    stack frame or saved-register count differs
  calls    missing/extra calls or call args differ: read retail calls
  cases    compare constants differ
  fields   struct offsets differ (layout)
  data     globals/floats/immediates differ
"""
import argparse
import json
import os
import re
import sys
import time
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(DECOMP / 'tools'))
import workbench as wb  # noqa: E402

BUILD = DECOMP / 'build'
OUT = BUILD / 'rank'
SKIP_DIRS = {'toolchains', '__pycache__', 'build', 'work', 'asm-cache', 'asm-pilot', 'asm-preview',
             'asm-track', 'rank', 'shared_types'}
RESOLVE = re.compile(r"wb\.resolve\(\s*['\"](0x[0-9a-fA-F]+)['\"]")
LEDGER = re.compile(r'^\s*(?:0x)?([0-9a-fA-F]{5,8})\s+(\S+)\s+.*?(\d+)\s+(?:aligned\s+)?words?\b.*?Source\s+(build[/\\]\S+)', re.I)


def load(name, default):
    path = OUT / name
    if path.exists():
        try:
            return json.loads(path.read_text(encoding='utf-8'))
        except ValueError:
            pass
    return default


def save(name, data):
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / name).write_text(json.dumps(data, indent=1), encoding='utf-8')


def scan(refresh=False):
    drafts = load('drafts.json', None)
    if drafts is not None and not refresh:
        return drafts
    drafts = []
    for root, dirs, files in os.walk(BUILD):
        rel = Path(root).relative_to(BUILD)
        dirs[:] = [d for d in dirs if d not in SKIP_DIRS and len(rel.parts) < 4]
        if 'build.py' not in files:
            continue
        path = Path(root) / 'build.py'
        try:
            text = path.read_text(encoding='utf-8', errors='replace')
        except OSError:
            continue
        match = RESOLVE.search(text)
        if not match:
            continue
        drafts.append({'path': str(path.relative_to(DECOMP)), 'address': match.group(1).lower(),
                       'area': rel.parts[0] if rel.parts else '', 'mtime': int(path.stat().st_mtime)})
    save('drafts.json', drafts)
    print('%d drafts indexed' % len(drafts))
    return drafts


def known_scores(drafts):
    """path -> (diff, source) from files written by other tools."""
    known = {}
    for item in drafts:
        directory = DECOMP / Path(item['path']).parent
        for name, keys in (('result.json', ('diff',)), ('report.json', ('after', 'diff'))):
            p = directory / name
            if p.exists():
                try:
                    data = json.loads(p.read_text(encoding='utf-8'))
                except (ValueError, OSError):
                    continue
                for key in keys:
                    if isinstance(data, dict) and isinstance(data.get(key), int) and not data.get('error'):
                        known[item['path']] = (data[key], name)
                        break
    port = BUILD / 'families' / 'port.json'
    if port.exists():
        for row in json.loads(port.read_text(encoding='utf-8')):
            if isinstance(row.get('diff'), int) and row['diff'] < 10 ** 9 and row.get('dir'):
                rel = str((Path(row['dir']) / 'build.py').resolve().relative_to(DECOMP))
                known.setdefault(rel, (row['diff'], 'port.json'))
    state = BUILD / 'autodraft' / 'state.json'
    if state.exists():
        for row in json.loads(state.read_text(encoding='utf-8')).get('functions', {}).values():
            diff = row.get('polished', row.get('diff'))
            if isinstance(diff, int) and row.get('dir'):
                known.setdefault(str(Path(row['dir']) / 'build.py'), (diff, 'autodraft'))
    for rel, row in load('scores.json', {}).items():
        item = next((d for d in drafts if d['path'] == rel), None)
        if item and row.get('mtime') == item['mtime'] and row.get('diff') is not None:
            known[rel] = (row['diff'], 'measured')
    return known


def ledger_rows():
    rows = {}
    for ledger in list(BUILD.glob('group*/near*miss*.txt')) + [BUILD / 'families' / 'near_miss.txt']:
        if not ledger.exists():
            continue
        for line in ledger.read_text(encoding='utf-8', errors='replace').splitlines():
            if 'MATCHED' in line:
                continue
            match = LEDGER.match(line)
            if match:
                address = '0x%x' % int(match.group(1), 16)
                words = int(match.group(3))
                source = match.group(4).rstrip('.,;)')
                build_py = (DECOMP / source).parent / 'build.py'
                if build_py.exists():
                    source = str(build_py.relative_to(DECOMP))
                if address not in rows or words < rows[address]['words']:
                    rows[address] = {'words': words, 'ledger': str(ledger.relative_to(DECOMP)),
                                     'source': source}
    return rows


def status():
    manifest = {('0x%x' % a) for a in wb.manifest_by_address()}
    ready = BUILD / 'inline_miner' / 'READY.md'
    queued = set()
    if ready.exists():
        queued = {('0x%x' % int(a, 16)) for a in
                  re.findall(r'^## (0x[0-9a-fA-F]+)', ready.read_text(encoding='utf-8'), re.M)}
    claimed_path = BUILD / 'families' / 'claimed.txt'
    claimed = set()
    if claimed_path.exists():
        claimed = {('0x%x' % int(a, 16)) for a in
                   re.findall(r'0x[0-9a-fA-F]+', claimed_path.read_text(encoding='utf-8'))}
    return manifest, queued, claimed


def table(drafts=None):
    drafts = drafts or scan()
    known = known_scores(drafts)
    manifest, queued, claimed = status()
    inventory = wb.inventory_index()
    rows = {}
    for item in drafts:
        address = item['address']
        if address in manifest or address in queued:
            continue
        info = inventory.get(int(address, 16)) or {}
        row = rows.setdefault(address, {
            'address': address, 'name': (info.get('names') or ['?'])[0],
            'size': int(info.get('size') or 0), 'drafts': [], 'claimed': address in claimed})
        score = known.get(item['path'])
        row['drafts'].append({'path': item['path'], 'area': item['area'], 'mtime': item['mtime'],
                              'diff': score[0] if score else None,
                              'from': score[1] if score else None})
    for address, led in ledger_rows().items():
        if address in manifest or address in queued or address not in rows:
            continue
        rows[address]['ledger'] = led
    for row in rows.values():
        scored = [d for d in row['drafts'] if d['diff'] is not None]
        best = min(scored, key=lambda d: (d['diff'], -d['mtime'])) if scored else None
        if row.get('ledger') and (best is None or row['ledger']['words'] < best['diff']):
            row['best'] = {'diff': row['ledger']['words'], 'path': row['ledger']['source'],
                           'from': row['ledger']['ledger']}
        else:
            row['best'] = best
    return rows


def rank_key(row):
    best = row.get('best')
    diff = best['diff'] if best else 10 ** 6
    # fewer words first; for equal words the bigger function is worth more
    return (row['claimed'], diff, -row['size'])


def measure(limit, unknown=False):
    drafts = scan()
    known = known_scores(drafts)
    scores = load('scores.json', {})
    rows = table(drafts)
    todo = []
    for row in rows.values():
        if row['claimed']:
            continue
        for d in row['drafts']:
            if d['path'] in known and known[d['path']][1] == 'measured':
                continue
            prior = known.get(d['path'], (None,))[0]
            if unknown and prior is not None:
                continue
            todo.append(((prior if prior is not None else 500), -row['size'], d['path']))
    todo.sort()
    import shuffle
    done = 0
    for prior, _, rel in todo[:limit]:
        path = DECOMP / rel
        try:
            source, config, address = shuffle.load_build_py(path)
            target = shuffle.Target(source, config, address)
            result = wb.build_score(target.source, target.function, target.config,
                                    work=OUT / 'work')
            diff = None if result.get('error') else result['diff']
        except Exception as exc:  # noqa: BLE001
            diff, result = None, {'error': str(exc)}
        scores[rel] = {'mtime': int(path.stat().st_mtime), 'diff': diff,
                       'error': (result.get('error') or '')[:120] or None,
                       'size_ok': None if diff is None else result['candidate_size'] == result['expected_size']}
        done += 1
        print('%4d %-60s %s -> %s' % (done, rel[:60], prior if prior != 500 else '?', diff), flush=True)
        if done % 10 == 0:
            save('scores.json', scores)
    save('scores.json', scores)


def classify(notes, hints):
    kinds = {kind for kind, _ in notes}
    labels = []
    if any('register-only' in h or 'regalloc' in h for h in hints):
        labels.append('regs')
    for kind, label in (('frame', 'frame'), ('calls', 'calls'), ('args', 'calls'), ('cases', 'cases'),
                        ('fields', 'fields'), ('globals', 'data'), ('floats', 'data'), ('consts', 'data')):
        if kind in kinds and label not in labels:
            labels.append(label)
    return labels or ['regs']


def hints(top):
    import semdiff
    cache = load('hints.json', {})
    rows = sorted(table().values(), key=rank_key)
    count = 0
    for row in rows:
        if count >= top:
            break
        best = row.get('best')
        if not best or row['claimed'] or not best['path'].endswith('build.py'):
            continue
        rel = best['path']
        path = DECOMP / rel
        if not path.exists():
            continue
        count += 1
        mtime = int(path.stat().st_mtime)
        if cache.get(rel, {}).get('mtime') == mtime:
            continue
        try:
            _, _, result, retail, draft = semdiff.run(str(path), quiet=True)
        except Exception as exc:  # noqa: BLE001
            cache[rel] = {'mtime': mtime, 'error': str(exc)[:160]}
            continue
        if retail is None:
            cache[rel] = {'mtime': mtime, 'error': (result.get('error') or '')[:160]}
        elif result['diff'] == 0:
            cache[rel] = {'mtime': mtime, 'diff': 0, 'labels': ['EXACT'], 'notes': [], 'hints': []}
        else:
            notes = semdiff.compare(retail, draft)
            lint = semdiff.lint(retail, draft, result)
            cache[rel] = {'mtime': mtime, 'diff': result['diff'],
                          'size': [result['candidate_size'], result['expected_size']],
                          'labels': classify(notes, lint),
                          'notes': ['%s %s' % n for n in notes][:6], 'hints': lint[:4]}
        print('%s %-28s %s -> %s %s' % (row['address'], row['name'][:28], best['diff'],
                                        cache[rel].get('diff'), ','.join(cache[rel].get('labels', []))),
              flush=True)
        save('hints.json', cache)
    save('hints.json', cache)


def report(top):
    rows = sorted(table().values(), key=rank_key)
    cache = load('hints.json', {})
    total = len(rows)
    lines = ['# Next targets (tools/rank.py, %s)' % time.strftime('%Y-%m-%d %H:%M'), '',
             '%d unmatched functions with drafts. Words = best known diff of any draft; '
             'claimed ones are listed last.' % total, '',
             '| # | address | name | bytes | words | label | draft | note |',
             '|---:|---|---|---:|---:|---|---|---|']
    for i, row in enumerate(rows[:top], 1):
        best = row.get('best') or {}
        hint = cache.get(best.get('path', ''), {})
        words = hint.get('diff', best.get('diff'))
        note = (hint.get('hints') or hint.get('notes') or [''])[0]
        if hint.get('error'):
            note = 'build fail: ' + hint['error'][:60]
        lines.append('| %d | %s | %s | %d | %s | %s | %s | %s |' % (
            i, row['address'], row['name'][:30], row['size'], words if words is not None else '?',
            ','.join(hint.get('labels', [])) + (' claimed' if row['claimed'] else ''),
            best.get('path', '-'), note.replace('|', '/')[:110]))
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'RANK.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    save('rank.json', rows)
    print('wrote build/rank/RANK.md (%d rows of %d)' % (min(top, total), total))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('scan')
    s.add_argument('--refresh', action='store_true')
    m = sub.add_parser('measure')
    m.add_argument('--limit', type=int, default=100)
    m.add_argument('--unknown', action='store_true', help='only drafts with no score anywhere')
    h = sub.add_parser('hints')
    h.add_argument('--top', type=int, default=60)
    r = sub.add_parser('report')
    r.add_argument('--top', type=int, default=200)
    args = parser.parse_args()
    if args.cmd == 'scan':
        scan(args.refresh)
    elif args.cmd == 'measure':
        measure(args.limit, args.unknown)
    elif args.cmd == 'hints':
        hints(args.top)
    else:
        report(args.top)


if __name__ == '__main__':
    main()
