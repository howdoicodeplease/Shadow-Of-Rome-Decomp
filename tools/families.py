"""Family finder: structural twins of unmatched functions among matched ones.

siblings.py pairs functions whose opcode sequences are close.  Families such as
the enemy damage_set / mot_set functions differ more at byte level (other
callees, constants, extra cases) but keep the same *source* shape.  This tool
compares that shape, all from retail and without compiling anything:

  lines     the retail line table (tools/skeleton.py): instructions per
            original source line, in line order; and the number of lines
  calls     the sequence of callees, with digits in their names masked
            (em02_damage_init and em31_damage_init are the same call)
  switch    jump tables and their case counts (sltiu N before jr)
  opcodes   siblings.py's opcode n-grams (a rough tie-breaker)

    python -B tools/families.py scan [--top 3] [--min-score 0.55]
        -> build/families/families.md and families.json: for every unmatched
           function, the best matched templates with a score and its parts
    python -B tools/families.py port [--limit 40] [--min-score 0.7]
        clone the best template onto each target with siblings.py (calls,
        globals, immediates mapped from the aligned code, literal fixes),
        one build at a time -> build/families/port/<addr>/ (build.py etc.)
    python -B tools/families.py show 0xADDR
        the candidates for one function

Score = 0.35 lines + 0.35 calls + 0.15 switch + 0.15 opcodes (each 0..1).
"""

from __future__ import annotations

import argparse
import difflib
import json
import re
import sys
import time
from collections import Counter
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
OUT = DECOMP / 'build' / 'families'
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

import workbench as wb  # noqa: E402
import siblings  # noqa: E402
import skeleton  # noqa: E402


def mask_name(name):
    base = (name or '').split('::')[-1].split('__')[0]
    return re.sub(r'\d+', '#', base)


def words_of(blob):
    return [int.from_bytes(blob[i:i + 4], 'little') for i in range(0, len(blob) - 3, 4)]


def features(address, size, names):
    code = words_of(wb.retail_code(address, size))
    lines = skeleton.function_lines(address, size)
    per_line = Counter(line for line in lines if line)
    order = sorted(per_line)
    profile = [min(per_line[line], 40) for line in order]
    calls = []
    for word in code:
        if word >> 26 == 0x03:
            target = (word & 0x3ffffff) << 2
            calls.append(mask_name(names.get(target, 'f_%x' % target)))
    cases = []
    for k, word in enumerate(code):
        if (word & 0xfc1fffff) == 0x00000008 and (word >> 21) & 31 != 31:
            bound = 0
            for back in range(max(0, k - 12), k):
                if code[back] >> 26 == 0x0b:          # sltiu rt, rs, N: case count
                    bound = code[back] & 0xffff
            cases.append(bound)
    return {'lines': len(order), 'profile': profile, 'calls': calls, 'cases': sorted(cases),
            'size': size}


def ratio(a, b):
    if not a and not b:
        return 1.0
    if not a or not b:
        return 0.0
    return difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()


def switch_score(a, b):
    if not a and not b:
        return 1.0
    if len(a) != len(b):
        return 0.0
    return sum(1.0 if x == y else 0.5 for x, y in zip(a, b)) / len(a)


def build_features():
    cache = OUT / 'features.json'
    if cache.exists():
        return {int(k): v for k, v in json.loads(cache.read_text(encoding='utf-8')).items()}
    names = {}
    for item in wb.inventory()['functions']:
        names[int(item['address'], 16)] = (item.get('names') or ['f'])[0]
    result = {}
    for item in wb.inventory()['functions']:
        address, size = int(item['address'], 16), int(item['size'])
        if size < 32:
            continue
        try:
            result[address] = features(address, size, names)
        except Exception:  # noqa: BLE001
            continue
        result[address]['name'] = names[address]
    OUT.mkdir(parents=True, exist_ok=True)
    cache.write_text(json.dumps({str(k): v for k, v in result.items()}), encoding='utf-8')
    return result


