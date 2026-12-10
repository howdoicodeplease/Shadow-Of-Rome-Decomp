"""One-command recovery pipeline: select -> decompile -> draft -> search -> gate.

Every stage already exists as its own tool; this orchestrator runs them in the
right order, with the right intermediate formats, so a whole size band can be
processed without hand-running six commands and copying paths between them.

Example:

    # all call-containing functions between 512 and 768 bytes, up to 40 of them
    python decomp/tools/pipeline.py --calls --min-size 513 --max-size 768 `
        --limit 40 --jobs 12 --deepen 20

    # leaf functions 260-512 bytes, reuse an existing decompile dump
    python decomp/tools/pipeline.py --no-calls --min-size 260 --max-size 512 `
        --decompile decomp/build/pipeline/dump.txt

Stages:

  1. select      classify every unverified range and apply the filters
  2. decompile   headless Ghidra BatchDecompile (writes addresses + dump)
  3. draft       call_draft.py: compile-ready TU + .defsyms per function
  4. search      match_batch.py --call-drafts, with addr-symbols pinned
  5. gate        metrics.py --verify --refresh-manifest -> compile_all.py

`--no-apply` stops after the search so the report can be reviewed.
"""

import argparse
import json
import subprocess
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

import ghidra_pipeline as g  # noqa: E402
import match_lab as lab  # noqa: E402

WORK = DECOMP / 'build' / 'pipeline'
GHIDRA = DECOMP / 'build' / 'toolchains' / 'ghidra' / 'ghidra_12.1.2_PUBLIC'
PROJECT_DIR = DECOMP / 'build' / 'ghidra-projects'
SCRIPT_DIR = DECOMP / 'build' / 'ghidra-scripts'
PROJECT = 'ShadowOfRome'
PROGRAM = 'SLES_529.50'


def run(command, **kwargs):
    print('+', ' '.join(str(part) for part in command[:6]), '...', flush=True)
    started = time.perf_counter()
    result = subprocess.run([str(part) for part in command], text=True, **kwargs)
    print(f'{Path(command[1]).name}: {time.perf_counter() - started:.2f}s', flush=True)
    if result.returncode:
        print((result.stdout or '')[-2000:])
        print((result.stderr or '')[-2000:], file=sys.stderr)
        raise SystemExit('stage failed: %s' % command[1])
    return result


def select(args):
    elf = lab.Elf(str(lab.ELF_PATH))
    reference, functions, configured = g.load_tables()
    ledger = json.loads((DECOMP / 'build' / 'retail-functions.results.json')
                        .read_text(encoding='utf-8'))
    verified = set()
    for function in ledger['functions']:
        if (function.get('retained_best') or function.get('best') or {}).get('match'):
            verified.add(int(function['id'].split(':')[0], 16))
    rows = []
    for address, entry in functions.items():
        if address in configured or address in verified:
            continue
        info = g.classify(elf, entry)
        if args.calls and 'calls' not in info['reasons']:
            continue
        if args.no_calls and 'calls' in info['reasons']:
            continue
        exclusions = ['coprocessor']
        if not args.allow_fpu:
            exclusions.append('fpu')
        if not args.allow_switch:
            exclusions.append('switch-or-tail')
        if not args.allow_tail:
            exclusions.append('tail-call')
        if any(reason in info['reasons'] for reason in exclusions):
            continue
        if args.require_fpu and 'fpu' not in info['reasons']:
            continue
        if info['size'] < args.min_size or info['size'] > args.max_size:
            continue
        if info['branches'] > args.max_branches:
            continue
        rows.append(info)
    rows.sort(key=lambda r: (r['size'], int(r['address'], 16)))
    if args.limit:
        rows = rows[:args.limit]
    return rows


