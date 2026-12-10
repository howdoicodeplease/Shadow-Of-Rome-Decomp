"""Search the compiler's optimisation surface for a byte-identical build.

`match_lab` varies the source shape over a small fixed set of compiler
invocations.  That leaves a class of one-word misses untouched: the source is
right and only the scheduler, peephole pass or inliner made a different choice.
CodeWarrior exposes those as `-opt speed|space`, `-opt level=n`, `-inline ...`,
and the levels are not aliases: `-O3` is `-opt level=3`, while `-O3 -opt speed`
additionally permits loop unrolling and a different scheduling policy.

This tool compiles one candidate under the whole matrix and reports every exact
match (usually exactly one), so a one-word near miss can be settled by evidence
instead of source guesses.

    python decomp/tools/flag_probe.py --address 0x144c20 --source draft.cpp \
        --defsym-file draft.defsyms
    python decomp/tools/flag_probe.py ... --apply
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

from build_function import build  # noqa: E402
from decode import dump  # noqa: E402
from match import Elf  # noqa: E402
import match_lab as lab  # noqa: E402

# (optimisation argument, extra flags, label)
FLAG_SETS = (
    ('-O3', (), 'O3'),
    ('-O2', (), 'O2'),
    ('-O4', (), 'O4'),
    ('-O3', ('-opt', 'speed'), 'O3-speed'),
    ('-O3', ('-opt', 'space'), 'O3-space'),
    ('-O2', ('-opt', 'speed'), 'O2-speed'),
    ('-O4', ('-opt', 'speed'), 'O4-speed'),
    ('-O3', ('-inline', 'off'), 'O3-noinline'),
    ('-O3', ('-inline', 'noauto'), 'O3-noauto'),
    ('-O1', (), 'O1'),
)

TOOLCHAINS = tuple(lab.TOOLCHAINS)


def compare(source, entry, work, compiler, optim, extra, defsyms):
    address = int(entry['address'], 16)
    size = int(entry['size'])
    out = work / 'candidate.elf'
    try:
        build(compiler, lab.LINKER, source, out, hex(address), entry['symbol'], optim,
              extra_flags=('-sdatathreshold', '0') + tuple(extra),
              defsyms=defsyms, diagnostics=subprocess.DEVNULL)
        candidate = Elf(str(out))
        available = lab.executable_available(candidate, address)
        n = min(size, available) & ~3
        if n <= 0:
            return {'ok': False, 'diff': 10 ** 9, 'error': 'no code'}
        actual = candidate.code(address, n)
        expected = Elf(str(lab.ELF_PATH)).code(address, size)[:n]
    except Exception as exc:  # noqa: BLE001
        return {'ok': False, 'diff': 10 ** 9, 'error': str(exc)[:200]}
    if n == size and actual == expected:
        return {'ok': True, 'diff': 0, 'actual': actual, 'expected': expected}
    diffs = (size - n) // 4 + sum(1 for i in range(0, n, 4)
                                  if actual[i:i + 4] != expected[i:i + 4])
    return {'ok': False, 'diff': diffs, 'actual': actual, 'expected': expected}


def fixture(address, symbol=None):
    retail = json.loads(lab.RETAIL.read_text(encoding='utf-8'))
    match = next((f for f in retail['functions']
                  if int(f['address'], 16) == int(address, 16)), None)
    if match is None:
        raise SystemExit('address not in the retail table')
    entry = {
        'address': match['address'],
        'size': int(match['size']),
        'symbol': symbol or match['names'][0],
        'unit': (match.get('compilation_units') or [{}])[0].get('source', 'c_recovered.cpp'),
    }
    if symbol is None:
        try:
            import dwarf1
            elf = Elf(str(lab.ELF_PATH))
            data = elf.section_data(elf.sections[elf.names.index('.debug')])
            sub = dwarf1.subprogram(data, int(match['subprogram_offsets'][0], 16),
                                    codewarrior=True)
            entry['symbol'] = sub.get('linkage_name') or entry['symbol']
        except Exception:  # noqa: BLE001
            pass
    return entry, match


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--address', required=True)
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--defsym-file', type=Path)
    parser.add_argument('--transform', action='append', default=[],
                        help='source transform to apply first (repeatable)')
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--apply', action='store_true')
    args = parser.parse_args(argv)

    entry, match = fixture(args.address)
    defsyms = list(args.defsym)
    if args.defsym_file:
        defsyms += [line.strip() for line in
                    args.defsym_file.read_text(encoding='utf-8').splitlines()
                    if line.strip()]
    base = args.source.read_text(encoding='utf-8')
    transformed, extra_defsyms = lab.apply_transforms(base, tuple(args.transform))
    defsyms += list(extra_defsyms)
    if args.transform:
        args.source = DECOMP / 'build' / 'flag-probe' / (
            '0x%x' % int(entry['address'], 16)) / (
            'transformed_%s.cpp' % '_'.join(args.transform).replace('+', '_'))
        args.source.parent.mkdir(parents=True, exist_ok=True)
        args.source.write_text(transformed, encoding='utf-8')
    work = DECOMP / 'build' / 'flag-probe' / ('0x%x' % int(entry['address'], 16))
    work.mkdir(parents=True, exist_ok=True)

    tasks = [(toolchain, optim, extra, label)
             for toolchain in TOOLCHAINS
             for optim, extra, label in FLAG_SETS]

    def run(task):
        toolchain, optim, extra, label = task
        result = compare(args.source, entry, work, lab.TOOLCHAINS[toolchain],
                         optim, extra, tuple(defsyms))
        result.update({'toolchain': toolchain, 'opt': optim, 'flags': ' '.join(extra),
                       'label': label})
        return result

    results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results.extend(pool.map(run, tasks))
    results.sort(key=lambda r: (not r['ok'], r['diff']))
    for result in results[:10]:
        state = 'MATCH' if result['ok'] else 'diff %d' % result['diff']
        print('%-9s %-10s %s' % (result['toolchain'], result['label'], state))
    best = results[0]
    if best['ok']:
        print('\nEXACT MATCH:', best['toolchain'], best['opt'], best['flags'])
        if args.apply:
            lab.apply_match(entry, {'source': str(args.source),
                                    'toolchain': best['toolchain'],
                                    'opt': best['opt'],
                                    'defsyms': tuple(defsyms)},
                            match['names'][0])
    else:
        print('\nbest diff %d on %s %s' % (best['diff'], best['toolchain'], best['label']))
        if best.get('expected'):
            for i in range(0, min(len(best['expected']), len(best['actual'])), 4):
                if best['expected'][i:i + 4] != best['actual'][i:i + 4]:
                    address = int(entry['address'], 16) + i
                    print('  %08x  retail %-22s candidate %s' % (
                        address,
                        dump(best['expected'][i:i + 4].hex(), address).strip().split('  ', 1)[-1],
                        dump(best['actual'][i:i + 4].hex(), address).strip().split('  ', 1)[-1]))
    return 0 if best['ok'] else 1


if __name__ == '__main__':
    raise SystemExit(main())
