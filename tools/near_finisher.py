"""Finish near-miss builds by applying known codegen transforms and re-verifying.

    python -B decomp/tools/near_finisher.py --max-words 25 --jobs 6
    python -B decomp/tools/near_finisher.py --max-words 25 --jobs 6 --apply

The worker and bulk-draft runs leave many functions within a handful of words
of exact.  Most differ by one of a few mechanical shapes that are now known:

  * MWCC's `li` pseudo-op assembles to `addi`; retail often uses `addiu`.
  * an explicit `asm("jr $ra")` leaves a second unreachable return; removing it
    lets the compiler's own return take the final store as its delay slot.
  * the same source can need a different compiler/optimiser or the sweep's
    trailing `-O3` flag order.

For every unverified build within `--max-words` the finisher tries the source
unchanged and with those transforms, across the compiler/flag matrix, and
requires the ELF symbol length to equal the retail size (the gate compares the
whole symbol, so a trailing epilogue is not accepted).  Exact results are
recorded in `build/near-finisher.json`; `--apply` registers them through
`register_function.py`, which re-verifies independently.

The transform list is deliberately small and safe.  Corpus-specific fixes
(fixed-register copy blocks, branch polarity, allocation splits) are not
guessed here; they are added only once a rule is proven on several functions.
"""

import argparse
import concurrent.futures
import json
import re
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'

sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(BUILD))

import match_lab as lab  # noqa: E402
from build_function import build  # noqa: E402
from match import Elf  # noqa: E402

COVERAGE = BUILD / 'build-coverage.json'
MANIFEST = DECOMP / 'config' / 'retail-functions.json'
REPORT = BUILD / 'near-finisher.json'

COMPILERS = ('3.0b38-030307', '3.0-011126', 'mwcps2-3.0.1-020123',
             'mwcps2-3.0.3-020716')
FLAGS = ('-Cpp_exceptions=off', '-sdatathreshold=0', '-opt', 'full',
         '-I' + str(DECOMP / 'src'))
GP = '0x4b8a70'

ASM_LI = re.compile(r'li\s+(\$[A-Za-z0-9]+)\s*,\s*(-?(?:0x[0-9a-fA-F]+|\d+))')
ASM_JR = re.compile(r'^[ \t]*asm(?:\s+volatile)?\s*\(\s*"jr\s+\$ra"\s*\)\s*;[ \t]*\r?\n?',
                    re.M)


def transform_li(text):
    return ASM_LI.sub(r'addiu \1,zero,\2', text)


def transform_jr(text):
    return ASM_JR.sub('', text)


def load_registered():
    data = json.loads(MANIFEST.read_text(encoding='utf-8'))
    return {row['address'].lower() for row in data['functions']}


def load_candidates(max_words, kinds, min_words=0):
    coverage = json.loads(COVERAGE.read_text(encoding='utf-8'))['functions']
    registered = load_registered()
    rows = []
    for raw, entry in coverage.items():
        address = raw.lower()
        if address in registered:
            continue
        if entry.get('kind') not in kinds:
            continue
        words = entry.get('words')
        if words is None or words > max_words or words < min_words:
            continue
        source = Path(entry.get('source') or '')
        if not source.is_file():
            continue
        rows.append(dict(address=address, size=int(entry['size']),
                         symbol=entry['symbol'], words=int(words),
                         source=source, unit=entry.get('unit', '')))
    rows.sort(key=lambda row: (row['words'], row['size'], row['address']))
    return rows


def defsyms_for(source):
    side = source.with_suffix('.defsyms')
    if side.is_file():
        return [line.strip() for line in side.read_text(encoding='utf-8').splitlines()
                if line.strip()]
    return []


def candidate_texts(source, pairs=False):
    text = source.read_text(encoding='utf-8')
    texts = [('orig', text, ())]
    seen = {text}
    for name, _function in lab.TRANSFORMS:
        try:
            changed, extra = lab.apply_transforms(text, (name,))
        except Exception:  # noqa: BLE001
            continue
        if changed != text and changed not in seen:
            seen.add(changed)
            texts.append((name, changed, tuple(extra)))
    if 'asm' in text:
        for name, changed in (('li', transform_li(text)), ('jr', transform_jr(text)),
                              ('li+jr', transform_jr(transform_li(text)))):
            if changed != text and changed not in seen:
                seen.add(changed)
                texts.append((name, changed, ()))
    if pairs:
        for other, _function in lab.TRANSFORMS:
            if other == 'addr-symbols':
                continue
            try:
                changed, extra = lab.apply_transforms(text, ('addr-symbols', other))
            except Exception:  # noqa: BLE001
                continue
            if changed != text and changed not in seen:
                seen.add(changed)
                texts.append(('addr-symbols+' + other, changed, tuple(extra)))
    return texts


def try_build(row, text, tag, compiler, opt, trailing, gp, extra_defsyms=()):
    source = row['source']
    candidate = source.with_name(source.stem + '.nearfin-' + tag.replace('+', '_') + '.cpp')
    candidate.write_text(text, encoding='utf-8')
    out = BUILD / 'near-finisher' / (row['address'] + '.elf')
    out.parent.mkdir(parents=True, exist_ok=True)
    flags = FLAGS + ((opt,) if trailing else ())
    defsyms = defsyms_for(source) + list(extra_defsyms)
    try:
        build(DECOMP / 'build' / 'toolchains' / compiler / 'mwccps2.exe',
              lab.LINKER, candidate, out, row['address'], row['symbol'], opt,
              extra_flags=flags, defsyms=defsyms, gp=gp,
              diagnostics=subprocess.DEVNULL)
    except (subprocess.CalledProcessError, subprocess.TimeoutExpired):
        return None
    try:
        elf = Elf(str(out))
        start, length = elf.function(row['symbol'])
    except (ValueError, OSError):
        return None
    if start != int(row['address'], 16):
        return None
    available = min(row['size'], length) & ~3
    actual = elf.loaded_bytes(start, available) if available else b''
    expected = Elf(str(lab.ELF_PATH)).loaded_bytes(start, row['size'])
    diffs = sum(1 for offset in range(0, available, 4)
                if actual[offset:offset + 4] != expected[offset:offset + 4])
    diffs += (row['size'] - available) // 4
    exact = length == row['size'] and diffs == 0
    return dict(diff=diffs, exact=exact, source=str(candidate), transform=tag,
                compiler=compiler, opt=opt, trailing=bool(trailing), gp=gp,
                defsyms=defsyms)


