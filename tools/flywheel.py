#!/usr/bin/env python3
"""Match flywheel: every new match seeds the next ones, unattended.

Matches come in families, so each registered function is a seed for its
unmatched twins.  One cycle:

1. reads the manifest and finds the C matches it has not used as seeds yet
   (the first cycle uses every match);
2. scores every unmatched function against those new seeds
   (siblings.Index.pair_score: opcode shape + digit-masked name);
3. clones the best pairs (siblings.emit: alignment substitution, class
   rename, data-pin shift, literal repair, pinned-table check), keeping a
   draft only when it beats the earlier one for that target;
4. runs the shuffler on clones and drafts a few words off (aligned words when
   the size is wrong);
5. sweeps every draft in build/*/*/build.py (group drafts too) for exact,
   unregistered builds and shuffles the near ones it has not tried yet;
6. dry-runs finalize.py on every exact result and lists it in
   build/flywheel/READY.md (with --register it registers it through
   finalize.py --no-gate --no-docs, skipping functions a group edited in
   the last two hours).

With --loop it repeats every --interval minutes, so matches the groups
register feed the next cycle.

    python -B tools/flywheel.py --once                    # one cycle, report only
    python -B tools/flywheel.py --loop --interval 20      # keep going
    python -B tools/flywheel.py --once --register         # also register exact ones
    python -B tools/flywheel.py --once --min-score 0.6 --max-clones 120 --shuffle-minutes 3

State: build/flywheel/state.json (seeds used, pairs tried, drafts shuffled),
log: build/flywheel/log.txt.  Drafts land in build/siblings/<addr>/ and
build/shuffle/<addr>/.  Nothing in src/ or config/ is written without
--register.
"""

from __future__ import annotations

import argparse
import json
import subprocess
import sys
import time
from argparse import Namespace
from glob import glob
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
OUT = BUILD / 'flywheel'
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
import siblings  # noqa: E402
import shuffle  # noqa: E402

STATE = OUT / 'state.json'


def log(message):
    line = '%s %s' % (time.strftime('%H:%M:%S'), message)
    print(line, flush=True)
    OUT.mkdir(parents=True, exist_ok=True)
    with open(OUT / 'log.txt', 'a', encoding='utf-8') as handle:
        handle.write(line + '\n')


def load_state():
    if STATE.exists():
        return json.loads(STATE.read_text(encoding='utf-8'))
    return {'seeds_used': [], 'pairs': {}, 'shuffled': {}, 'ready': {}, 'registered': []}


def save_state(state):
    OUT.mkdir(parents=True, exist_ok=True)
    STATE.write_text(json.dumps(state, indent=1) + '\n', encoding='utf-8')


def reset_wb_caches():
    """The manifest changes while we run; drop workbench's cached copy."""
    for name in ('_MANIFEST', '_MANIFEST_BY_ADDRESS'):
        if hasattr(wb, name):
            setattr(wb, name, None)


def shuffle_args(minutes, jobs):
    return Namespace(jobs=jobs, minutes=minutes, max_builds=0, seed=None, neighbourhood=600,
                     perm_limit=5040, skip=None, only=None, no_inlines=False)


def dry_run(address, build_py):
    """finalize.py --dry-run with the draft's CONFIG; returns (ok, command args)."""
    source, config, _ = shuffle.load_build_py(build_py)
    symbol = (wb.signature(address) or {}).get('linkage_name') or \
        wb.resolve(hex(address), quiet=True)['symbol']
    args = ['--address', hex(address), '--source', str(source), '--symbol', symbol]
    args += ['--flag=%s' % flag for flag in config.get('flags') or []]
    args += ['--defsym=%s' % item for item in config.get('defsyms') or []]
    for key in ('gp', 'data', 'rodata', 'sdata'):
        if config.get(key):
            args += ['--%s' % key, str(config[key])]
    command = [sys.executable, '-B', str(TOOLS / 'finalize.py')] + args
    result = subprocess.run(command + ['--dry-run'], capture_output=True, text=True,
                            cwd=str(DECOMP.parent))
    ok = 'byte-identical' in (result.stdout + result.stderr)
    return ok, args, config


def data_ok(address, build_py):
    source, config, _ = shuffle.load_build_py(build_py)
    function = wb.resolve(hex(address), quiet=True)
    work = OUT / 'check' / ('%x' % address)
    result = wb.build_score(source, function, config, work=work)
    if result.get('error') or not result['ok']:
        return False
    return not siblings.data_check(work / 'candidate.elf', config)


def recently_edited_by_group(address, hours=2.0):
    cutoff = time.time() - hours * 3600
    for path in glob(str(BUILD / 'group*' / ('%x' % address) / '*')):
        try:
            if Path(path).stat().st_mtime > cutoff:
                return True
        except OSError:
            pass
    return False


