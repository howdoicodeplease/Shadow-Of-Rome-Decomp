"""Recompile failed drafts with every working compiler and record any build.

    python -B decomp/tools/compile_all.py --jobs 8
    python -B decomp/tools/compile_all.py --jobs 8 --apply

Builds that compile are written back into `build/draft-coverage.json`, so
`build_all.py coverage` counts them. Exact matches are listed for registration;
`--apply` registers them through register_function.py.
"""

import argparse
import concurrent.futures
import json
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, 'decomp/tools')
sys.path.insert(0, 'decomp/build')
import match_lab as lab  # noqa: E402
from build_function import build  # noqa: E402
from match import Elf  # noqa: E402

DECOMP = Path('.').resolve()
BUILD = DECOMP / 'decomp' / 'build'
COVERAGE = BUILD / 'draft-coverage.json'
MANIFEST = DECOMP / 'decomp' / 'config' / 'retail-functions.json'
FLAGS = ('-Cpp_exceptions=off', '-sdatathreshold=0', '-opt', 'full',
         '-I' + str(DECOMP / 'decomp' / 'src'))
HELPERS = ('dpadd', 'dpsub', 'dpmul', 'dpdiv', 'dpcmp', 'dpneg', 'dptofp', 'dptoli',
           'dptoul', 'fptodp', 'fptosi', 'fptoui', 'litodp', '_dpflt', '_dpfle',
           '_dpfeq', '_dpfge', '_dpfgt', '_f_ulltof', '_f_lltof', '_f_ulltod',
           '_f_lltod')
COMPILERS = (
    '2.4-001213', '3.0-011126', '3.0.1b119-040914', '3.0b38-030307',
    'mwcps2-2.3.3-000906', 'mwcps2-3.0.1-020123', 'mwcps2-3.0.1b103-040528',
    'mwcps2-3.0.1b145-050209', 'mwcps2-3.0.1b151-050317', 'mwcps2-3.0.1b198-051011',
    'mwcps2-3.0.1b205-051227', 'mwcps2-3.0.1b210-060308', 'mwcps2-3.0.1b44-030325',
    'mwcps2-3.0.1b51-030512', 'mwcps2-3.0.1b74-030811', 'mwcps2-3.0.1b75-030916',
    'mwcps2-3.0.1b87-031208', 'mwcps2-3.0.1b95-040309', 'mwcps2-3.0.3-020716',
    'mwcps2-3.0b50-030527', 'mwcps2-3.0b52-030722',
)
RETAIL = Elf(str(lab.ELF_PATH))


def try_build(address, entry, source, compiler):
    size = int(entry['size'])
    side = source.with_suffix('.defsyms')
    defsyms = ([line.strip() for line in side.read_text(encoding='utf-8').splitlines()
                if line.strip()] if side.is_file() else [])
    defsyms = tuple(defsyms) + tuple('%s=0x0' % name for name in HELPERS)
    out = BUILD / 'tmp' / 'compile-all' / ('%s-%s.elf' % (address, compiler))
    out.parent.mkdir(parents=True, exist_ok=True)
    try:
        build(BUILD / 'toolchains' / compiler / 'mwccps2.exe', lab.LINKER, source, out,
              address, entry['symbol'], '-O3', extra_flags=FLAGS + ('-O3',),
              defsyms=defsyms, diagnostics=subprocess.DEVNULL)
    except (subprocess.CalledProcessError, subprocess.TimeoutExpired):
        return None
    elf = Elf(str(out))
    try:
        start, length = elf.function(entry['symbol'])
    except ValueError:
        return None
    n = min(size, length) & ~3
    actual = elf.loaded_bytes(start, n) if n else b''
    expected = RETAIL.loaded_bytes(start, size)
    diffs = sum(1 for i in range(0, n, 4) if actual[i:i + 4] != expected[i:i + 4])
    diffs += (size - n) // 4
    return dict(compiler=compiler, words=diffs, exact=(length == size and diffs == 0),
                length=length)


def check(item):
    address, entry = item
    source = Path(entry['source'])
    best = None
    for compiler in COMPILERS:
        result = try_build(address, entry, source, compiler)
        if result is None:
            continue
        if result['exact']:
            return dict(address=address, size=entry['size'], symbol=entry['symbol'],
                        source=str(source), compiler=compiler, words=0, exact=True)
        if best is None or result['words'] < best['words']:
            best = result
    if best is None:
        return None
    return dict(address=address, size=entry['size'], symbol=entry['symbol'],
                source=str(source), exact=False, **best)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--limit', type=int, default=0)
    parser.add_argument('--apply', action='store_true')
    args = parser.parse_args()
    report = json.loads(COVERAGE.read_text(encoding='utf-8'))
    items = [(address, entry) for address, entry in report.items()
             if not entry.get('compiles') and entry.get('source')
             and Path(entry['source']).is_file()]
    items.sort(key=lambda item: item[1].get('size') or 0)
    if args.limit:
        items = items[:args.limit]
    print('%d failed drafts, %d compilers' % (len(items), len(COMPILERS)), flush=True)
    builds, exacts = [], []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = {pool.submit(check, item): item for item in items}
        for future in concurrent.futures.as_completed(futures):
            result = future.result()
            if not result:
                continue
            address = result['address']
            entry = report[address]
            entry.update(compiles=True, exact=result['exact'], words=result['words'],
                         toolchain=result['compiler'], opt='-O3', error='')
            builds.append(result)
            if result['exact']:
                exacts.append(result)
                print('EXACT %s %s via %s' % (address, result['symbol'][:36],
                                              result['compiler']), flush=True)
    COVERAGE.write_text(json.dumps(report, indent=1, sort_keys=True) + '\n',
                        encoding='utf-8')
    out = BUILD / 'compile-all.json'
    out.write_text(json.dumps(dict(builds=len(builds), exact=exacts), indent=1) + '\n',
                   encoding='utf-8')
    print('%d new builds, %d exact; %s' % (len(builds), len(exacts), out))


if __name__ == '__main__':
    main()
