"""Compile existing near builds with the 2.4 toolchain and report exact matches."""

import argparse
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
COMPILER = BUILD / 'toolchains' / '2.4-001213' / 'mwccps2.exe'
FLAGS = ('-Cpp_exceptions=off', '-sdatathreshold=0', '-opt', 'full',
         '-I' + str(DECOMP / 'decomp' / 'src'))
HELPERS = ('dpadd', 'dpsub', 'dpmul', 'dpdiv', 'dpcmp', 'dpneg', 'dptofp', 'dptoli',
           'dptoul', 'fptodp', 'fptosi', 'fptoui', 'litodp', '_dpflt', '_dpfle',
           '_dpfeq', '_dpfge', '_dpfgt', '_f_ulltof', '_f_lltof', '_f_ulltod',
           '_f_lltod')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--compiler', default='2.4-001213')
    parser.add_argument('--max-words', type=int, default=60)
    args = parser.parse_args()
    compiler = BUILD / 'toolchains' / args.compiler / 'mwccps2.exe'
    coverage = json.loads(COVERAGE.read_text(encoding='utf-8'))['functions']
    registered = {row['address'].lower() for row in
                  json.loads(MANIFEST.read_text(encoding='utf-8'))['functions']}
    candidates = []
    for address, entry in coverage.items():
        if address in registered or entry.get('kind') not in ('triage', 'draft', 'model'):
            continue
        words = entry.get('words')
        if words is None or words > args.max_words:
            continue
        source = Path(entry.get('source') or '')
        if source.is_file():
            candidates.append((address, entry, source))
    print('%d candidates' % len(candidates), flush=True)
    retail = Elf(str(lab.ELF_PATH))
    found = []
    for address, entry, source in candidates:
        side = source.with_suffix('.defsyms')
        defsyms = ([line.strip() for line in side.read_text(encoding='utf-8').splitlines()
                    if line.strip()] if side.is_file() else [])
        defsyms = tuple(defsyms) + tuple('%s=0x0' % name for name in HELPERS)
        size = int(entry['size'])
        expect = retail.loaded_bytes(int(address, 16), size)
        for opt in ('-O2', '-O3', '-O4'):
            for gp in (None, '0x4b8a70'):
                out = BUILD / 'tmp' / ('probe-sweep-%s.elf' % args.compiler)
                try:
                    build(compiler, lab.LINKER, source, out, address, entry['symbol'], opt,
                          extra_flags=FLAGS + (opt,), defsyms=defsyms, gp=gp,
                          diagnostics=subprocess.DEVNULL)
                except (subprocess.CalledProcessError, subprocess.TimeoutExpired):
                    continue
                elf = Elf(str(out))
                try:
                    start, length = elf.function(entry['symbol'])
                except ValueError:
                    continue
                if length != size:
                    continue
                if elf.loaded_bytes(start, size) == expect:
                    found.append(dict(address=address, size=size, symbol=entry['symbol'],
                                      source=str(source), opt=opt, gp=gp,
                                      defsyms=list(defsyms), words=entry.get('words')))
                    print('EXACT %s %s opt %s gp %s' % (address, entry['symbol'][:40],
                                                        opt, gp), flush=True)
                    break
            else:
                continue
            break
    out = BUILD / ('probe-exact-%s.json' % args.compiler)
    out.write_text(json.dumps(found, indent=1) + '\n', encoding='utf-8')
    print('%d exact; %s' % (len(found), out))


if __name__ == '__main__':
    main()
