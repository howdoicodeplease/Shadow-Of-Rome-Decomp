"""Two-pass probe: how many long-lived integer values is a draft missing?

Fable's model of MWCC's allocator (build/fable/PATTERNS.md, "Why saved
registers flip in big functions: the two-pass rule"): parameters and locals
that still overlap many unfinished values at the start of the second
colouring walk are skipped, which rotates the saved registers between the
parameters and the long-lived locals.  Adding N dummy int locals that live
long but not across a call reproduces retail's order for exactly one N: the
number of long-lived integer values retail has and the draft does not
(move_type1f: three, later supplied by an inline with a by-value argument).

For N = 0..--max this inserts `_zK = (int)<first parameter> + K;` at the start
of the longest call-free stretch of the body and `if (_zK == 0x7ff0000K)
DUMMY_SINK = _zK;` at its end, compiles with -g and counts how many of the
retail DWARF parameters/locals land in their retail register
(tools/dwarfregs.py).  The code no longer matches with dummies in it; only
the register agreement matters.

  python -B tools/twopass.py run <build.py|dir> [--max 6]
  python -B tools/twopass.py batch [--max-words 60] [--max 6]
        register-only rows (semdiff label `regs`) of build/rank -> build/twopass/REPORT.md
"""
import argparse
import json
import re
import sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(DECOMP / 'tools'))
import dwarfregs  # noqa: E402
import shuffle  # noqa: E402
import workbench as wb  # noqa: E402

OUT = DECOMP / 'build' / 'twopass'
SINK = 'DUMMY_SINK'


def stretch(region):
    """(first stmt line, last stmt line) of the longest call-free run of body lines."""
    best, current = None, []
    for line in region.lines:
        if shuffle.CALL_RE.search(line.masked) or line.kind == 'label':
            current = []
            continue
        current.append(line)
        stmts = [item for item in current if item.kind == 'stmt']
        if len(stmts) >= 2 and (best is None or len(current) > best[0]):
            best = (len(current), stmts[0], stmts[-1])
    return (best[1], best[2]) if best else None


def probe_text(text, base, param, count, mode='top'):
    """mode 'top': defs at the first statement, uses at the last statement of
    the body (Fable's move_type1f probe: long-lived, across calls);
    mode 'stretch': defs and uses around the longest call-free run."""
    if count == 0:
        return text
    region = shuffle.regions(text, base, include_inlines=False)[0]
    stmts = [line for line in region.lines if line.kind in ('stmt', 'control')]
    plain = [line for line in region.lines if line.kind == 'stmt']
    if mode == 'stretch':
        span = stretch(region)
    else:
        span = (stmts[0], plain[-1]) if stmts and plain else None
    if span is None:
        return None
    first, last = span
    decl_at = text.index('\n', region.body_start) + 1
    indent = re.match(r'\s*', first.text).group(0)
    names = ['_z%d' % k for k in range(count)]
    parts = [(decl_at, decl_at, ''.join('    int %s;\n' % n for n in names))]
    parts.append((first.start, first.start, ''.join(
        '%s%s = (int)%s + %d;\n' % (indent, n, param, k + 1) for k, n in enumerate(names))))
    use_at = last.start if last.masked.strip().startswith('return') else last.end
    indent_last = re.match(r'\s*', last.text).group(0)
    parts.append((use_at, use_at, ''.join(
        '%sif (%s == %d) %s = %s;\n' % (indent_last, n, 0x7ff00000 + k, SINK, n)
        for k, n in enumerate(names))))
    body = shuffle.apply_edit(text, parts)
    return 'extern int %s;\n' % SINK + body


def first_param(address):
    sp = wb.signature(address) or {}
    for item in sp.get('formal_parameters') or []:
        if item.get('name'):
            return item['name']
    return None


def sreg(where):
    return int(where[1:]) if where and re.match(r's[0-7]$', where) else None


def score(retail, draft):
    """(pairs in retail order, pairs) over retail variables kept in s-registers:
    the probe moves every s-register, so only the relative order counts."""
    keys = [k for k in retail if sreg(retail[k]['where']) is not None]
    pairs = same = 0
    for i, a in enumerate(keys):
        for b in keys[i + 1:]:
            ra, rb = sreg(retail[a]['where']), sreg(retail[b]['where'])
            da = sreg((draft.get(a) or {}).get('where'))
            db = sreg((draft.get(b) or {}).get('where'))
            pairs += 1
            if da is not None and db is not None and (ra < rb) == (da < db):
                same += 1
    return same, pairs


