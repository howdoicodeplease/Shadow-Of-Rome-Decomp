"""Register-allocation shuffler: find register-only near misses and search them.

Most parked near misses build the right instructions at the right size and
differ only in which registers they use. Those are decided by the order and
lifetime of locals, not by the expressions: declaration order, block scoping,
extra or merged temporaries, locals versus re-reading a member, one variable
per DWARF local. This tool

  1. builds every unregistered draft (`build/*/*/build.py`) and the ledger
     near misses, and classifies the diff: `regs` when every differing word
     differs only in register fields (same opcode, same immediate), `mixed`
     otherwise;
  2. runs shuffle.py on the `regs` ones with the regalloc rewrite set:
     decl_move, decl_sink, split_init, temp, temp_expr, temp_inline,
     reread, cse_local, split_var, scope, stmt_move, commute.

    python -B tools/regalloc.py scan                 # -> build/regalloc/scan.md
    python -B tools/regalloc.py run DIR --minutes 8  # one draft, regalloc rewrites
    python -B tools/regalloc.py batch --max-words 40 --minutes 4 [--mixed]

Equivalent by hand: `shuffle.py run DIR --preset regalloc`.
Results land in build/shuffle/<addr>/ like any shuffle run (best.cpp, best.diff).
"""

from __future__ import annotations

import argparse
import json
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
OUT = BUILD / 'regalloc'
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
import shuffle  # noqa: E402
import helper_scan  # noqa: E402



def register_only(expected, actual):
    """True when the two words differ only in register fields."""
    if expected >> 26 != actual >> 26:
        return False
    op = expected >> 26
    diff = expected ^ actual
    if op in (0x00, 0x1c):          # SPECIAL / MMI: rs rt rd may differ; sa, funct same
        return diff & ~0x03fff800 == 0
    if op == 0x11:                  # COP1: ft fs fd may differ; fmt, funct same
        return diff & ~0x001fffc0 == 0
    if op in (0x02, 0x03):          # j / jal
        return False
    return diff & ~0x03ff0000 == 0  # I-type: rs rt may differ, immediate same


def classify(result):
    if result.get('error'):
        return 'error'
    if result['diff'] == 0:
        return 'exact'
    if result['candidate_size'] != result['expected_size']:
        return 'size'
    if all(register_only(row['expected'], row['actual']) for row in result['mismatches']):
        return 'regs'
    return 'mixed'


def scan(args):
    drafts = helper_scan.draft_dirs()
    rows = []
    for value, path in sorted(drafts.items()):
        try:
            source, config, address = shuffle.load_build_py(path)
            target = shuffle.Target(source, config, address)
        except BaseException:  # noqa: BLE001
            continue
        work = OUT / 'work' / ('%x' % value)
        result = wb.build_score(target.source, target.function, target.config, work=work)
        kind = classify(result)
        rows.append({'address': hex(value), 'name': target.label, 'draft': str(path.parent),
                     'kind': kind, 'diff': result.get('diff'), 'build_py': str(path)})
    rows.sort(key=lambda r: (r['kind'] != 'regs', r['diff'] if r['diff'] is not None else 1e9))
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'scan.json').write_text(json.dumps(rows, indent=1) + '\n', encoding='utf-8')
    counts = {}
    for row in rows:
        counts[row['kind']] = counts.get(row['kind'], 0) + 1
    lines = ['# register-only near misses', '', 'kinds: %s' % counts, '',
             '| address | name | kind | words | draft |', '|---|---|---|---:|---|']
    for row in rows:
        if row['kind'] in ('regs', 'mixed', 'size'):
            lines.append('| %s | %s | %s | %s | %s |' % (row['address'], row['name'][:40],
                                                       row['kind'], row['diff'], row['draft']))
    (OUT / 'scan.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('drafts: %s' % counts)
    for row in rows:
        if row['kind'] == 'regs':
            print('  %s %-40s %3s words  %s' % (row['address'], row['name'][:40], row['diff'],
                                              row['draft']))
    print('report: %s' % (OUT / 'scan.md'))
    return rows


def search_args(args):
    return argparse.Namespace(jobs=args.jobs, minutes=args.minutes, max_builds=0, seed=None,
                              neighbourhood=600, perm_limit=5040, skip=None, only=None,
                              preset='regalloc', no_inlines=False, aligned='auto')


def run_one(build_py, args):
    source, config, address = shuffle.load_build_py(build_py)
    target = shuffle.Target(source, config, address)
    return shuffle.run_target(target, search_args(args))


def cmd_run(args):
    spec = Path(args.target)
    if spec.is_dir():
        spec = spec / 'build.py'
    run_one(spec, args)


def cmd_batch(args):
    rows = scan(args)
    kinds = {'regs', 'mixed'} if args.mixed else {'regs'}
    todo = [row for row in rows if row['kind'] in kinds and row['diff'] <= args.max_words]
    print('\n%d drafts to search' % len(todo))
    summary = []
    for row in todo:
        print('\n=== %s %s (%s words, %s)' % (row['address'], row['name'], row['diff'], row['kind']))
        try:
            result = run_one(Path(row['build_py']), args)
        except BaseException as exc:  # noqa: BLE001
            result = {'address': row['address'], 'error': str(exc)[:200]}
        result['draft'] = row['draft']
        result['kind'] = row['kind']
        summary.append(result)
        (OUT / 'batch.json').write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8')
    lines = ['# regalloc batch %s' % time.strftime('%Y-%m-%d %H:%M'), '',
             '| address | name | kind | before | after | match | draft |',
             '|---|---|---|---:|---:|---|---|']
    for item in summary:
        lines.append('| %s | %s | %s | %s | %s | %s | %s |' % (
            item.get('address'), (item.get('name') or '')[:36], item.get('kind'),
            item.get('base_words'), item.get('best_words'),
            'MATCH' if item.get('matched') else '', item.get('draft')))
    (OUT / 'batch.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('\n'.join(lines))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)
    sub.add_parser('scan')
    p = sub.add_parser('run')
    p.add_argument('target')
    p.add_argument('--minutes', type=float, default=8.0)
    p.add_argument('--jobs', type=int, default=8)
    p = sub.add_parser('batch')
    p.add_argument('--max-words', type=int, default=40)
    p.add_argument('--minutes', type=float, default=4.0)
    p.add_argument('--jobs', type=int, default=8)
    p.add_argument('--mixed', action='store_true', help='also search non-register-only drafts')
    args = parser.parse_args(argv)
    {'scan': scan, 'run': cmd_run, 'batch': cmd_batch}[args.command](args)


if __name__ == '__main__':
    main()