def cmd_scan(args):
    started = time.time()
    feats = build_features()
    index = siblings.Index(False)
    matched = set(wb.manifest_by_address())
    seeds = [a for a in feats if a in matched and a in index.seeds]
    rows = []
    for address, feat in feats.items():
        if address in matched or feat['lines'] < args.min_lines:
            continue
        grams = index.grams.get(address) or set()
        candidates = []
        for seed in seeds:
            other = feats[seed]
            if not 0.6 <= other['lines'] / feat['lines'] <= 1.67:
                continue
            if not 0.5 <= other['size'] / feat['size'] <= 2.0:
                continue
            quick = difflib.SequenceMatcher(None, feat['calls'], other['calls'])
            if feat['calls'] and other['calls'] and quick.real_quick_ratio() < 0.4:
                continue
            candidates.append(seed)
        scored = []
        for seed in candidates:
            other = feats[seed]
            calls = ratio(feat['calls'], other['calls'])
            if feat['calls'] and calls < 0.4:
                continue
            lines = ratio(feat['profile'], other['profile'])
            switch = switch_score(feat['cases'], other['cases'])
            sg = index.grams.get(seed) or set()
            union = len(grams | sg)
            ops = len(grams & sg) / union if union else 0.0
            score = 0.35 * lines + 0.35 * calls + 0.15 * switch + 0.15 * ops
            scored.append((score, seed, lines, calls, switch, ops))
        scored.sort(reverse=True)
        best = [s for s in scored[:args.top] if s[0] >= args.min_score]
        if best:
            rows.append({'address': hex(address), 'name': feat['name'], 'size': feat['size'],
                         'lines': feat['lines'],
                         'templates': [{'address': hex(s[1]), 'name': feats[s[1]]['name'],
                                        'size': feats[s[1]]['size'], 'score': round(s[0], 3),
                                        'lines': round(s[2], 2), 'calls': round(s[3], 2),
                                        'switch': round(s[4], 2), 'opcodes': round(s[5], 2)}
                                       for s in best]})
    rows.sort(key=lambda r: (-r['templates'][0]['score'], -r['size']))
    (OUT / 'families.json').write_text(json.dumps(rows, indent=1) + '\n', encoding='utf-8')
    total = sum(r['size'] for r in rows)
    md = ['# Structural families: matched templates for unmatched functions', '',
          '%d unmatched functions (%d bytes) have a template scoring >= %.2f. Score = 0.35 '
          'lines + 0.35 calls + 0.15 switch + 0.15 opcodes. Port with '
          '`python -B tools/families.py port` or `siblings.py emit TARGET --seed TEMPLATE`.' % (
              len(rows), total, args.min_score), '',
          '| target | size | template | size | score | lines | calls | switch | opcodes |',
          '|---|---|---|---|---|---|---|---|---|']
    for r in rows:
        t = r['templates'][0]
        md.append('| %s %s | %d | %s %s | %d | %.2f | %.2f | %.2f | %.2f | %.2f |' % (
            r['address'], r['name'], r['size'], t['address'], t['name'], t['size'], t['score'],
            t['lines'], t['calls'], t['switch'], t['opcodes']))
    (OUT / 'families.md').write_text('\n'.join(md) + '\n', encoding='utf-8')
    print('\n'.join(md[:2 + 3 + 25]))
    print('(%.0fs) -> %s' % (time.time() - started, OUT / 'families.md'))


def cmd_show(args):
    address = int(wb.resolve(args.address, quiet=True)['address'])
    for row in json.loads((OUT / 'families.json').read_text(encoding='utf-8')):
        if int(row['address'], 16) == address:
            print(json.dumps(row, indent=1))
            return
    print('no family for 0x%x' % address)


CLAIM_DIRS = ('group2', 'group3', 'big10', 'small', 'fable', 'near-miss-group1')


