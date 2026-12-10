"""Grunt-work pipeline: get a compiling C build for every non-verified function.

    python -B decomp/tools/build_all.py coverage
    python -B decomp/tools/build_all.py run --hours 6 --batch 6 --min-size 40 --max-size 300

`coverage` classifies every retail function as verified C, triage draft, model
build, or missing, and writes decomp/build/build-coverage.json.

`run` repeatedly drafts a batch of missing functions with the local Ghidra
project, queues them (with DWARF parameter/local types), and runs the local
model worker until each batch has a compiling build or the time budget ends.
The model only has to make the draft compile; byte similarity is recorded but
not required.
"""

import argparse
import json
import subprocess
import sys
from pathlib import Path
from time import monotonic

sys.path.insert(0, str(Path(__file__).resolve().parent))

import local_decomp as worker
import match_lab as lab
from match_triage import add_debug
from source_sweep import generate_drafts, inventory


DECOMP = Path(__file__).resolve().parents[1]
BUILD = DECOMP / 'build'
COVERAGE = BUILD / 'build-coverage.json'
RUNS = ('local-decomp-14b', 'local-decomp-sweep', 'new-draft-run',
        'new-draft-run2', 'new-draft-run3', 'new-draft-run3b', 'new-draft-run4',
        'new-draft-run4b', 'new-draft-run5', 'new-draft-run6', 'new-draft-run7',
        'new-draft-run8', 'new-draft-run-debug', 'bench-devstral')


def load_manifests():
    c = {f['address'].lower(): f for f in
         json.loads((DECOMP / 'config' / 'retail-functions.json').read_text(encoding='utf-8'))['functions']}
    a = {f['address'].lower(): f for f in
         json.loads((DECOMP / 'config' / 'asm-functions.json').read_text(encoding='utf-8'))['functions']}
    return c, a


def model_builds(runs):
    """address -> best compiling trial from any run directory."""
    best = {}
    for run in runs:
        folder = BUILD / run
        if not folder.is_dir():
            continue
        for path in folder.glob('0x*/trial-*.json'):
            try:
                trial = json.loads(path.read_text(encoding='utf-8'))
            except (OSError, ValueError):
                continue
            build = trial.get('best')
            if not build or not Path(build.get('elf', '')).is_file():
                continue
            address = trial.get('address', '').lower()
            prior = best.get(address)
            if prior is None or build['words'] < prior['words']:
                best[address] = dict(build, model=trial.get('model'), run=run,
                                     status=trial.get('status'))
    return best


def classify():
    retail = lab.Elf(lab.ELF_PATH)
    rows = inventory(retail, [])
    c, a = load_manifests()
    triage = {r['address'].lower(): r for r in
              json.loads((BUILD / 'match-triage.json').read_text(encoding='utf-8'))['candidates']}
    models = model_builds(RUNS)
    try:
        drafts = json.loads((BUILD / 'draft-coverage.json').read_text(encoding='utf-8'))
    except (OSError, ValueError):
        drafts = {}
    functions = {}
    for row in rows:
        address = row['address'].lower()
        if address in c:
            continue
        entry = dict(address=address, symbol=row['symbol'], size=row['size'],
                     unit=row['unit'], asm=address in a)
        trial = triage.get(address)
        if trial and Path(trial['source']).is_file():
            entry.update(kind='triage', source=trial['source'], words=trial['words'],
                         status='compiles')
        elif address in models:
            build = models[address]
            entry.update(kind='model', source=build['source'], words=build['words'],
                         status='compiles', run=build['run'], model=build['model'])
        elif address in drafts and drafts[address].get('compiles'):
            build = drafts[address]
            entry.update(kind='draft', source=build.get('source'), words=build.get('words'),
                         status='compiles', toolchain=build.get('toolchain'))
        else:
            entry.update(kind='missing', status='missing')
        functions[address] = entry
    counts = {}
    for entry in functions.values():
        counts[entry['kind']] = counts.get(entry['kind'], 0) + 1
    data = dict(counts=counts, functions=functions)
    COVERAGE.write_text(json.dumps(data, indent=1) + '\n', encoding='utf-8')
    return data