def asm_in_source(build_py):
    """Inline asm outside vu0.h is refused at registration (tools/asm_check.py)."""
    try:
        import asm_check
        import shuffle
        source = shuffle.load_build_py(build_py)[0]
        return asm_check.scan_text(Path(source).read_text(encoding='utf-8', errors='replace'))[0] > 0
    except Exception:  # noqa: BLE001
        return False


def queue_exact(state, address, build_py, origin, register):
    key = hex(address)
    if key in state['ready'] or address in wb.manifest_by_address():
        return
    if asm_in_source(build_py):
        log('  %s exact but its source has inline asm outside vu0.h (refused at '
            'registration); skipped' % key)
        return
    ok, args, config = dry_run(address, build_py)
    if not ok:
        log('  %s exact in build.py but finalize --dry-run disagrees; skipped' % key)
        return
    if (config.get('data') or config.get('rodata') or config.get('sdata')) and \
            not data_ok(address, build_py):
        log('  %s code exact but a pinned table differs from retail; skipped' % key)
        return
    name = wb.resolve(key, quiet=True)['name']
    state['ready'][key] = {'name': name, 'build': str(build_py), 'origin': origin,
                           'args': args, 'time': time.strftime('%Y-%m-%d %H:%M')}
    log('  READY %s %s (%s)' % (key, name, origin))
    if register and not recently_edited_by_group(address):
        command = [sys.executable, '-B', str(TOOLS / 'finalize.py')] + args + \
            ['--no-gate', '--no-docs', '--note', 'flywheel: %s' % origin]
        result = subprocess.run(command, capture_output=True, text=True, cwd=str(DECOMP.parent))
        text = (result.stdout + result.stderr).strip().splitlines()
        log('  register %s: %s' % (key, text[-1][:160] if text else result.returncode))
        if result.returncode == 0:
            state['registered'].append(key)
            reset_wb_caches()


def write_ready(state):
    lines = ['# Flywheel: exact builds waiting to be registered', '',
             'Each one passed finalize.py --dry-run and (when it pins data) the table check.',
             'Register with the command shown (add --no-gate --no-docs outside group1).', '']
    manifest = wb.manifest_by_address()
    for key, item in sorted(state['ready'].items()):
        if wb.parse_int(key) in manifest:
            continue
        lines += ['## %s %s (%s)' % (key, item['name'], item['origin']), '', '```',
                  'python -B tools/finalize.py ' + ' '.join(
                      '"%s"' % arg if ' ' in arg else arg for arg in item['args']) +
                  ' --no-gate --no-docs', '```', '']
    (OUT / 'READY.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')


def cycle(args, state):
    reset_wb_caches()
    started = time.time()
    index = siblings.Index()
    used = set(state['seeds_used'])
    new_seeds = [seed for address, seed in index.seeds.items() if hex(address) not in used]
    log('cycle: %d C matches (%d new seeds), %d unmatched' % (
        len(index.seeds), len(new_seeds), len(index.targets)))

    # 1-2. score unmatched targets against the new seeds
    pairs = []
    if new_seeds:
        new_by_key = {}
        for seed in new_seeds:
            new_by_key.setdefault(siblings.name_key(seed['name']), []).append(seed)
        for target in index.targets.values():
            if target['size'] < args.min_size:
                continue
            if len(new_seeds) > 200:
                # first cycle: the regular top-k search over every seed
                found = [(item['score'], item['seed']) for item in index.similar(target, top=2)]
            else:
                candidates = list(new_seeds)
                found = [(index.pair_score(target, seed), seed) for seed in candidates]
            for score, seed in found:
                key = '%x<%x' % (target['address'], seed['address'])
                if score >= args.min_score and key not in state['pairs']:
                    pairs.append((score, target, seed))
        pairs.sort(key=lambda item: -item[0])
    log('  %d new (target, seed) pairs above %.2f' % (len(pairs), args.min_score))

    # 3-4. clone, then shuffle near clones
    cloned = 0
    for score, target, seed in pairs:
        if cloned >= args.max_clones or time.time() - started > args.cycle_minutes * 60:
            break
        key = '%x<%x' % (target['address'], seed['address'])
        try:
            summary = siblings.emit(index, target['address'], seeds=[hex(seed['address'])],
                                    quiet=True)
        except Exception as exc:  # noqa: BLE001
            summary = {'error': str(exc)[:200]}
        cloned += 1
        summary = summary or {'error': 'no clone'}
        state['pairs'][key] = {'score': score, 'diff': summary.get('diff'),
                               'error': (summary.get('error') or '')[:120] or None}
        log('  clone %s %s <- %s (%.2f): %s' % (
            hex(target['address']), target['name'][:30], seed['name'][:30], score,
            'error' if summary.get('error') else '%s words' % summary.get('diff')))
        build_py = siblings.OUT / ('%x' % target['address']) / 'build.py'
        if summary.get('diff') == 0 and summary.get('data_ok', True) and build_py.exists():
            queue_exact(state, target['address'], build_py, 'sibling of %s' % seed['name'],
                        args.register)
        elif summary.get('diff') and summary['diff'] <= args.shuffle_max and build_py.exists():
            shuffle_draft(state, target['address'], build_py, args, 'clone')
        if cloned % 10 == 0:
            save_state(state)
    state['seeds_used'] = sorted(used | {hex(seed['address']) for seed in new_seeds})
    save_state(state)

    # 5. sweep every draft directory
    if not args.no_sweep:
        sweep_drafts(state, args, started)
    write_ready(state)
    save_state(state)
    log('cycle done in %.0f s: %d clones, %d ready, %d registered so far' % (
        time.time() - started, cloned, len(state['ready']), len(state['registered'])))


