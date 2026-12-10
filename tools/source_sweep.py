"""Scan the C/C++ backlog and rank bounded compiler searches for AI review.

    python decomp/tools/source_sweep.py --limit 24 --jobs 12
    python decomp/tools/source_sweep.py --draft-dir decomp/build/pipeline/smoke-drafts
    python decomp/tools/source_sweep.py --generate 24 --min-size 128 --max-size 768

The report includes ranges without a draft. Use pipeline.py to generate more
drafts, then pass their directory here. Build artifacts stay under build/.
"""

import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor, as_completed
from hashlib import sha256
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

from build_function import build
from diffclass import compare_code
import match_lab as lab
from source_trials import mismatches


BUILD = lab.DECOMP / 'build'
FLAGS = ('-Cpp_exceptions=off', '-sdatathreshold=0', '-opt', 'full',
         f'-I{lab.DECOMP / "src"}')
PROFILES = (('3.0b38-030307', '-O3'), ('mwcps2-3.0.1-020123', '-O3'),
            ('3.0b38-030307', '-O4'))


def inventory(elf, directories):
    ranges = json.loads(lab.RETAIL.read_text(encoding='utf-8'))['functions']
    ledger = json.loads((BUILD / 'retail-functions.results.json').read_text(encoding='utf-8'))
    verified = set()
    if ledger.get('original_sha256') == elf.sha256:
        verified = {int(row['id'].split(':')[0], 16) for row in ledger['functions']
                    if (row.get('best') or row.get('retained_best') or {}).get('match')}
    symbols = json.loads((BUILD / 'retail-symbols.json').read_text(encoding='utf-8'))
    linkage = symbols['by_address'] if symbols.get('sha256') == elf.sha256 else {}
    drafts = {}
    for folder in directories:
        for path in sorted(folder.glob('*.cpp')):
            address = re.match(r'^(0x[0-9a-f]+)(?:\.|_)', path.name, re.I)
            if address:
                drafts.setdefault(int(address[1], 16), []).append(path)
    backlog = []
    for row in ranges:
        address = int(row['address'], 16)
        if address in verified:
            continue
        symbol = linkage.get(hex(address), {}).get('linkage') or row['names'][0]
        unit = (row.get('compilation_units') or [{}])[0].get('source', '')
        backlog.append(dict(address=hex(address), size=row['size'], symbol=symbol,
                            unit=unit, drafts=[str(p) for p in drafts.get(address, [])]))
    return backlog


