"""Bulk-draft every non-verified function and record which drafts compile.

No model involved: this is the grunt-work half of `build_all.py`.  Each chunk
is decompiled with the local Ghidra project, translated to a compilable
translation unit by `call_draft.py`, then compiled across the toolchain matrix
so every function gets a verdict:

    compiles   -> best word diff and toolchain recorded
    build_error-> compiler/linker message recorded for a later repair pass
    skipped    -> Ghidra or the translator refused it (reason recorded)

    python -B decomp/tools/draft_all.py --chunk 60 --min-size 40 --max-size 900
    python -B decomp/tools/draft_all.py --summary

Results go to decomp/build/draft-coverage.json and feed `build_all.py
coverage` as kind `draft`.
"""

import argparse
import concurrent.futures
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
sys.path.insert(0, str(TOOLS))

import build_all  # noqa: E402
import match_lab as lab  # noqa: E402
from pipeline import GHIDRA, PROGRAM, PROJECT, PROJECT_DIR, SCRIPT_DIR  # noqa: E402

OUT = BUILD / 'draft-all'
REPORT = BUILD / 'draft-coverage.json'
DUMP_SCRIPT = 'BatchDecompile.java'


def load_report():
    try:
        return json.loads(REPORT.read_text(encoding='utf-8'))
    except (OSError, ValueError):
        return {}


def save_report(data):
    tmp = REPORT.with_suffix('.tmp')
    tmp.write_text(json.dumps(data, indent=1, sort_keys=True) + '\n', encoding='utf-8')
    tmp.replace(REPORT)


def missing_rows(min_size, max_size):
    try:
        coverage = json.loads((BUILD / 'build-coverage.json').read_text(encoding='utf-8'))
    except (OSError, ValueError):
        coverage = build_all.classify()
    rows = [entry for entry in coverage['functions'].values()
            if entry['kind'] == 'missing' and min_size <= entry['size'] <= max_size]
    rows.sort(key=lambda entry: (entry['size'], int(entry['address'], 16)))
    return rows


def ghidra_env(folder):
    env = os.environ.copy()
    java = Path(env.get('JAVA_HOME', r'C:\Program Files\Java\jdk-22'))
    if (java / 'bin' / 'java.exe').is_file():
        env['JAVA_HOME'] = str(java)
        env['PATH'] = str(java / 'bin') + os.pathsep + env.get('PATH', '')
    env['XDG_CONFIG_HOME'] = str(folder / 'ghidra-settings')
    env['XDG_CACHE_HOME'] = str(folder / 'ghidra-cache')
    return env


def decompile(folder, rows, timeout):
    address_file = folder / 'addresses.txt'
    dump = folder / 'decompiled.txt'
    address_file.write_text(''.join(row['address'] + '\n' for row in rows), encoding='ascii')
    command = [str(GHIDRA / 'support' / 'analyzeHeadless.bat'), str(PROJECT_DIR),
               PROJECT, '-process', PROGRAM, '-readOnly', '-noanalysis',
               '-scriptPath', str(SCRIPT_DIR), '-postScript', DUMP_SCRIPT,
               str(address_file), str(dump)]
    started = time.perf_counter()
    try:
        subprocess.run(command, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                       stdin=subprocess.DEVNULL, env=ghidra_env(folder), timeout=timeout,
                       check=False)
    except subprocess.TimeoutExpired:
        return dump if dump.is_file() else None, time.perf_counter() - started
    return dump if dump.is_file() else None, time.perf_counter() - started


def translate(folder, dump, jobs):
    drafts = folder / 'drafts'
    command = [sys.executable, '-B', str(TOOLS / 'call_draft.py'),
               '--decompiled', str(dump), '--out', str(drafts),
               '--try', '--jobs', str(jobs)]
    subprocess.run(command, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                   stdin=subprocess.DEVNULL, check=False,
                   timeout=max(300, 20 * jobs))
    try:
        return json.loads((folder / 'call-try-report.json').read_text(encoding='utf-8'))
    except (OSError, ValueError):
        return []


