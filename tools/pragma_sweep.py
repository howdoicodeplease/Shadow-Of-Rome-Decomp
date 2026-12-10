"""Per-function pragma sweep, in source, over the ranked near drafts.

tools/flag_sweep.py switches passes off for the whole file on the command
line.  Registered sources already carry per-function pragmas
(`#pragma opt_propagation off` ... `reset`, opt_strength_reduction,
opt_rebuildlogicals, opt_rebuildconditionals, inline_depth), so this wraps the
draft's target function in `#pragma <name> <value>` / `#pragma <name> reset`
and builds with the draft's own config (compiler included):

  singles  every pragma in PRAGMAS
  pairs    every pair of the singles that did not break the build (--pairs)
  depth    inline_depth(0..4) and always_inline on

Inline helpers outside the wrapped function keep the defaults, which is the
difference from the command-line flags.  One build at a time.

  python -B tools/pragma_sweep.py run <build.py|dir> [--pairs]
  python -B tools/pragma_sweep.py batch [--top 40] [--pairs] [--hidden] [--labels regs]
        rows of build/rank/rank.json; --hidden adds the undocumented pragmas (HIDDEN)
Output: build/pragma_sweep/<addr>/report.md (+ best.cpp and build.py when a
setting lowers the diff).
"""
import argparse
import itertools
import json
import re
import sys
import time
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(DECOMP / 'tools'))
import shuffle  # noqa: E402

OUT = DECOMP / 'build' / 'pragma_sweep'
PRAGMAS = ['peephole', 'scheduling', 'opt_common_subs', 'opt_propagation', 'opt_dead_code',
           'opt_lifetimes', 'opt_loop_invariants', 'opt_strength_reduction', 'opt_unroll_loops',
           'opt_dead_assignments', 'opt_rebuildlogicals', 'opt_rebuildconditionals']
EXTRA = [('inline_depth(%d)' % n, None) for n in range(5)] + [('always_inline on', 'always_inline reset')]
# Undocumented pragmas from the 3.0b50 binary's pragma table that change the
# code of at least one near draft (probe of 60 names over 15 drafts,
# 2026-12-06); the others are accepted but did nothing.  --hidden adds them.
HIDDEN = [('conditional_move', 'off'), ('global_optimizer', 'off'), ('opt_arithtransformation', 'off'),
          ('opt_addtogetherconstantpartsoftreeexpressions', 'off'), ('opt_foldconstants', 'off'),
          ('opt_generateconditionalassignments', 'on'), ('opt_pointer_analysis', 'on'),
          ('opt_prelinearize', 'off'), ('opt_returnloopdepthinstatementvalue', 'on'),
          ('opt_rotateloops', 'off'), ('opt_serializeassignments', 'on'), ('opt_treetransformation', 'off'),
          ('opt_unpromotetypes', 'on'), ('usefloatacc', 'off'), ('padloop', 'off')]


def wrap(text, base, settings):
    """Put pragma lines before the function header and resets after it."""
    region = shuffle.regions(text, base, include_inlines=False)
    if not region:
        return None
    func = [f for f in shuffle.find_functions(shuffle.mask(text)) if f['base'] == base][0]
    header = func['header']
    # step over whitespace/comments so the pragma sits right above the signature
    while header < len(text) and text[header] in ' \t\r\n':
        header += 1
    before = ''.join('#pragma %s\n' % on for on, _ in settings)
    after = ''.join('#pragma %s\n' % off for _, off in reversed(settings) if off)
    close = func['close'] + 1
    return text[:header] + before + text[header:close] + '\n' + after + text[close:]