def search(entry, retail, output, budget):
    address, size, symbol = int(entry['address'], 16), entry['size'], entry['symbol']
    expected = retail.loaded_bytes(address, size)
    folder = output / entry['address']
    folder.mkdir(exist_ok=True)
    seen_sources, seen_binaries = set(), set()
    attempts = errors = 0
    best = None

    def compile_candidate(source, target, compiler, opt, defsyms, include):
        with (folder / 'last-build.log').open('w', encoding='utf-8') as log:
            build(compiler, lab.LINKER, source, target, hex(address), symbol, opt,
                  extra_flags=(*FLAGS, opt, f'-I{include}'), defsyms=defsyms, diagnostics=log)
        elf = lab.Elf(target)
        start, length = elf.function(symbol)
        if start != address:
            raise ValueError(f'function starts at {start:#x}')
        return elf.loaded_bytes(start, length)

    with tempfile.TemporaryDirectory(dir=folder) as scratch:
        temp = Path(scratch)
        transform_sets = [(), *(('addr-symbols', 'float-literals', *names)
                                for names in lab.subset_variants(1))]
        for transforms in transform_sets:
            for path in map(Path, entry['drafts']):
                sidecar = path.with_suffix('.defsyms')
                if not sidecar.exists() and path.name.endswith('.base.cpp'):
                    sidecar = path.with_name(path.name.removesuffix('.base.cpp') + '.defsyms')
                definitions = (tuple(line.strip() for line in sidecar.read_text().splitlines()
                                     if line.strip()) if sidecar.exists() else ())
                text, extra = lab.apply_transforms(path.read_text(encoding='utf-8-sig'), transforms)
                definitions += tuple(extra)
                source = temp / 'candidate.cpp'
                source.write_text(text, encoding='utf-8')
                for profile, opt in PROFILES:
                    compiler = BUILD / 'toolchains' / profile / 'mwccps2.exe'
                    key = (sha256(text.encode()).digest(), definitions, path.parent, profile, opt)
                    if key in seen_sources or not compiler.is_file():
                        continue
                    seen_sources.add(key)
                    if attempts >= budget:
                        break
                    attempts += 1
                    try:
                        code = compile_candidate(source, temp / 'trial.elf', compiler, opt,
                                                 definitions, path.parent)
                    except (OSError, ValueError, subprocess.SubprocessError):
                        errors += 1
                        continue
                    digest = sha256(code).hexdigest()
                    if digest in seen_binaries:
                        continue
                    seen_binaries.add(digest)
                    diff = mismatches(expected, code, address)
                    score = (len(diff), abs(len(code) - size))
                    if best is not None and score >= best[0]:
                        continue
                    retained = folder / 'best.cpp'
                    retained.write_text(text, encoding='utf-8')
                    best_elf = folder / 'best.elf'
                    shutil.copyfile(temp / 'trial.elf', best_elf)
                    result = dict(words=len(diff), actual_size=len(code),
                                  matching_bytes=sum(x == y for x, y in zip(expected, code)),
                                  sha256=digest, source=str(retained), seed=str(path),
                                  elf=str(best_elf),
                                  include=str(path.parent), compiler=profile, opt=opt,
                                  defsyms=definitions, transforms=transforms,
                                  differing_addresses=[hex(pc) for pc in sorted(diff)[:32]])
                    best = score, code, result
                    if code == expected:
                        try:
                            independently_built = compile_candidate(
                                retained, folder / 'verified.elf', compiler, opt, definitions,
                                path.parent)
                            result['independently_verified'] = independently_built == expected
                        except (OSError, ValueError, subprocess.SubprocessError) as exc:
                            result['verification_error'] = str(exc)
                        break
                if attempts >= budget or (best and best[0] == (0, 0)):
                    break
            if attempts >= budget or (best and best[0] == (0, 0)):
                break
    result = dict(entry, attempts=attempts, errors=errors, distinct_binaries=len(seen_binaries))
    if best is None:
        return dict(result, status='build_error', log=str(folder / 'last-build.log'))
    _, code, detail = best
    status = 'exact' if detail.get('independently_verified') else 'candidate'
    if len(code) == size and 0 < detail['words'] <= 12:
        status = 'near_match'
    if code == expected and status != 'exact':
        status = 'verification_failed'
    if code != expected:
        detail['diagnosis'] = compare_code(expected, code, address, limit=12)
    return dict(result, status=status, best=detail)