def claimed():
    """Addresses another session is working on: in a ledger or with a draft dir."""
    found = set()
    extra = OUT / 'claimed.txt'     # hand-work claims passed on by the coordinator
    if extra.exists():
        for match in re.finditer(r'^\s*0x([0-9a-fA-F]+)', extra.read_text(encoding='utf-8'), re.M):
            found.add(int(match.group(1), 16))
    for name in CLAIM_DIRS:
        folder = DECOMP / 'build' / name
        for ledger in folder.glob('near*miss*.txt'):
            for match in re.finditer(r'^\s*0x([0-9a-fA-F]{5,8})\b',
                                     ledger.read_text(encoding='utf-8', errors='replace'), re.M):
                found.add(int(match.group(1), 16))
        for sub in folder.glob('*'):
            match = re.match(r'^([0-9a-f]{6})(?![0-9a-f])', sub.name)
            if sub.is_dir() and match:
                found.add(int(match.group(1), 16))
    return found


def cmd_port(args):
    rows = json.loads((OUT / 'families.json').read_text(encoding='utf-8'))
    rows = [r for r in rows if r['templates'][0]['score'] >= args.min_score]
    previous = json.loads((OUT / 'port.json').read_text(encoding='utf-8')) \
        if (OUT / 'port.json').exists() and args.resume else []
    done = {item['target'] for item in previous}
    taken = claimed() | set(wb.manifest_by_address())
    skipped = [r['address'] for r in rows if int(r['address'], 16) in taken]
    rows = [r for r in rows if r['address'] not in done and int(r['address'], 16) not in taken]
    print('%d to port (%d already ported, %d claimed by a group or matched)' % (
        len(rows), len(done), len(skipped)), flush=True)
    if args.limit:
        rows = rows[:args.limit]
    siblings.OUT = OUT / 'port'
    index = siblings.Index(False)
    summary = previous
    for count, row in enumerate(rows, 1):
        target = int(row['address'], 16)
        seeds = [t['address'] for t in row['templates'][:2]]
        try:
            result = siblings.emit(index, target, seeds=seeds, quiet=True) or {}
        except Exception as exc:  # noqa: BLE001
            result = {'error': str(exc)[:160]}
        aligned = None
        if result.get('dir') and not result.get('error'):
            build_py = Path(result['dir']) / 'build.py'
            depth = len(Path(result['dir']).resolve().relative_to(DECOMP).parts) - 1
            build_py.write_text(build_py.read_text(encoding='utf-8').replace(
                'DECOMP = HERE.parents[2]', 'DECOMP = HERE.parents[%d]' % depth), encoding='utf-8')
            try:
                import shuffle
                source, config, addr = shuffle.load_build_py(Path(result['dir']) / 'build.py')
                tgt = shuffle.Target(source, config, addr)
                built = wb.build_score(tgt.source, tgt.function, tgt.config,
                                       work=Path(result['dir']) / 'build')
                aligned = shuffle.aligned_score(built, tgt.function)
            except Exception:  # noqa: BLE001
                pass
        item = {'target': row['address'], 'name': row['name'], 'seed': result.get('seed'),
                'diff': result.get('diff'), 'aligned': aligned, 'error': result.get('error'),
                'dir': result.get('dir')}
        summary.append(item)
        print('%3d %s %-30s seed %s -> %s words, aligned %s %s' % (
            len(summary), row['address'], row['name'][:30], item['seed'], item['diff'], aligned,
            'EXACT' if item['diff'] == 0 else (item['error'] or '')[:60]), flush=True)
        (OUT / 'port.json').write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8')
    good = [s for s in summary if s.get('diff') is not None and not s.get('error')]
    print('%d ported, %d exact, %d within 20 aligned words' % (
        len(good), sum(s['diff'] == 0 for s in good),
        sum(1 for s in good if s['aligned'] is not None and s['aligned'] <= 20)))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)
    p = sub.add_parser('scan')
    p.add_argument('--top', type=int, default=3)
    p.add_argument('--min-score', type=float, default=0.55)
    p.add_argument('--min-lines', type=int, default=4)
    p = sub.add_parser('port')
    p.add_argument('--limit', type=int, default=40)
    p.add_argument('--min-score', type=float, default=0.7)
    p.add_argument('--resume', action='store_true', help='keep port.json, skip ported targets')
    p = sub.add_parser('show')
    p.add_argument('address')
    args = parser.parse_args(argv)
    {'scan': cmd_scan, 'port': cmd_port, 'show': cmd_show}[args.command](args)


if __name__ == '__main__':
    main()
