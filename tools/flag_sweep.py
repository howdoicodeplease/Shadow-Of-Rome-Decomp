"""Compiler and flag sweep for one draft (delay slots, scheduling, peephole).

Some drafts are right instruction for instruction except where the compiler
made a pass-level choice: delay slots left empty or filled, a different
schedule, a peephole fold. Those come from the compiler build or the flags the
retail file was compiled with, not from the source. This tool builds the
draft's own source with its own CONFIG (defsyms, gp, data pins) under

  * every distinct mwccps2.exe in build/toolchains (deduplicated by content),
  * a grid of optimisation settings: -O0..-O4, `-opt full|speed|space`,
    `-inline off|noauto`, and `-opt full` with one optimiser pass switched
    off through `-pragma "<pass> off"` (peephole, scheduling,
    opt_common_subs, opt_propagation, opt_dead_code, opt_lifetimes,
    opt_loop_invariants, opt_strength_reduction, opt_unroll_loops,
    opt_dead_assignments). 3.0b38 has no -opt keyword for scheduling or
    peephole; the pragmas work (peephole off changes Rudis_search_all_disp).
    A pragma that matches can go in the source as `#pragma <pass> off`
    before the function (and `#pragma <pass> reset` after),

and ranks the results by word diff (aligned edit when the size differs).
Every diff also counts delay-slot mismatches (`nop` in retail where the
draft has an instruction, or the reverse, right after a branch), so a
setting that fixes the slots stands out even if it breaks something else.

    python -B tools/flag_sweep.py build/group2/2042f0
    python -B tools/flag_sweep.py DIR --compilers 3.0b38 3.0b50 --jobs 8
    python -B tools/flag_sweep.py DIR --flags-only          # pinned 3.0b38, flag grid
    python -B tools/flag_sweep.py DIR --compilers-only      # default flags, every compiler

Output: build/flag_sweep/<addr>/report.md and report.json. A compiler that
fails its licence check or rejects a flag shows as an error row. If a non-
default setting matches, that is evidence about how the retail file was
built: tell the group1 session before registering with it.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
OUT = BUILD / 'flag_sweep'
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
import shuffle  # noqa: E402

DEFAULT = BUILD / 'toolchains' / '3.0b38-030307' / 'mwccps2.exe'

# (label, opt, flags replacing the draft's optimisation flags)
PRAGMAS = ['peephole', 'scheduling', 'opt_common_subs', 'opt_propagation', 'opt_dead_code',
           'opt_lifetimes', 'opt_loop_invariants', 'opt_strength_reduction',
           'opt_unroll_loops', 'opt_dead_assignments']

GRID = [
    ('O3 full', '-O3', ['-opt', 'full']),
    ('O3', '-O3', []),
    ('O2', '-O2', []),
    ('O4', '-O4', []),
    ('O1', '-O1', []),
    ('O0', '-O0', []),
    ('O3 speed', '-O3', ['-opt', 'speed']),
    ('O3 space', '-O3', ['-opt', 'space']),
    ('O4 space', '-O4', ['-opt', 'space']),
    ('O3 intrinsics', '-O3', ['-opt', 'intrinsics']),
    ('O3 full inline off', '-O3', ['-opt', 'full', '-inline', 'off']),
    ('O3 full inline noauto', '-O3', ['-opt', 'full', '-inline', 'noauto']),
] + [('O3 full, #pragma %s off' % name, '-O3', ['-opt', 'full', '-pragma', '%s off' % name])
     for name in PRAGMAS] + [
    ('O3 full, peephole+scheduling off', '-O3',
     ['-opt', 'full', '-pragma', 'peephole off', '-pragma', 'scheduling off']),
]

OPT_WORDS = {'full', 'speed', 'space', 'schedule', 'noschedule', 'peephole', 'nopeephole',
             'off', 'noauto', 'on', 'auto'}


def compilers(names=None):
    seen = {}
    for path in sorted((BUILD / 'toolchains').glob('*/mwccps2.exe')):
        digest = hashlib.sha1(path.read_bytes()).hexdigest()
        if digest in seen.values():
            continue
        if names and not any(name in path.parent.name for name in names):
            continue
        seen[path] = digest
    ordered = sorted(seen, key=lambda p: (p != DEFAULT, p.parent.name))
    return ordered


def base_flags(flags):
    """The draft's flags without its optimisation switches."""
    result = []
    skip = False
    for index, flag in enumerate(flags):
        if skip:
            skip = False
            continue
        if flag in ('-opt', '-inline') and index + 1 < len(flags) and \
                flags[index + 1].split(',')[0] in OPT_WORDS:
            skip = True
            continue
        result.append(flag)
    return result