def generate_drafts(backlog, output, count, min_size, max_size):
    from pipeline import GHIDRA, PROGRAM, PROJECT, PROJECT_DIR, SCRIPT_DIR, TOOLS

    selected = sorted((row for row in backlog if not row['drafts']
                       and min_size <= row['size'] <= max_size
                       and Path(row['unit']).suffix.lower() in {'.c', '.cpp', '.icp'}),
                      key=lambda row: (-row['size'], int(row['address'], 16)))[:count]
    folder = output / 'generated-drafts'
    if not selected:
        return folder
    address_file = output / 'draft-addresses.txt'
    dump = output / 'decompiled.txt'
    address_file.write_text(''.join(row['address'] + '\n' for row in selected),
                            encoding='ascii')
    print(f'Generating up to {len(selected)} missing C/C++ drafts', flush=True)
    commands = [
        [GHIDRA / 'support' / 'analyzeHeadless.bat', PROJECT_DIR, PROJECT, '-process',
         PROGRAM, '-readOnly', '-noanalysis', '-scriptPath', SCRIPT_DIR,
         '-postScript', 'BatchDecompile.java', address_file, dump],
        [sys.executable, '-B', TOOLS / 'call_draft.py', '--decompiled', dump,
         '--out', folder],
    ]
    env = os.environ.copy()
    java = Path(env.get('JAVA_HOME', r'C:\Program Files\Java\jdk-22'))
    if (java / 'bin' / 'java.exe').is_file():
        env['JAVA_HOME'] = str(java)
        env['PATH'] = str(java / 'bin') + os.pathsep + env.get('PATH', '')
    env['XDG_CONFIG_HOME'] = str(output / 'ghidra-settings')
    env['XDG_CACHE_HOME'] = str(output / 'ghidra-cache')
    with (output / 'draft-generation.log').open('w', encoding='utf-8') as log:
        for command in commands:
            subprocess.run([str(arg) for arg in command], stdout=log, stderr=log,
                           stdin=subprocess.DEVNULL, env=env, timeout=max(120, 10 * len(selected)),
                           check=True)
    return folder


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--draft-dir', action='append', type=Path)
    parser.add_argument('--limit', type=int, default=24, help='build targets, 0 selects all with drafts')
    parser.add_argument('--offset', type=int, default=0, help='skip this many eligible targets')
    parser.add_argument('--budget', type=int, default=24, help='maximum builds per function')
    parser.add_argument('--generate', type=int, default=0,
                        help='draft this many missing C/C++ ranges with the local Ghidra project')
    parser.add_argument('--min-size', type=int, default=0)
    parser.add_argument('--max-size', type=int, default=1 << 30)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--output', type=Path, default=BUILD / 'source-sweep')
    args = parser.parse_args()
    if min(args.limit, args.generate, args.offset) < 0 or args.jobs < 1 or args.budget < 1:
        parser.error('limit, offset and generate must be nonnegative; jobs and budget must be positive')
    if not 0 <= args.min_size <= args.max_size:
        parser.error('size bounds must be nonnegative and in ascending order')
    folders = args.draft_dir or [
        BUILD / 'ghidra-pipeline' / 'drafts', *sorted((BUILD / 'pipeline').glob('*-drafts')),
    ]
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    generated = output / 'generated-drafts'
    folders = [*dict.fromkeys([*(folder.resolve() for folder in folders), generated])]
    retail = lab.Elf(lab.ELF_PATH)
    backlog = inventory(retail, folders)
    generation_error = None
    if args.generate:
        try:
            generate_drafts(backlog, output, args.generate, args.min_size, args.max_size)
        except (OSError, subprocess.SubprocessError) as error:
            generation_error = str(error)
            print(f'Draft generation failed. See {output / "draft-generation.log"}', flush=True)
        backlog = inventory(retail, folders)
    ready = sorted((row for row in backlog if row['drafts']
                    and args.min_size <= row['size'] <= args.max_size),
                   key=lambda row: (-row['size'], int(row['address'], 16)))
    selected = ready[args.offset:args.offset + args.limit] if args.limit else ready[args.offset:]
    outcomes = {}

    def report():
        rows = sorted((outcomes.get(row['address'], dict(
            row, status='ready' if row['drafts'] else 'needs_draft')) for row in backlog),
            key=lambda row: (row['status'] != 'exact', row['status'] != 'near_match',
                             row.get('best', {}).get('words', float('inf')), -row['size']))
        data = dict(retail_sha256=retail.sha256, selected=len(selected),
                    completed=len(outcomes), status_counts=dict(Counter(r['status'] for r in rows)),
                    new_exact_bytes=sum(r['size'] for r in rows if r['status'] == 'exact'),
                    functions=rows)
        if generation_error:
            data['generation_error'] = generation_error
        tmp = output / 'report.tmp'
        tmp.write_text(json.dumps(data, indent=2) + '\n', encoding='utf-8')
        tmp.replace(output / 'report.json')
        return data

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        pending = {pool.submit(search, row, retail, output, args.budget): row for row in selected}
        for future in as_completed(pending):
            row = pending[future]
            try:
                outcomes[row['address']] = future.result()
            except (OSError, ValueError, subprocess.SubprocessError) as error:
                outcomes[row['address']] = dict(row, status='build_error', error=str(error))
            if len(outcomes) % 10 == 0:
                report()
    data = report()
    print(f"{len(backlog)} outstanding ranges, {len(ready)} with drafts, {len(selected)} searched")
    print(data['status_counts'])
    print(output / 'report.json')


if __name__ == '__main__':
    main()