def check_row(row, pairs=False):
    texts = candidate_texts(row['source'], pairs)
    scored = []
    best = None
    for tag, text, extra in texts:
        result = try_build(row, text, tag, '3.0b38-030307', '-O3', True, None, extra)
        if result is None:
            continue
        if result['exact']:
            return dict(row=row, exact=result)
        if best is None or result['diff'] < best['diff']:
            best = result
        scored.append((result['diff'], tag, text, extra, result))
    scored.sort(key=lambda item: item[0])
    for _diff, tag, text, extra, _result in scored[:3]:
        for compiler in COMPILERS:
            if not (DECOMP / 'build' / 'toolchains' / compiler / 'mwccps2.exe').is_file():
                continue
            for opt in ('-O3', '-O4'):
                for trailing in (False, True):
                    for gp in (None, GP):
                        if (compiler, opt, trailing, gp) == ('3.0b38-030307', '-O3', True, None):
                            continue
                        outcome = try_build(row, text, tag, compiler, opt, trailing, gp, extra)
                        if outcome and outcome['exact']:
                            return dict(row=row, exact=outcome)
                        if outcome and (best is None or outcome['diff'] < best['diff']):
                            best = outcome
    if best is not None and best['diff'] <= 3:
        return dict(row=row, near=best)
    return None


def register(row, exact):
    source = Path(exact['source'])
    try:
        relative = source.relative_to(DECOMP)
    except ValueError:
        relative = source
    command = [sys.executable, '-B', str(TOOLS / 'register_function.py'),
               '--address', row['address'], '--size', str(row['size']),
               '--symbol', row['symbol'], '--source', str(relative).replace('\\', '/'),
               '--compiler', exact['compiler'], '--opt=' + exact['opt']]
    for flag in FLAGS:
        command.append('--flag=' + flag)
    if exact['trailing']:
        command.append('--flag=' + exact['opt'])
    if exact['gp']:
        command.extend(['--gp', exact['gp']])
    for item in exact['defsyms']:
        command.extend(['--defsym', item])
    result = subprocess.run(command, capture_output=True, text=True, cwd=DECOMP)
    return result.returncode, (result.stdout or '') + (result.stderr or '')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--min-words', type=int, default=0)
    parser.add_argument('--max-words', type=int, default=25)
    parser.add_argument('--limit', type=int, default=0)
    parser.add_argument('--jobs', type=int, default=4)
    parser.add_argument('--kind', action='append', default=[],
                        choices=('triage', 'draft', 'model'))
    parser.add_argument('--pairs', action='store_true',
                        help='also try addr-symbols combined with each other transform')
    parser.add_argument('--apply', action='store_true',
                        help='register exact results through register_function.py')
    args = parser.parse_args()

    kinds = tuple(args.kind) if args.kind else ('triage', 'draft', 'model')
    rows = load_candidates(args.max_words, kinds, args.min_words)
    if args.limit:
        rows = rows[:args.limit]
    print('%d candidates within %d words' % (len(rows), args.max_words), flush=True)
    exacts = []
    nears = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = {pool.submit(check_row, row, args.pairs): row for row in rows}
        for future in concurrent.futures.as_completed(futures):
            row = futures[future]
            try:
                result = future.result()
            except Exception as exc:  # noqa: BLE001
                print('  %s error %s' % (row['address'], str(exc)[:80]), flush=True)
                continue
            if result and result.get('exact'):
                exacts.append(dict(address=row['address'], size=row['size'],
                                   symbol=row['symbol'], words=row['words'],
                                   unit=row['unit'], **result['exact']))
                print('  EXACT %s %s (%d words) via %s'
                      % (row['address'], row['symbol'][:40], row['words'],
                         result['exact']['transform']), flush=True)
            elif result and result.get('near'):
                near = result['near']
                nears.append(dict(address=row['address'], size=row['size'],
                                  symbol=row['symbol'], words=row['words'],
                                  unit=row['unit'], **near))
                print('  NEAR  %s %s (%d words) diff %d via %s'
                      % (row['address'], row['symbol'][:40], row['words'],
                         near['diff'], near['transform']), flush=True)

    registered = []
    if args.apply:
        for item in exacts:
            code, output = register(item, item)
            ok = 'verified' in output and code == 0
            registered.append(dict(item, registered=ok, output=output.strip()))
            print('  %s %s' % ('registered' if ok else 'register failed',
                               item['address']), flush=True)

    previous = []
    if REPORT.is_file():
        try:
            previous = json.loads(REPORT.read_text(encoding='utf-8')).get('found', [])
        except (OSError, ValueError):
            previous = []
    REPORT.write_text(json.dumps(dict(candidates=len(rows), found=exacts,
                                      near=nears, registered=registered,
                                      previous=previous), indent=1) + '\n',
                      encoding='utf-8')
    print('%d exact, %d registered; report %s'
          % (len(exacts), sum(1 for item in registered if item['registered']), REPORT))


if __name__ == '__main__':
    main()