def run(spec, maximum=6, quiet=False, mode='top'):
    path = Path(spec)
    if path.is_dir():
        path = path / 'build.py'
    source, config, address = shuffle.load_build_py(path)
    target = shuffle.Target(source, config, address)
    base = target.function['name'].split('::')[-1]
    param = first_param(target.address)
    retail = dwarfregs.retail_vars(target.address)
    rows = []
    if not param:
        return {'address': hex(target.address), 'name': target.label, 'draft': str(path),
                'error': 'no named parameter to seed the dummies'}
    out = OUT / ('%x' % target.address)
    out.mkdir(parents=True, exist_ok=True)
    original = target.source
    config = dict(target.config)
    config['defsyms'] = list(config.get('defsyms') or []) + ['%s=0x4b0000' % SINK]
    for count in range(maximum + 1):
        text = probe_text(target.text, base, param, count, mode)
        if text is None:
            rows.append({'n': count, 'error': 'no call-free stretch'})
            break
        probe = out / ('n%d%s' % (count, original.suffix))
        probe.write_text(text, encoding='utf-8')
        target.source = probe
        target.config = config
        try:
            draft = dwarfregs.draft_vars(target)
            same, total = score(retail, draft)
            rows.append({'n': count, 'agree': same, 'of': total,
                         'regs': {k: draft.get(k, {}).get('where') for k in retail}})
        except Exception as exc:  # noqa: BLE001
            rows.append({'n': count, 'error': str(exc)[:160]})
    target.source = original
    good = [r for r in rows if 'agree' in r]
    best = max(good, key=lambda r: (r['agree'], -r['n'])) if good else None
    report = {'address': hex(target.address), 'name': target.label, 'draft': str(path),
              'retail': {k: v['where'] for k, v in retail.items()}, 'rows': rows,
              'best_n': best['n'] if best else None,
              'base_agree': good[0]['agree'] if good and good[0]['n'] == 0 else None,
              'best_agree': best['agree'] if best else None, 'of': best['of'] if best else None}
    (out / 'result.json').write_text(json.dumps(report, indent=1), encoding='utf-8')
    if not quiet:
        print('# %s %s (%s)' % (hex(target.address), target.label, path))
        print('  retail: ' + ', '.join('%s=%s' % (k, v['where']) for k, v in retail.items()))
        for r in rows:
            if 'error' in r:
                print('  N=%d error %s' % (r['n'], r['error']))
            else:
                print('  N=%d agree %d/%d  %s' % (r['n'], r['agree'], r['of'],
                                                  ', '.join('%s=%s' % kv for kv in r['regs'].items())))
    return report


def batch(max_words, maximum):
    rank = json.loads((DECOMP / 'build' / 'rank' / 'rank.json').read_text(encoding='utf-8'))
    hints = json.loads((DECOMP / 'build' / 'rank' / 'hints.json').read_text(encoding='utf-8'))
    manifest = wb.manifest_by_address()
    results = []
    for row in rank:
        best = row.get('best') or {}
        path = best.get('path') or ''
        if row.get('claimed') or int(row['address'], 16) in manifest:
            continue
        if best.get('diff') is None or best['diff'] > max_words or not path.endswith('build.py'):
            continue
        if 'regs' not in (hints.get(path, {}).get('labels') or []):
            continue
        try:
            report = run(DECOMP / path, maximum, quiet=True)
        except Exception as exc:  # noqa: BLE001
            report = {'address': row['address'], 'name': row['name'], 'draft': path, 'error': str(exc)[:160]}
        report['words'] = best['diff']
        results.append(report)
        print('%s %-28s %3s words  %s' % (row['address'], row['name'][:28], best['diff'],
                                         report.get('error') or 'N=0 %s/%s, best N=%s %s/%s' % (
                                             report.get('base_agree'), report.get('of'), report.get('best_n'),
                                             report.get('best_agree'), report.get('of'))), flush=True)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'batch.json').write_text(json.dumps(results, indent=1), encoding='utf-8')
    lines = ['# Two-pass probe of register-only drafts (tools/twopass.py)', '',
             'N = dummy long-lived int locals added; agree = retail DWARF variables in their retail register.',
             'A best N above 0 with full agreement means retail has N more long-lived integer values.', '',
             '| address | name | words | N=0 agree | best N | best agree |', '|---|---|---:|---:|---:|---:|']
    for r in sorted(results, key=lambda r: (r.get('best_n') in (None, 0), r.get('words', 0))):
        lines.append('| %s | %s | %s | %s | %s | %s/%s |' % (
            r['address'], r.get('name'), r.get('words'), r.get('base_agree'), r.get('best_n'),
            r.get('best_agree'), r.get('of')) if not r.get('error') else
            '| %s | %s | %s | error: %s | | |' % (r['address'], r.get('name'), r.get('words'), r['error'][:60]))
    (OUT / 'REPORT.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('wrote build/twopass/REPORT.md')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('draft')
    r.add_argument('--max', type=int, default=6)
    r.add_argument('--mode', choices=('top', 'stretch'), default='top')
    b = sub.add_parser('batch')
    b.add_argument('--max-words', type=int, default=60)
    b.add_argument('--max', type=int, default=6)
    args = parser.parse_args()
    if args.cmd == 'run':
        run(args.draft, args.max, mode=args.mode)
    else:
        batch(args.max_words, args.max)


if __name__ == '__main__':
    main()
