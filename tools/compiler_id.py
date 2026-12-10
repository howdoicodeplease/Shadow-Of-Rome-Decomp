"""Compile every verified function with every available compiler build.

The `.comment` string is the linker's version and does not identify the
compiler, so the only reliable identifier is behaviour: the retail build should
reproduce the largest number of already-verified functions with one set of
flags. This is the fingerprint, run over the whole corpus.

    python decomp/tools/compiler_id.py
    python decomp/tools/compiler_id.py --limit 100 --builds 3.0b38-030307
"""

import argparse
import concurrent.futures
import json
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

import match_lab as lab  # noqa: E402
from match import Elf  # noqa: E402
from build_function import build as BUILD  # noqa: E402

BUILDS = [
    '2.4-001213', '3.0-011126', '3.0b38-030307', '3.0.1b119-040914',
    'mwcps2-3.0.1-020123', 'mwcps2-3.0.3-020716', 'mwcps2-3.0b50-030527',
    'mwcps2-3.0.1b210-060308',
]


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--builds', nargs='*', default=BUILDS)
    parser.add_argument('--limit', type=int, default=0)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--flag', action='append', default=[],
                        help='extra compiler flag, repeatable')
    args = parser.parse_args(argv)
    manifest = json.loads((DECOMP / 'config' / 'retail-functions.json')
                          .read_text(encoding='utf-8'))['functions']
    if args.limit:
        manifest = manifest[:args.limit]
    retail = Elf(str(lab.ELF_PATH))
    work = DECOMP / 'build' / 'compiler-id'
    work.mkdir(parents=True, exist_ok=True)

    results = {}
    for build_name in args.builds:
        compiler = DECOMP / 'build' / 'toolchains' / build_name / 'mwccps2.exe'
        if not compiler.exists():
            print('%-24s missing' % build_name)
            continue

        def measure(entry):
            command = entry['variants'][0]['command']
            defsyms = tuple(command[i + 1] for i, c in enumerate(command)
                            if c == '--defsym')
            opt = next((c.split('=', 1)[1] for c in command if c.startswith('--opt=')),
                       '-O3')
            source = DECOMP / entry['variants'][0]['source'][3:]
            if not source.exists():
                return None
            address = int(entry['address'], 16)
            size = int(entry['size'])
            folder = work / build_name / entry['address']
            folder.mkdir(parents=True, exist_ok=True)
            out = folder / 'candidate.elf'
            try:
                BUILD(compiler, lab.LINKER, source, out, entry['address'],
                      entry['symbol'], opt,
                      extra_flags=('-sdatathreshold', '0', '-Cpp_exceptions=off',
                                   '-I' + str(DECOMP / 'src'), *args.flag),
                      defsyms=defsyms, diagnostics=subprocess.DEVNULL)
                actual = Elf(str(out)).code(address, size)
                expected = retail.code(address, size)
            except Exception:  # noqa: BLE001
                return None
            return size if actual == expected else 0

        matched = 0
        total = 0
        bytes_matched = 0
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
            for outcome in pool.map(measure, manifest):
                if outcome is None:
                    continue
                total += 1
                if outcome:
                    matched += 1
                    bytes_matched += outcome
        results[build_name] = {'matched': matched, 'built': total,
                               'bytes': bytes_matched}
        print('%-24s %3d/%3d built, %5d bytes' % (
            build_name, matched, total, bytes_matched))

    output = work / 'compiler-id.json'
    output.write_text(json.dumps(results, indent=1) + '\n', encoding='utf-8')
    best = max(results.items(), key=lambda item: item[1]['bytes'], default=None)
    if best:
        print('best:', best[0], best[1])
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