def shuffle_draft(state, address, build_py, args, origin):
    key = hex(address)
    stamp = Path(build_py).parent.stat().st_mtime
    done = state['shuffled'].get(key)
    if done and done.get('stamp', 0) >= stamp and done.get('source') == str(build_py):
        return
    try:
        source, config, _ = shuffle.load_build_py(build_py)
        target = shuffle.Target(source, config, key)
    except Exception as exc:  # noqa: BLE001
        log('  shuffle %s: cannot load (%s)' % (key, exc))
        return
    log('  shuffle %s %s (%s)' % (key, target.label, origin))
    result = shuffle.run_target(target, shuffle_args(args.shuffle_minutes, args.jobs))
    state['shuffled'][key] = {'stamp': time.time(), 'source': str(build_py),
                              'base': result.get('base_words'), 'best': result.get('best_words')}
    if result.get('matched'):
        # the shuffled source becomes a draft of its own with the same CONFIG
        out = Path(result['best']).parent
        draft = out / 'build.py'
        text = Path(build_py).read_text(encoding='utf-8')
        text = text.replace("HERE / %r" % Path(source).name, "HERE / 'best.cpp'")
        text = text.replace('HERE.parents[2]', 'Path(%r)' % str(DECOMP))
        draft.write_text(text, encoding='utf-8')
        queue_exact(state, address, draft, 'shuffled %s' % origin, args.register)


def sweep_drafts(state, args, started):
    manifest = wb.manifest_by_address()
    best = {}
    for path in glob(str(BUILD / '*' / '*' / 'build.py')):
        if any(part in path for part in ('shuffle', 'flywheel', 'scan_drafts')):
            continue
        try:
            source, config, address = shuffle.load_build_py(path)
            value = wb.parse_int(address)
        except Exception:  # noqa: BLE001
            continue
        if value is None or value in manifest:
            continue
        best.setdefault(value, []).append(path)
    log('  sweep: %d unregistered functions with drafts' % len(best))
    rows = []
    for value, paths in best.items():
        for path in paths:
            try:
                source, config, address = shuffle.load_build_py(path)
                target = shuffle.Target(source, config, address)
                work = OUT / 'sweep' / ('%x' % value)
                result = wb.build_score(target.source, target.function, target.config, work=work)
            except Exception:  # noqa: BLE001
                continue
            if not result.get('error'):
                diff = result['diff']
                if result['candidate_size'] != result['expected_size']:
                    try:  # wrong size: count the aligned edit, not every shifted word
                        diff = shuffle.aligned_score(result, target.function)
                    except Exception:  # noqa: BLE001
                        pass
                rows.append((diff, result['candidate_size'] == result['expected_size'],
                             value, path))
    rows.sort()
    for diff, same_size, value, path in rows:
        if time.time() - started > args.cycle_minutes * 60:
            break
        if diff == 0:
            queue_exact(state, value, Path(path), 'draft %s' % Path(path).parent.relative_to(DECOMP),
                        args.register)
        elif diff <= args.shuffle_max:
            shuffle_draft(state, value, Path(path), args, 'draft')


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--once', action='store_true')
    parser.add_argument('--loop', action='store_true')
    parser.add_argument('--interval', type=float, default=20.0, help='minutes between cycles')
    parser.add_argument('--min-score', type=float, default=0.7)
    parser.add_argument('--min-size', type=int, default=24)
    parser.add_argument('--max-clones', type=int, default=80, help='per cycle')
    parser.add_argument('--shuffle-max', type=int, default=30,
                        help='shuffle right-size drafts at most this many words off')
    parser.add_argument('--shuffle-minutes', type=float, default=2.0)
    parser.add_argument('--cycle-minutes', type=float, default=120.0)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--no-sweep', action='store_true')
    parser.add_argument('--register', action='store_true',
                        help='register exact, table-checked results (finalize --no-gate --no-docs)')
    args = parser.parse_args(argv)
    state = load_state()
    while True:
        if not args.loop:
            cycle(args, state)
            break
        try:   # one bad draft or locked file must not stop the loop
            cycle(args, state)
        except Exception as exc:  # noqa: BLE001
            log('cycle failed: %s: %s' % (type(exc).__name__, str(exc)[:200]))
            save_state(state)
        time.sleep(args.interval * 60)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