def missing_by_size(data, min_size, max_size):
    rows = [entry for entry in data['functions'].values()
            if entry['kind'] == 'missing' and min_size <= entry['size'] <= max_size]
    rows.sort(key=lambda entry: (entry['size'], entry['address']))
    return rows


def queue_rows(drafts, retail, backlog):
    rows = []
    for path in sorted(Path(drafts).glob('*.cpp')):
        address = path.stem.lower()
        entry = backlog.get(address)
        if entry is None:
            continue
        row = dict(entry)
        add_debug([row], retail)
        side = path.with_suffix('.defsyms')
        defsyms = ([line.strip() for line in side.read_text().splitlines() if line.strip()]
                   if side.exists() else [])
        row.update(source=str(path.resolve()), words=999, defsyms=defsyms, elf='',
                   build_size=0, compiler='3.0b38-030307', opt='-O3',
                   type_edits=[], differing_pcs=[], retail_size=entry['size'])
        rows.append(row)
    return rows


def run(args):
    retail = lab.Elf(lab.ELF_PATH)
    backlog = {row['address'].lower(): row for row in inventory(retail, [])}
    deadline = monotonic() + args.hours * 3600
    batch_number = 0
    while monotonic() < deadline:
        data = classify()
        missing = missing_by_size(data, args.min_size, args.max_size)
        if not missing:
            print('no missing functions in this size band', flush=True)
            return
        batch_number += 1
        folder = BUILD / 'build-all' / ('batch-%03d' % batch_number)
        folder.mkdir(parents=True, exist_ok=True)
        print(f'batch {batch_number}: {len(missing)} missing, drafting {min(args.batch, len(missing))}',
              flush=True)
        try:
            drafts = generate_drafts(list(backlog.values()), folder, args.batch,
                                     args.min_size, args.max_size)
        except (OSError, subprocess.SubprocessError) as exc:
            print(f'draft generation failed: {exc}', flush=True)
            return
        rows = queue_rows(drafts, retail, backlog)
        if not rows:
            print('no drafts produced', flush=True)
            continue
        queue = folder / 'queue.json'
        queue.write_text(json.dumps(dict(counts={}, candidates=rows), indent=1) + '\n',
                         encoding='utf-8')
        run_dir = folder / 'run'
        command = [sys.executable, '-u', '-B', str(DECOMP / 'tools' / 'local_decomp.py'),
                   '--queue', str(queue), '--output', str(run_dir),
                   '--model', args.model, '--limit', str(len(rows)),
                   '--attempts', str(args.attempts), '--passes', '1',
                   '--hours', str(args.batch_hours), '--retry-scope', 'all']
        print('running model on', len(rows), 'drafts', flush=True)
        subprocess.run(command, check=False)
        done = classify()
        print('coverage now', done['counts'], flush=True)
        if (done['counts'].get('missing', 0) == 0
                and done['counts'].get('triage', 0) == 0):
            return


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest='command', required=True)
    sub.add_parser('coverage')
    runner = sub.add_parser('run')
    runner.add_argument('--hours', type=float, default=6)
    runner.add_argument('--batch', type=int, default=6)
    runner.add_argument('--batch-hours', type=float, default=0.5)
    runner.add_argument('--attempts', type=int, default=2)
    runner.add_argument('--min-size', type=int, default=40)
    runner.add_argument('--max-size', type=int, default=300)
    runner.add_argument('--model', default='qwen3-coder:30b')
    args = parser.parse_args()
    if args.command == 'coverage':
        data = classify()
        print(json.dumps(data['counts'], indent=1))
        return
    if args.hours <= 0 or args.batch < 1 or args.batch_hours <= 0 or args.attempts < 1:
        parser.error('hours, batch, batch-hours and attempts must be positive')
    run(args)


if __name__ == '__main__':
    main()
