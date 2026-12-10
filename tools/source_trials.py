"""Build a finite C++ source experiment and rank its raw retail comparisons.

The JSON plan specifies source, retail, compiler directory name, address, size,
symbol, and axes. Each axis has a name, literal find text, expected count
(default 1), and a variants object mapping labels to replacement text.
Optional flags, opt, defsyms, gp, and include fields control compilation.
Targets and protect map labels to half-open address ranges. An optional
shift_window checks nearby word-aligned offsets for moved ranges.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
from itertools import islice, product, zip_longest
import json
from pathlib import Path
import struct
import subprocess

from build_function import build
from live_diff import FLAGS, PREFIX, TOOLS
from match import Elf


def option_diagnostics(path):
    markers = ('unknown option', 'unknown #pragma', 'illegal #pragma', 'unrecognized pragma')
    if not path.exists():
        return []
    return [line.strip() for line in path.read_text(encoding='utf-8', errors='replace').splitlines()
            if any(marker in line.lower() for marker in markers)]


def mismatches(expected, actual, address):
    words = zip_longest(struct.iter_unpack('<I', expected), struct.iter_unpack('<I', actual))
    return {address + 4 * index for index, (left, right) in enumerate(words) if left != right}


def parse_ranges(config, address, size):
    result = {}
    for name, limits in config.items():
        start, end = (int(value, 0) for value in limits)
        if not address <= start < end <= address + size or (start - address) % 4 or (end - start) % 4:
            raise ValueError(f'{name}: use an aligned half-open range inside the retail function')
        result[name] = (start - address, end - address)
    return result


def nearby_matches(expected, actual, ranges, window):
    results = {}
    for name, (start, end) in ranges.items():
        reference = expected[start:end]
        scores = []
        for shift in range(-window, window + 1, 4):
            if start + shift < 0 or end + shift > len(actual):
                continue
            candidate = actual[start + shift:end + shift]
            score = len(mismatches(reference, candidate, 0))
            scores.append((score, abs(shift), shift))
        if scores:
            score, _, shift = min(scores)
            results[name] = {'shift': shift, 'words': score, 'exact': score == 0}
    return results


def variants(source, axes):
    seen = {source}
    yield (), source
    for choices in product(*[axis['variants'].items() for axis in axes]):
        candidate = source
        for axis, (_, replacement) in zip(axes, choices):
            needle = axis['find']
            if candidate.count(needle) != axis.get('count', 1):
                raise ValueError(f'{axis["name"]}: replacement input changed or occurrence count differs')
            candidate = candidate.replace(needle, replacement)
        if candidate not in seen:
            seen.add(candidate)
            yield tuple(name for name, _ in choices), candidate


def search_candidates(axes, parents, visited):
    for parent, code in parents:
        for axis_index, axis in enumerate(axes):
            if axis_index in parent:
                continue
            needle = axis['find']
            if code.count(needle) != axis.get('count', 1):
                continue
            for label, replacement in axis['variants'].items():
                candidate = code.replace(needle, replacement)
                digest = sha256(candidate.encode()).digest()
                if digest in visited:
                    continue
                visited.add(digest)
                edits = parent | {axis_index: label}
                labels = tuple(f'{axes[index]["name"]}: {edits[index]}' for index in sorted(edits))
                yield edits, (labels, candidate)


def select_parents(scored, targets, width):
    viable = [item for item in scored if 'error' not in item[0]]

    def best(key):
        selected = {}
        for item in sorted(viable, key=key):
            selected.setdefault(item[0]['sha256'], item)
            if len(selected) == width:
                break
        return selected.values()

    def global_key(item):
        row = item[0]
        return (not all(row['protected'].values()), row['words'], len(row['introduced']))

    picks = {item[0]['source']: item for item in best(global_key)}
    for name in targets:
        def local_key(item):
            row = item[0]
            nearby = row.get('nearby', {}).get(name, {})
            return (nearby.get('words', row['targets'][name]),
                    row['targets'][name], *global_key(item))

        picks.update((item[0]['source'], item) for item in best(local_key))
    return [(edits, code) for _, edits, code in picks.values()]


def run(plan, path, output, jobs, *, beam=0, rounds=0, max_builds=0, below=None):
    def resolve(name):
        return (path.parent / name).resolve()

    source = resolve(plan['source'])
    original = resolve(plan['retail'])
    address = int(plan['address'], 0)
    size = int(plan['size'], 0) if isinstance(plan['size'], str) else plan['size']
    symbol = plan['symbol']
    expected = Elf(original).loaded_bytes(address, size)
    target = parse_ranges(plan.get('targets', {}), address, size)
    protected = parse_ranges(plan.get('protect', {}), address, size)
    window = plan.get('shift_window', 0)
    if not isinstance(window, int) or window < 0 or window % 4:
        raise ValueError('shift_window must be a nonnegative multiple of four bytes')
    axes = plan['axes']
    source_text = source.read_text(encoding='utf-8-sig')
    for axis in axes:
        if not axis['find'] or source_text.count(axis['find']) != axis.get('count', 1):
            raise ValueError(f'{axis["name"]}: replacement input changed or occurrence count differs')
    output.mkdir(parents=True, exist_ok=False)
    compiler = (TOOLS / plan['compiler'] / 'mwccps2.exe').resolve()
    includes = [source.parent, source.parent.parent, *(resolve(item) for item in plan.get('include', []))]
    flags = (*plan.get('flags', FLAGS), *(f'-I{item}' for item in includes))
    opt = plan.get('opt', '-O3')

    def compile_one(index, item):
        labels, code = item
        candidate = output / (f'{index:04d}' + source.suffix)
        candidate.write_text(code, encoding='utf-8')
        elf_path = candidate.with_suffix('.elf')
        log_path = candidate.with_suffix('.log')
        result = {'source': candidate.name, 'choices': list(labels), 'log': log_path.name}
        try:
            with log_path.open('w', encoding='utf-8') as log:
                build(compiler, Path(str(PREFIX) + 'ld.bfd.exe'), candidate, elf_path,
                      hex(address), symbol, opt, extra_flags=flags,
                      diagnostics=log, defsyms=plan.get('defsyms', ()), gp=plan.get('gp'))
            result['option_diagnostics'] = option_diagnostics(log_path)
            elf = Elf(elf_path)
            entry, length = elf.function(symbol)
            result.update(size=length, entry=hex(entry))
            if entry != address:
                raise ValueError(f'linked address {entry:#x} differs from retail {address:#x}')
            return result, elf.loaded_bytes(entry, length)
        except (OSError, ValueError, subprocess.SubprocessError) as error:
            result['error'] = str(error)
            result['option_diagnostics'] = option_diagnostics(log_path)
            return result, None

    baseline, binary = compile_one(0, ((), source_text))
    if binary is None:
        raise ValueError(f'baseline build failed, see {output / baseline["log"]}')
    base_diff = mismatches(expected, binary, address)
    seen = {}
    results = []

    def record(row, code):
        if code is not None:
            diff = mismatches(expected, code, address)
            digest = sha256(code).hexdigest()
            row.update(
                words=len(diff), sha256=digest, duplicate_of=seen.get(digest),
                fixed=[hex(pc) for pc in sorted(base_diff - diff)],
                introduced=[hex(pc) for pc in sorted(diff - base_diff)],
                targets={name: len(mismatches(expected[lo:hi], code[lo:hi], address + lo))
                         for name, (lo, hi) in target.items()},
                protected={name: expected[lo:hi] == code[lo:hi]
                           for name, (lo, hi) in protected.items()},
                exact=code == expected,
            )
            if window:
                row['nearby'] = nearby_matches(expected, code, {**target, **protected}, window)
            seen.setdefault(digest, row['source'])
        results.append(row)
        return row

    def rank(row):
        return ('error' in row, not all(row.get('protected', {}).values()),
                row.get('size') != size, bool(row.get('introduced')),
                sum(row.get('targets', {}).values()), row.get('words', 0))

    def save(winner=None):
        report = {'plan': plan, 'baseline_words': len(base_diff), 'unique_binaries': len(seen),
                  'winner': winner, 'results': sorted(results, key=rank)}
        (output / 'report.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
        return report

    record(baseline, binary)
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        if not beam:
            candidates = (item for item in variants(source_text, axes) if item[0])
            for row, code in pool.map(compile_one, range(1, max_builds or 2**63), candidates):
                record(row, code)
            return save()

        parents = [({}, source_text)]
        visited = {sha256(source_text.encode()).digest()}
        for step in range(1, rounds + 1):
            pending = search_candidates(axes, parents, visited)
            batch = list(islice(pending, max_builds - len(results))) if max_builds else list(pending)
            if not batch:
                break
            start = len(results)
            scored = []
            winner = None
            for (edits, (_, text)), (row, code) in zip(
                    batch, pool.map(compile_one, range(start, start + len(batch)),
                                    (item for _, item in batch))):
                record(row, code)
                scored.append((row, edits, text))
                if (code is not None and below is not None and row['size'] == size and
                        row['words'] < below and all(row['protected'].values())):
                    if winner is None or row['words'] < winner['words']:
                        winner = row
            save(winner)
            print(f'Round {step}: {len(results)} builds, {len(seen)} distinct binaries, '
                  f'best {min(row["words"] for row in results if "words" in row)} words', flush=True)
            if winner:
                return save(winner)
            parents = select_parents(scored, target, beam)
    return save()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('plan', type=Path, help='JSON experiment plan with paths relative to this file')
    parser.add_argument('output', type=Path, help='new output directory')
    parser.add_argument('--jobs', type=int, default=4)
    parser.add_argument('--beam', type=int, default=0, help='keep this many distinct builds per target and globally')
    parser.add_argument('--rounds', type=int, default=3)
    parser.add_argument('--max-builds', type=int, default=0, help='limit builds including the baseline')
    parser.add_argument('--below', type=int, help='end beam search at a lower raw mismatch count')
    args = parser.parse_args()
    if min(args.beam, args.max_builds) < 0 or min(args.jobs, args.rounds) < 1:
        parser.error('jobs and rounds must be positive, limits must be nonnegative')
    if args.below is not None and not args.beam:
        parser.error('--below requires beam search')
    plan = json.loads(args.plan.read_text(encoding='utf-8-sig'))
    report = run(plan, args.plan.resolve(), args.output.resolve(), args.jobs,
                 beam=args.beam, rounds=args.rounds, max_builds=args.max_builds, below=args.below)
    print(f'{len(report["results"])} builds, {report["unique_binaries"]} distinct binaries')
    flagged = sum(bool(row['option_diagnostics']) for row in report['results'])
    if flagged:
        print(f'{flagged} builds reported an unsupported option or pragma')
    for row in [item for item in report['results'] if not item.get('duplicate_of')][:8]:
        if 'error' not in row:
            print(f'{row["source"]}: {row["words"]} differences, targets {row["targets"]}, '
                  f'{len(row["introduced"])} new')
    print(args.output / 'report.json')


if __name__ == '__main__':
    main()