def run(build_py, pairs=False, quiet=False, hidden=False):
    build_py = Path(build_py)
    if build_py.is_dir():
        build_py = build_py / 'build.py'
    source, config, address = shuffle.load_build_py(build_py)
    target = shuffle.Target(source, config, address)
    base = target.function['name'].split('::')[-1]
    out = OUT / ('%x' % target.address)
    out.mkdir(parents=True, exist_ok=True)
    evaluate = shuffle.Evaluator(target, out / 'work', 1)
    start = evaluate(target.text)
    rows = []
    singles = [((p + ' off', p + ' reset'),) for p in PRAGMAS] + [(item,) for item in EXTRA]
    if hidden:
        singles += [(('%s %s' % (p, v), p + ' reset'),) for p, v in HIDDEN]
    ok = []
    for settings in singles:
        text = wrap(target.text, base, settings)
        if text is None:
            break
        value = evaluate(text)
        rows.append((value, ' + '.join(s[0] for s in settings), text))
        if value[0] < shuffle.INF and settings[0][1]:
            ok.append(settings[0])
    if pairs:
        for a, b in itertools.combinations(ok, 2):
            text = wrap(target.text, base, (a, b))
            value = evaluate(text)
            rows.append((value, '%s + %s' % (a[0], b[0]), text))
    rows.sort(key=lambda r: r[0])
    lines = ['# pragma sweep %s %s' % (hex(target.address), target.label), '',
             'draft %s, start %s words' % (build_py, start[0]), '',
             '| words | fine | pragmas |', '|---:|---:|---|']
    for value, label, _ in rows:
        lines.append('| %s | %s | %s |' % ('error' if value[0] >= shuffle.INF else value[0],
                                            '' if value[0] >= shuffle.INF else value[1], label))
    (out / 'report.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    best = rows[0] if rows else None
    report = {'address': hex(target.address), 'name': target.label, 'draft': str(build_py),
              'start': start[0], 'best': best[0][0] if best else None, 'pragmas': best[1] if best else None}
    if best and best[0] < start:
        (out / target.source.name).write_text(best[2], encoding='utf-8')
        build_text = build_py.read_text(encoding='utf-8')
        build_text = re.sub(r"SOURCE\s*=\s*HERE\s*/\s*'[^']+'", 'SOURCE = HERE / %r' % target.source.name,
                            build_text)
        build_text = re.sub(r'HERE\.parents\[\d+\]', 'HERE.parents[%d]' % (
            len(out.resolve().relative_to(DECOMP).parts) - 1), build_text)
        (out / 'build.py').write_text(build_text, encoding='utf-8')
        report['out'] = str(out / 'build.py')
    (out / 'result.json').write_text(json.dumps(report, indent=1), encoding='utf-8')
    if not quiet:
        print('%s %-30s %s -> %s %s%s' % (hex(target.address), target.label[:30], start[0], report['best'],
                                          report['pragmas'] if best and best[0] < start else '',
                                          '  EXACT' if report['best'] == 0 else ''), flush=True)
    return report


def batch(top, pairs, max_words=None, fresh_hours=2.0, hidden=False, labels=None):
    rank = DECOMP / 'build' / 'rank' / 'rank.json'
    if not rank.exists():
        sys.exit('run tools/rank.py report first')
    rows = json.loads(rank.read_text(encoding='utf-8'))
    results = []
    for row in rows:
        if len(results) >= top:
            break
        best = row.get('best') or {}
        path = best.get('path') or ''
        if row.get('claimed') or not path.endswith('build.py') or not (DECOMP / path).exists():
            continue
        if max_words is not None and (best.get('diff') is None or best['diff'] > max_words):
            continue
        folder = (DECOMP / path).parent
        newest = max((f.stat().st_mtime for f in folder.iterdir()
                      if f.is_file() and f.suffix in ('.cpp', '.c', '.h', '.log')), default=0)
        if time.time() - newest < fresh_hours * 3600:
            print('  skip %s (edited in the last %.0f h)' % (path, fresh_hours), flush=True)
            continue
        done = OUT / row['address'][2:] / 'result.json'
        if labels:
            hints = _hints()
            if not set(labels) & set(hints.get(path, {}).get('labels') or []):
                continue
        if done.exists() and not pairs and not hidden:
            try:
                if Path(json.loads(done.read_text(encoding='utf-8'))['draft']) == DECOMP / path:
                    continue
            except (ValueError, KeyError):
                pass
        try:
            results.append(run(DECOMP / path, pairs, hidden=hidden))
        except Exception as exc:  # noqa: BLE001
            print('  %s: error %s' % (path, str(exc)[:120]), flush=True)
    (OUT / 'batch.json').write_text(json.dumps(results, indent=1), encoding='utf-8')
    better = [r for r in results if r['best'] is not None and r['best'] < r['start']]
    print('%d drafts, %d closer, %d exact' % (len(results), len(better),
                                             sum(1 for r in better if r['best'] == 0)))


_HINTS = None


def _hints():
    global _HINTS
    if _HINTS is None:
        f = DECOMP / 'build' / 'rank' / 'hints.json'
        _HINTS = json.loads(f.read_text(encoding='utf-8')) if f.exists() else {}
    return _HINTS


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('draft')
    r.add_argument('--pairs', action='store_true')
    r.add_argument('--hidden', action='store_true', help='also the undocumented pragmas in HIDDEN')
    b = sub.add_parser('batch')
    b.add_argument('--top', type=int, default=40)
    b.add_argument('--pairs', action='store_true')
    b.add_argument('--hidden', action='store_true', help='also the undocumented pragmas in HIDDEN')
    b.add_argument('--labels', nargs='*', help='only rows with these semdiff labels (e.g. regs)')
    b.add_argument('--max-words', type=int, help='only drafts at or under this many words')
    b.add_argument('--fresh-hours', type=float, default=2.0,
                   help='skip drafts whose folder changed this recently (someone is on it)')
    args = parser.parse_args()
    if args.cmd == 'run':
        run(args.draft, args.pairs, hidden=args.hidden)
    else:
        OUT.mkdir(parents=True, exist_ok=True)
        batch(args.top, args.pairs, args.max_words, args.fresh_hours, args.hidden, args.labels)


if __name__ == '__main__':
    main()