def delay_slot_diffs(result):
    expected = result['expected']
    actual = result['actual']
    count = 0
    for offset in range(4, min(len(expected), len(actual)), 4):
        prev = int.from_bytes(expected[offset - 4:offset], 'little')
        op = prev >> 26
        is_branch = op in (1, 2, 3, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) or \
            (op == 0 and prev & 0x3f in (8, 9)) or (op == 0x11 and (prev >> 21) & 31 == 8)
        if not is_branch:
            continue
        left = int.from_bytes(expected[offset:offset + 4], 'little')
        right = int.from_bytes(actual[offset:offset + 4], 'little')
        if left != right and (left == 0 or right == 0):
            count += 1
    return count


def run(target, compiler, label, opt, flags, work):
    config = dict(target.config)
    config['compiler'] = str(compiler)
    config['opt'] = opt
    config['flags'] = base_flags(list(target.config.get('flags') or [])) + flags
    result = wb.build_score(target.source, target.function, config, work=work)
    row = {'compiler': compiler.parent.name, 'setting': label}
    if result.get('error'):
        row['error'] = result['error'].splitlines()[-1][:160] if result['error'] else 'error'
        return row
    row['diff'] = result['diff']
    row['size'] = result['candidate_size']
    row['retail_size'] = result['expected_size']
    row['slots'] = delay_slot_diffs(result)
    try:
        row['aligned'] = shuffle.aligned_score(result, target.function)
    except Exception:  # noqa: BLE001
        row['aligned'] = result['diff']
    return row


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('target', help='draft dir or build.py')
    parser.add_argument('--compilers', nargs='*', help='substrings of toolchain folder names')
    parser.add_argument('--flags-only', action='store_true')
    parser.add_argument('--compilers-only', action='store_true')
    parser.add_argument('--jobs', type=int, default=8)
    args = parser.parse_args(argv)
    spec = Path(args.target)
    if spec.is_dir():
        spec = spec / 'build.py'
    source, config, address = shuffle.load_build_py(spec)
    target = shuffle.Target(source, config, address)
    out = OUT / ('%x' % target.address)
    out.mkdir(parents=True, exist_ok=True)

    tools = [DEFAULT] if args.flags_only else compilers(args.compilers)
    grid = GRID[:1] if args.compilers_only else GRID
    jobs = [(compiler, label, opt, flags) for compiler in tools for label, opt, flags in grid]
    print('%s %s: %d compilers x %d settings = %d builds' % (
        hex(target.address), target.label, len(tools), len(grid), len(jobs)))

    import queue
    slots = queue.Queue()
    for index in range(args.jobs):
        slots.put(index)

    def task(item):
        index, (compiler, label, opt, flags) = item
        slot = slots.get()
        try:
            return run(target, compiler, label, opt, flags, out / 'work' / ('j%d' % slot))
        finally:
            slots.put(slot)

    rows = []
    with ThreadPoolExecutor(args.jobs) as pool:
        futures = []
        for index, item in enumerate(jobs):
            futures.append(pool.submit(task, (index, item)))
        for future in futures:
            rows.append(future.result())
    ok = [row for row in rows if 'diff' in row]
    bad = [row for row in rows if 'diff' not in row]
    ok.sort(key=lambda r: (r['aligned'], r['diff'], r['slots']))
    (out / 'report.json').write_text(json.dumps(rows, indent=1) + '\n', encoding='utf-8')
    base = next((r for r in ok if r['compiler'] == DEFAULT.parent.name
                 and r['setting'] == GRID[0][0]), None)
    lines = ['# flag sweep %s %s' % (hex(target.address), target.label), '',
             'Draft CONFIG (3.0b38, O3 full): %s' % (
                 'diff %d, aligned %d, delay-slot diffs %d' % (
                     base['diff'], base['aligned'], base['slots']) if base else 'did not build'),
             '', '| aligned | diff | slots | size | compiler | setting |',
             '|---:|---:|---:|---:|---|---|']
    for row in ok:
        lines.append('| %d | %d | %d | %d | %s | %s |' % (
            row['aligned'], row['diff'], row['slots'], row['size'], row['compiler'],
            row['setting']))
    if bad:
        lines += ['', '## errors', '']
        for row in bad:
            lines.append('- %s / %s: %s' % (row['compiler'], row['setting'], row['error']))
    (out / 'report.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('\n'.join(lines[2:3]))
    for row in ok[:15]:
        print('  aligned %4d diff %4d slots %3d  %-28s %s' % (
            row['aligned'], row['diff'], row['slots'], row['compiler'], row['setting']))
    print('%d builds failed (licence or flag errors); report: %s' % (len(bad), out / 'report.md'))
    exact = [row for row in ok if row['diff'] == 0]
    if exact:
        print('EXACT with: %s' % ', '.join('%s / %s' % (r['compiler'], r['setting'])
                                         for r in exact))
    return 0 if exact else 1


if __name__ == '__main__':
    raise SystemExit(main())
