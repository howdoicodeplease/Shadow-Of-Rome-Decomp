"""Try every distinct mwccps2 build on existing near builds.

    python -B decomp/tools/probe_all.py --max-words 60 --jobs 8
    python -B decomp/tools/probe_all.py --max-words 60 --opt -O4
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
COVERAGE = BUILD / 'build-coverage.json'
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


def candidates(max_words):
    coverage = json.loads(COVERAGE.read_text(encoding='utf-8'))['functions']
    registered = {row['address'].lower() for row in
                  json.loads(MANIFEST.read_text(encoding='utf-8'))['functions']}
    rows = []
    for address, entry in coverage.items():
        if address in registered or entry.get('kind') not in ('triage', 'draft', 'model'):
            continue
        words = entry.get('words')
        if words is None or words > max_words:
            continue
        source = Path(entry.get('source') or '')
        if source.is_file():
            rows.append((address, entry, source))
    rows.sort(key=lambda item: (item[1].get('words') or 999, item[1]['size']))
    return rows


def try_compiler(address, entry, source, compiler, opt):
    size = int(entry['size'])
    side = source.with_suffix('.defsyms')
    defsyms = ([line.strip() for line in side.read_text(encoding='utf-8').splitlines()
                if line.strip()] if side.is_file() else [])
    defsyms = tuple(defsyms) + tuple('%s=0x0' % name for name in HELPERS)
    out = BUILD / 'tmp' / 'probe-all' / ('%s-%s.elf' % (address, compiler))
    out.parent.mkdir(parents=True, exist_ok=True)
    try:
        build(BUILD / 'toolchains' / compiler / 'mwccps2.exe', lab.LINKER, source, out,
              address, entry['symbol'], opt, extra_flags=FLAGS + (opt,),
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
    return dict(diff=diffs, exact=(length == size and diffs == 0), compiler=compiler,
                opt=opt, length=length)


def check(candidate, opt):
    address, entry, source = candidate
    best = None
    for compiler in COMPILERS:
        result = try_compiler(address, entry, source, compiler, opt)
        if result is None:
            continue
        if result['exact']:
            return dict(address=address, size=entry['size'], symbol=entry['symbol'],
                        source=str(source), words=entry.get('words'), **result)
        if best is None or result['diff'] < best['diff']:
            best = result
    return dict(address=address, size=entry['size'], symbol=entry['symbol'],
                source=str(source), words=entry.get('words'), **best) if best else None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--max-words', type=int, default=60)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--opt', default='-O3')
    args = parser.parse_args()
    rows = candidates(args.max_words)
    print('%d candidates, %d compilers' % (len(rows), len(COMPILERS)), flush=True)
    found = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = {pool.submit(check, row, args.opt): row for row in rows}
        for future in concurrent.futures.as_completed(futures):
            result = future.result()
            if not result:
                continue
            if result['exact']:
                found.append(result)
                print('EXACT %s %s words %s via %s %s'
                      % (result['address'], result['symbol'][:36], result['words'],
                         result['compiler'], result['opt']), flush=True)
    out = BUILD / ('probe-all-%s.json' % args.opt.lstrip('-'))
    out.write_text(json.dumps(found, indent=1) + '\n', encoding='utf-8')
    print('%d exact; %s' % (len(found), out))


if __name__ == '__main__':
    main()