def run(args):
    report = load_report()
    rows = missing_rows(args.min_size, args.max_size)
    if args.limit:
        rows = rows[:args.limit]
    pending = [row for row in rows
               if args.retry_failures or row['address'] not in report]
    print('%d missing in band, %d already tried, %d pending'
          % (len(rows), len(rows) - len(pending), len(pending)), flush=True)
    started = time.perf_counter()
    base = OUT / ('band-%d-%d' % (args.min_size, args.max_size))
    if args.reuse:
        groups = {}
        for row in pending:
            name = report.get(row['address'], {}).get('chunk', '')
            if name:
                groups.setdefault(name, []).append(row)
        leftovers = [row for row in pending
                     if not report.get(row['address'], {}).get('chunk')]
        offset = 0
        while offset < len(leftovers):
            groups['chunk-new-%03d' % (offset // args.chunk + 1)] = \
                leftovers[offset:offset + args.chunk]
            offset += args.chunk
        work_items = [(OUT / name, chunk) for name, chunk in sorted(groups.items())]
    else:
        work_items = []
        for offset in range(0, len(pending), args.chunk):
            work_items.append((base / ('chunk-%03d' % (offset // args.chunk + 1)),
                               pending[offset:offset + args.chunk]))
    for folder, chunk in work_items:
        folder.mkdir(parents=True, exist_ok=True)
        print('%s: %d functions, %d-%d bytes'
              % (folder.name, len(chunk), chunk[0]['size'], chunk[-1]['size']),
              flush=True)
        dump = folder / 'decompiled.txt'
        if args.reuse and dump.is_file():
            seconds = 0.0
            print('  reusing dump', flush=True)
        else:
            dump, seconds = decompile(folder, chunk, timeout=max(300, 10 * len(chunk)))
            print('  ghidra %.1fs' % seconds, flush=True)
        results = translate(folder, dump, args.jobs) if dump else []
        seen = set()
        for result in results:
            address = str(result['address']).lower()
            seen.add(address)
            report[address] = dict(
                drafted=True, compiles=bool(result.get('ok')) or not result.get('error'),
                exact=bool(result.get('ok')),
                words=None if result.get('error') else result.get('diff'),
                toolchain=result.get('toolchain'), opt=result.get('opt'),
                error=(result.get('error') or '')[:200],
                source=str(result.get('source')), size=result.get('size'),
                symbol=result.get('symbol'), chunk=str(folder.relative_to(OUT)))
        skipped = [row for row in chunk if row['address'].lower() not in seen]
        for row in skipped:
            address = row['address'].lower()
            if address not in report:
                report[address] = dict(drafted=False, compiles=False,
                                       reason='skipped-or-timeout',
                                       size=row['size'], symbol=row['symbol'],
                                       chunk=str(folder.relative_to(OUT)))
        save_report(report)
        done = sum(1 for value in report.values() if value.get('compiles'))
        print('  drafted %d, compiling total %d/%d, %.1f min'
              % (len(results), done, len(report), (time.perf_counter() - started) / 60),
              flush=True)
    summarize(report)


def summarize(report=None):
    report = load_report() if report is None else report
    drafted = [value for value in report.values() if value.get('drafted')]
    compiling = [value for value in drafted if value.get('compiles')]
    exact = [value for value in drafted if value.get('exact')]
    errors = [value for value in drafted if value.get('error')]
    print(json.dumps(dict(tried=len(report), drafted=len(drafted), compiles=len(compiling),
                          exact=len(exact), build_errors=len(errors),
                          skipped=len(report) - len(drafted)), indent=1))
    closest = sorted((value for value in compiling if value.get('words') is not None),
                     key=lambda value: value['words'])[:15]
    for value in closest:
        print('%6s %-4s %s' % (value['words'], value.get('size'),
                               value.get('symbol', '?')[:60]))


def error_text(stdout):
    """Pull the compiler's first message out of MWCC's stdout report."""
    lines = (stdout or b'').decode('utf-8', 'replace').splitlines()
    for index, line in enumerate(lines):
        if 'Error:' not in line:
            continue
        parts = []
        for extra in lines[index + 1:]:
            stripped = extra.strip()
            if not stripped.startswith('#'):
                break
            body = stripped.lstrip('#').strip()
            if (not body or body.startswith('File:') or body.startswith('---')
                    or 'Compiler:' in body or re.match(r'^\d+:', body)):
                break
            parts.append(body)
            if len(parts) >= 3:
                break
        return ' '.join(parts).replace('^', '').strip()[:300]
    return ''


def diagnose(address, entry, source, work):
    from build_function import build
    import subprocess
    defsyms = ()
    side = source.with_suffix('.defsyms')
    if side.is_file():
        defsyms = tuple(line.strip() for line in side.read_text().splitlines() if line.strip())
    work.mkdir(parents=True, exist_ok=True)
    try:
        build(lab.TOOLCHAINS['3.0'], lab.LINKER, source, work / (address + '.elf'),
              address, entry['symbol'], '-O3',
              extra_flags=('-sdatathreshold', '0', '-I' + str(lab.DECOMP / 'src')),
              defsyms=defsyms, diagnostics=subprocess.PIPE)
        return ''
    except subprocess.CalledProcessError as exc:
        detail = error_text(exc.stdout)
        if not detail:
            stderr = (exc.stderr or b'').decode('utf-8', 'replace')
            names = re.findall(r"undefined reference to [`']([^'`]+)'", stderr)
            detail = ('link: ' + ', '.join(sorted(set(names)))) if names else 'build failed'
        return detail
    except Exception as exc:  # noqa: BLE001
        return str(exc)[:200]


def diagnose_all(args):
    report = load_report()
    failed = [(address, value) for address, value in sorted(report.items())
              if value.get('drafted') and not value.get('compiles')
              and Path(value.get('source') or '').is_file()]
    if args.limit:
        failed = failed[:args.limit]
    print('diagnosing %d failed drafts' % len(failed), flush=True)
    counts = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = {}
        for address, value in failed:
            source = Path(value['source'])
            futures[pool.submit(diagnose, address, value, source,
                                BUILD / 'draft-all' / 'diag' / address)] = address
        for future in concurrent.futures.as_completed(futures):
            address = futures[future]
            detail = future.result()
            report[address]['error_detail'] = detail
            key = re.sub(r"'[^']*'", "'<X>'", detail)[:120]
            counts[key] = counts.get(key, 0) + 1
    save_report(report)
    for key, count in sorted(counts.items(), key=lambda item: -item[1]):
        print('%4d  %s' % (count, key))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chunk', type=int, default=60)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--min-size', type=int, default=40)
    parser.add_argument('--max-size', type=int, default=900)
    parser.add_argument('--limit', type=int, default=0)
    parser.add_argument('--retry-failures', action='store_true')
    parser.add_argument('--reuse', action='store_true',
                        help='reuse an existing decompiled.txt in each chunk folder')
    parser.add_argument('--diagnose', action='store_true',
                        help='recompile failed drafts and group their compiler errors')
    parser.add_argument('--summary', action='store_true')
    args = parser.parse_args()
    if args.summary:
        summarize()
        return
    if args.diagnose:
        diagnose_all(args)
        return
    run(args)


if __name__ == '__main__':
    main()