def coverage_report(draft_dir, rows, args):
    """Score every draft by how much of its retail function it reproduces."""
    import concurrent.futures
    sizes = {row['address']: row['size'] for row in rows}
    work = WORK / (args.name + '-coverage')
    work.mkdir(parents=True, exist_ok=True)
    variant_sets = [
        ('base', ('addr-symbols', 'float-literals')),
        ('stack', ('addr-symbols', 'float-literals', 'stack-arrays')),
        ('long', ('addr-symbols', 'float-literals', 'long-to-int')),
        ('both', ('addr-symbols', 'float-literals', 'stack-arrays', 'long-to-int')),
    ]

    def invoke(source, stem, transforms, tag, matrix=False, toolchain=None, opt=None):
        out = work / ('%s-%s.json' % (stem, tag))
        command = [sys.executable, '-B', TOOLS / 'match_map.py',
                   '--address', stem, '--source', source, '--json-out', out,
                   '--first', '2', '--runs', '3']
        for transform in transforms:
            command += ['--transform', transform]
        if matrix:
            command.append('--matrix')
        if toolchain:
            command += ['--toolchain', toolchain, '--opt=' + opt]
        side = source.with_suffix('.defsyms')
        if side.exists():
            command += ['--defsym-file', side]
        subprocess.run([str(part) for part in command], capture_output=True, text=True)
        if not out.exists():
            return None
        record = json.loads(out.read_text(encoding='utf-8'))
        record['size'] = sizes.get(stem, record.get('size'))
        record['variant'] = tag
        try:
            out.unlink()
        except OSError:
            pass
        return record

    def measure(source):
        stem = source.stem
        sets = variant_sets if args.map_variants else variant_sets[:1]
        best = None
        toolchain = opt = None
        for tag, transforms in sets:
            record = invoke(source, stem, transforms, tag,
                            matrix=(args.map_matrix and best is None),
                            toolchain=toolchain, opt=opt)
            if record is None:
                continue
            if best is None:
                toolchain, opt = record.get('toolchain'), record.get('opt')
                best = record
            elif record['percent'] > best['percent']:
                best = record
        return best

    records = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for record in pool.map(measure, sorted(draft_dir.glob('0x*.cpp'))):
            if record:
                records.append(record)
    records.sort(key=lambda item: (-item['percent'], item['address']))
    print('coverage (%d drafts):' % len(records))
    for record in records[:args.map_limit]:
        print('  %s %5d %6.2f%%  %-28s %s' % (
            record['address'], record['size'], record['percent'],
            record['name'][:28], record.get('variant', '')))
    output = WORK / (args.name + '-coverage.json')
    output.write_text(json.dumps(records, indent=1) + '\n', encoding='utf-8')
    print('wrote', output)
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--calls', action='store_true',
                        help='only functions that contain a call')
    parser.add_argument('--no-calls', action='store_true',
                        help='only functions without a call')
    parser.add_argument('--min-size', type=int, default=0)
    parser.add_argument('--max-size', type=int, default=4096)
    parser.add_argument('--max-branches', type=int, default=10 ** 6,
                        help='only functions with at most this many branches')
    parser.add_argument('--allow-fpu', action='store_true')
    parser.add_argument('--require-fpu', action='store_true',
                        help='only functions that contain FPU instructions')
    parser.add_argument('--allow-switch', action='store_true')
    parser.add_argument('--allow-tail', action='store_true')
    parser.add_argument('--limit', type=int, default=0)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--max-subset', type=int, default=1)
    parser.add_argument('--deepen', type=int, default=20)
    parser.add_argument('--decompile', type=Path,
                        help='reuse an existing BatchDecompile dump')
    parser.add_argument('--no-apply', action='store_true')
    parser.add_argument('--skip-gate', action='store_true')
    parser.add_argument('--map-only', action='store_true',
                        help='skip the search; report per-function coverage instead')
    parser.add_argument('--draft-only', action='store_true',
                        help='stop after drafting (for beam_synth --sweep)')
    parser.add_argument('--map-limit', type=int, default=20,
                        help='how many coverage rows to print in --map-only mode')
    parser.add_argument('--map-matrix', action='store_true',
                        help='try the whole toolchain/flag matrix per draft')
    parser.add_argument('--map-variants', action='store_true',
                        help='try several transform sets per draft and keep the best')
    parser.add_argument('--name', default='run')
    args = parser.parse_args(argv)

    if args.calls and args.no_calls:
        parser.error('--calls and --no-calls are mutually exclusive')
    WORK.mkdir(parents=True, exist_ok=True)
    rows = select(args)
    print('selected:', len(rows), 'functions',
          sum(row['size'] for row in rows), 'bytes', flush=True)
    if not rows:
        return 0
    stem = args.name
    address_file = WORK / (stem + '-addresses.txt')
    dump_file = WORK / (stem + '-dump.txt')
    draft_dir = WORK / (stem + '-drafts')
    address_file.write_text('\n'.join(row['address'] for row in rows) + '\n',
                            encoding='ascii')

    if args.decompile:
        dump_file = args.decompile
    else:
        run([GHIDRA / 'support' / 'analyzeHeadless.bat', PROJECT_DIR, PROJECT,
             '-process', PROGRAM, '-noanalysis', '-scriptPath', SCRIPT_DIR,
             '-postScript', 'BatchDecompile.java', address_file, dump_file],
            capture_output=True)

    run([sys.executable, '-B', TOOLS / 'call_draft.py',
         '--decompiled', dump_file, '--out', draft_dir])

    if args.draft_only:
        print('drafts:', draft_dir)
        return 0

    if args.map_only:
        return coverage_report(draft_dir, rows, args)

    report = WORK / (stem + '-report.json')
    command = [sys.executable, '-B', TOOLS / 'match_batch.py',
               '--call-drafts', draft_dir,
               '--with-transform', 'addr-symbols',
               '--with-transform', 'float-literals',
               '--max-subset', str(args.max_subset),
               '--deepen', str(args.deepen),
               '--jobs', str(args.jobs),
               '--report', report]
    if not args.no_apply:
        command.append('--apply')
    run(command, capture_output=True)
    if report.exists():
        rows = json.loads(report.read_text(encoding='utf-8'))
        matches = [row for row in rows if row.get('ok')]
        print('search: %d candidates, %d exact' % (len(rows), len(matches)))
        for row in matches[:10]:
            print('  %s %4d %-9s %-3s %s' % (row['address'], row['size'],
                                             row['toolchain'], row['opt'],
                                             row['name'][:40]))
        if rows and not matches:
            best = rows[0]
            print('  closest: %s diff %d (%s)' % (best['address'], best['diff'],
                                                  best['label']))
    sys.stdout.flush()

    if not args.skip_gate and not args.no_apply:
        stages = [
            ('metrics', [sys.executable, '-B', TOOLS / 'metrics.py',
                         lab.ELF_PATH, '--verify', '--refresh-manifest', g.MANIFEST,
                         '--attempts', '3', '--seconds', '2400', '--jobs', str(args.jobs),
                         '--output', DECOMP / 'build' / 'retail-metrics.json']),
            ('compile_all', [sys.executable, '-B', TOOLS / 'compile_all.py',
                             '--jobs', str(args.jobs)]),
        ]
        for name, command in stages:
            started = time.perf_counter()
            result = subprocess.run([str(part) for part in command],
                                    capture_output=True, text=True)
            elapsed = time.perf_counter() - started
            if result.returncode:
                print(f'gate: {name} failed after {elapsed:.2f}s (exit {result.returncode})')
                if name == 'metrics':
                    try:
                        verification = json.loads(result.stdout)['verification']
                    except (ValueError, KeyError):
                        verification = {}
                    for manifest, outcome in verification.items():
                        if outcome['status'] != 'verified':
                            print(f"{Path(manifest).name}: {outcome.get('error', outcome['status'])}")
                print((result.stdout or '')[-1200:])
                print((result.stderr or '')[-800:])
                return 1
            print(f'gate: {name} ok ({elapsed:.2f}s)')
        print('gate: clean')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
