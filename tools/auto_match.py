#!/usr/bin/env python3
"""auto_match.py -- iterative source-shape search for a byte-exact function.

This is the iterative companion to match_lab.py.  match_lab evaluates every
subset of its transforms once; this tool keeps a beam of the best sources and
repeatedly applies one more transform, so combinations deeper than two can be
found without enumerating the full powerset.

It is deliberately advisory.  When the differing-word count reaches zero it
stops, writes the winning source under decomp/build/auto-match/ and prints the
verification/registration command.  It never edits decomp/src, the manifest or
SLES_529.50 -- the candidate still has to be checked and registered by hand.

Usage
-----
    python decomp/tools/auto_match.py --address 0x3b3e10 --source draft.cpp
    python decomp/tools/auto_match.py --address 0x3b6b50 --source draft.cpp \
        --defsym DAT_0055fd00=0x55fd00 --defsym open=0x3afb80

Options
-------
    --address ADDR|SYMBOL   target (symbol substrings are accepted)
    --source PATH           seed C/C++ translation unit
    --defsym NAME=VALUE     linker symbol (repeatable)
    --defsym-file PATH      one NAME=0xADDR per line
    --register-template P   parse --defsym lines from a scaffold register file
    --jobs N                parallel builds (default 8)
    --beam N                states kept per generation (default 4)
    --budget N              total builds before stopping (default 400)
    --max-generations N     hard generation cap (default 16)
    --patience N            stop after N generations without improvement (5)
    --gp 0x...              pin _gp (for gp-relative units)
    --toolchain DIR         compiler directory (default 3.0b38-030307)
    --opt -O3               optimisation (default -O3)
    --full-attempts         also try 3.0/-O3, 2.4/-O3 and 3.0b38/-O3/-O4
    --out DIR               output directory

Transforms come from match_lab.py plus the auto-match extras: nops before or
after individual calls, a duplicated final return, declaration swaps, split
initialisers and |= / = x | y toggles.  Every candidate is compiled with the
manifest flags (-Cpp_exceptions=off -sdatathreshold=0 -opt full).
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import subprocess
import sys
import concurrent.futures
from dataclasses import dataclass, field
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

import match_lab as ml  # noqa: E402
import remaining as rem  # noqa: E402
from build_function import build  # noqa: E402
from match import Elf  # noqa: E402

ELF_PATH = DECOMP.parent / 'SLES_529.50'
LINKER = ml.LINKER
FLAGS = ('-Cpp_exceptions=off', '-sdatathreshold=0', '-opt', 'full')
BAD = 10 ** 9

CALL_RE = re.compile(
    r'(?P<indent>^[ \t]*)'
    r'(?P<call>(?:retail_)?(?:salvo_check_work_open__|motion_no_get__|Pr_|'
    r'gain_career__|into_flame_count_check__|fashion_salvo_check_core__|'
    r'standard_damage_salvo_check__|free__|malloc__|memset|memcpy)'
    r'\w*\s*\([^;]*\));',
    re.DOTALL | re.MULTILINE)

DECL_RE = re.compile(
    r'^[ \t]*(?:(?:unsigned|signed)\s+)?'
    r'(?:char|short|int|long|float|double|bool|[A-Za-z_]\w*)'
    r'\s+(?:\*\s*)*[A-Za-z_]\w*\s*(?:=[^;]*)?;[ \t]*$')

SPLIT_RE = re.compile(
    r'^(?P<indent>[ \t]*)(?P<type>[A-Za-z_][\w:<> ]*?)\s+'
    r'(?P<name>\*?\s*[A-Za-z_]\w*)\s*=\s*(?P<init>[^;]+);[ \t]*$',
    re.MULTILINE)

LVALUE = (r'[A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*|'
          r'\s*\[[^\]]*\])*')


@dataclass
class State:
    src: str
    ops: tuple = ()
    extra_defs: tuple = ()
    result: dict | None = None
    key: str = ''

    def __post_init__(self):
        if not self.key:
            self.key = hashlib.sha1(self.src.encode('utf-8')).hexdigest()[:16]


# --------------------------------------------------------- extra transforms

def _insert_after(text: str, index: int, indent: str) -> str:
    return text[:index] + '\n' + indent + 'asm("nop");' + text[index:]


def _insert_before_line(text: str, index: int, indent: str) -> str:
    start = text.rfind('\n', 0, index) + 1
    return text[:start] + indent + 'asm("nop");\n' + text[start:]


def extra_variants(state: State) -> list[State]:
    src = state.src
    applied = set(state.ops)
    out = []

    calls = list(CALL_RE.finditer(src))
    for index, match in enumerate(calls):
        label = 'nop-after-call:%d' % index
        if label not in applied:
            text = _insert_after(src, match.end(), match.group('indent'))
            out.append(State(text, state.ops + (label,), state.extra_defs))
        label = 'nop-before-call:%d' % index
        if label not in applied:
            text = _insert_before_line(src, match.start(),
                                       match.group('indent'))
            out.append(State(text, state.ops + (label,), state.extra_defs))

    if 'dup-return' not in applied:
        index = src.rfind('\n}')
        if index > 0 and 'return 0;' not in src[index - 24:index]:
            out.append(State(src[:index] + '\n    return 0;' + src[index:],
                             state.ops + ('dup-return',), state.extra_defs))

    if_matches = list(re.finditer(r'\bif\s*\([^)]*\)\s*\{', src))
    for index, match in enumerate(if_matches):
        label = 'inner-return:%d' % index
        if label in applied:
            continue
        brace = src.find('{', match.start())
        end = ml.find_block_end(src, brace)
        if end < 0:
            continue
        line_start = src.rfind('\n', 0, end) + 1
        indent = src[line_start:end]
        body_tail = src[line_start:end].rstrip()
        if body_tail.endswith('return 0;') or body_tail.endswith('return;'):
            continue
        text = (src[:line_start] + indent + '    return 0;\n'
                + src[line_start:])
        out.append(State(text, state.ops + (label,), state.extra_defs))

    lines = src.splitlines(keepends=True)
    decls = [i for i, line in enumerate(lines)
             if DECL_RE.match(line.rstrip('\r\n'))]
    for pos in range(len(decls) - 1):
        first, second = decls[pos], decls[pos + 1]
        if second != first + 1:
            continue
        label = 'swap-decls:%d' % pos
        if label in applied:
            continue
        swapped = list(lines)
        swapped[first], swapped[second] = swapped[second], swapped[first]
        out.append(State(''.join(swapped), state.ops + (label,),
                         state.extra_defs))

    for index, match in enumerate(SPLIT_RE.finditer(src)):
        label = 'split-init:%d' % index
        if label in applied:
            continue
        indent = match.group('indent')
        type_name = match.group('type').strip()
        name = match.group('name').strip()
        init = match.group('init').strip()
        replacement = ('%s%s %s;\n%s%s = %s;' % (
            indent, type_name, name, indent, name, init))
        out.append(State(src[:match.start()] + replacement + src[match.end():],
                         state.ops + (label,), state.extra_defs))

    compound = re.compile(
        r'(?P<lhs>%s)\s*=\s*(?P=lhs)\s*\|\s*(?P<rhs>[^;]+);' % LVALUE)
    assigned = re.compile(r'(?P<lhs>%s)\s*\|=\s*(?P<rhs>[^;]+);' % LVALUE)
    for index, match in enumerate(compound.finditer(src)):
        label = 'compound:%d' % index
        if label in applied:
            continue
        text = (src[:match.start()] + '%s |= %s;' % (
            match.group('lhs'), match.group('rhs')) + src[match.end():])
        out.append(State(text, state.ops + (label,), state.extra_defs))
    for index, match in enumerate(assigned.finditer(src)):
        label = 'expand-compound:%d' % index
        if label in applied:
            continue
        lhs = match.group('lhs')
        text = (src[:match.start()] + '%s = %s | %s;' % (
            lhs, lhs, match.group('rhs')) + src[match.end():])
        out.append(State(text, state.ops + (label,), state.extra_defs))
    return out


# ---------------------------------------------------------------- evaluation

def parse_defsyms(args) -> list[str]:
    values = list(args.defsym)
    for path in args.defsym_file:
        values += [line.strip() for line in
                   Path(path).read_text(encoding='utf-8').splitlines()
                   if line.strip() and not line.strip().startswith('#')]
    for path in args.register_template:
        for line in Path(path).read_text(encoding='utf-8').splitlines():
            match = re.search(r'--defsym\s+(\S+)', line)
            if match:
                values.append(match.group(1))
    seen = set()
    out = []
    for value in values:
        name = value.split('=', 1)[0]
        if name in seen:
            continue
        seen.add(name)
        out.append(value)
    return out


def merge_defs(base: list[str], extra: tuple) -> tuple:
    seen = {value.split('=', 1)[0] for value in base}
    out = list(base)
    for value in extra:
        name = value.split('=', 1)[0]
        if name not in seen:
            seen.add(name)
            out.append(value)
    return tuple(out)


class Matcher:
    def __init__(self, entry: dict, attempts, retail: Elf, work: Path,
                 defsyms: list[str], jobs: int, budget: int, extra_flags=()):
        self.entry = entry
        self.address = int(entry['address'], 16)
        self.size = int(entry['size'])
        self.symbol = entry['symbol']
        self.attempts = attempts
        self.retail = retail
        self.work = work
        self.defsyms = defsyms
        self.jobs = jobs
        self.budget = budget
        self.extra_flags = tuple(extra_flags)
        self.builds = 0

    def compare(self, source: Path, work: Path, attempt, defsyms) -> dict:
        toolchain, optim, gp = attempt
        out = work / 'candidate.elf'
        flags = ('-I' + str(DECOMP / 'src'),) + FLAGS + self.extra_flags
        try:
            build(toolchain, LINKER, source, out, hex(self.address),
                  self.symbol, optim, extra_flags=flags,
                  defsyms=defsyms, diagnostics=subprocess.DEVNULL,
                  gp=gp)
            candidate = Elf(str(out))
            address, size = candidate.function(self.symbol)
            if address != self.address:
                raise ValueError('candidate symbol is not at the retail address')
            actual = candidate.code(address, size)
            expected = self.retail.code(self.address, self.size)
        except Exception as exc:  # noqa: BLE001
            return {'ok': False, 'diff': BAD, 'error': str(exc)[:200]}
        if actual == expected:
            return {'ok': True, 'diff': 0}
        diffs = sum(
            1 for i in range(0, max(len(actual), len(expected)), 4)
            if actual[i:i + 4] != expected[i:i + 4])
        return {'ok': False, 'diff': diffs}

    def evaluate(self, state: State) -> State:
        if self.builds >= self.budget:
            return state
        work = self.work / state.key
        work.mkdir(parents=True, exist_ok=True)
        source = work / 'source.cpp'
        source.write_text(state.src, encoding='utf-8')
        defsyms = merge_defs(self.defsyms, state.extra_defs)
        best = None
        for attempt in self.attempts:
            if self.builds >= self.budget:
                break
            self.builds += 1
            result = self.compare(source, work, attempt, defsyms)
            result['attempt'] = attempt
            result['defsyms'] = defsyms
            if best is None or result['diff'] < best['diff'] or result['ok']:
                best = result
            if result['ok']:
                break
        state.result = best
        return state

    def evaluate_many(self, states: list[State]) -> list[State]:
        with concurrent.futures.ThreadPoolExecutor(
                max_workers=self.jobs) as pool:
            return list(pool.map(self.evaluate, states))


# ------------------------------------------------------------------- output

def write_bundle(folder: Path, state: State, address: int, symbol: str,
                 size: int, exact: bool) -> None:
    folder.mkdir(parents=True, exist_ok=True)
    name = 'winner.cpp' if exact else 'best.cpp'
    (folder / name).write_text(state.src, encoding='utf-8')
    result = state.result or {}
    attempt = result.get('attempt') or ('?', '?', None)
    lines = [
        'address: 0x%08x' % address,
        'symbol: %s' % symbol,
        'size: %d' % size,
        'diff: %s' % result.get('diff'),
        'exact: %s' % exact,
        'ops: %s' % (' '.join(state.ops) or '(base)'),
        'toolchain: %s' % attempt[0],
        'opt: %s' % attempt[1],
        'gp: %s' % attempt[2],
        'defsyms:',
    ]
    for value in (result.get('defsyms') or ()):
        lines.append('  %s' % value)
    if result.get('error'):
        lines.append('error: %s' % result['error'])
    (folder / ('winner.txt' if exact else 'best.txt')).write_text(
        '\n'.join(lines) + '\n', encoding='utf-8')


def print_next_steps(state: State, address: int, symbol: str, size: int,
                     source: Path, unit: str) -> None:
    result = state.result or {}
    attempt = result.get('attempt') or ('3.0b38-030307', '-O3', None)
    toolchain_name = Path(attempt[0]).parent.name
    unit_stem = rem.safe_name(Path(unit).stem)
    dest = (Path('decomp/src') / unit_stem
            / ('%08x_%s.cpp' % (address, rem.safe_name(symbol))))
    print()
    print('*** BYTE-EXACT CANDIDATE (not registered) ***')
    print('  source : %s' % source)
    print('  copy to: %s' % dest)
    print('  ops    : %s' % (' '.join(state.ops) or '(base)'))
    print('  flags  : %s %s%s' % (
        toolchain_name, attempt[1],
        ' --gp %s' % attempt[2] if attempt[2] else ''))
    command = ['python', 'decomp/tools/register_function.py',
               '--address', '0x%x' % address, '--size', '%d' % size,
               '--symbol', symbol, '--source', '"%s"' % dest,
               '--flag=-Cpp_exceptions=off', '--flag=-sdatathreshold=0',
               '--flag=-opt', '--flag=full', '--dry-run']
    if attempt[2]:
        command += ['--gp', attempt[2]]
    for value in (result.get('defsyms') or ()):
        command += ['--defsym', value]
    print('  verify : ' + ' '.join(command))
    print('  then rerun the full gate before recording anything.')


# --------------------------------------------------------------------- main

def resolve_entry(target: str, size_override: int | None):
    ranges = rem.load_ranges()
    symbols = rem.load_symbols()
    item = rem.find_range(target, ranges, symbols)
    if item is None:
        raise SystemExit('target not found: %s' % target)
    entry = {
        'address': '0x%08x' % item['address'],
        'size': size_override or item['size'],
        'symbol': rem.symbol_for(item['address'], item['names'], symbols),
        'unit': item['unit'],
    }
    return item, entry


def build_attempts(args):
    toolchain = DECOMP / 'build' / 'toolchains' / args.toolchain / 'mwccps2.exe'
    attempts = [(toolchain, args.opt, args.gp)]
    if args.full_attempts:
        for key in ('3.0', '2.4', '3.0b38'):
            compiler = (DECOMP / 'build' / 'toolchains'
                        / ml.TOOLCHAIN_DIRS[key] / 'mwccps2.exe')
            for optim in ('-O3', '-O4' if key == '3.0b38' else '-O3'):
                attempt = (compiler, optim, args.gp)
                if attempt not in attempts:
                    attempts.append(attempt)
    else:
        for optim in ('-O2',):
            attempt = (toolchain, optim, args.gp)
            if attempt not in attempts:
                attempts.append(attempt)
        alt = (DECOMP / 'build' / 'toolchains' / '3.0-011126'
               / 'mwccps2.exe')
        if alt.exists():
            attempts.append((alt, '-O3', args.gp))
    return attempts


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description='Iterative source-shape search for a byte-exact match.')
    parser.add_argument('--address', required=True,
                        help='retail address (0x...) or symbol substring')
    parser.add_argument('--source', required=True, type=Path,
                        help='seed C/C++ translation unit')
    parser.add_argument('--size', type=int, default=0)
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--defsym-file', action='append', default=[],
                        type=Path)
    parser.add_argument('--register-template', action='append', default=[],
                        type=Path)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--beam', type=int, default=4)
    parser.add_argument('--budget', type=int, default=400)
    parser.add_argument('--max-generations', type=int, default=16)
    parser.add_argument('--patience', type=int, default=5)
    parser.add_argument('--gp', default=None)
    parser.add_argument('--toolchain', default='3.0b38-030307')
    parser.add_argument('--opt', default='-O3')
    parser.add_argument('--full-attempts', action='store_true')
    parser.add_argument('--out', default='')
    args = parser.parse_args(argv)

    item, entry = resolve_entry(args.address, args.size or None)
    address = item['address']
    size = entry['size']
    symbol = entry['symbol']
    print('auto-match 0x%08x %s  (%d bytes, %s)' % (
        address, symbol, size, item['unit']))

    seed = args.source.read_text(encoding='utf-8')
    defsyms = parse_defsyms(args)
    attempts = build_attempts(args)
    print('attempts: %s' % ', '.join(
        '%s %s' % (Path(c).parent.name, o) for c, o, _ in attempts))
    print('defsyms : %d' % len(defsyms))

    out_dir = (Path(args.out) if args.out
               else DECOMP / 'build' / 'auto-match'
               / ('%08x_%s' % (address, rem.safe_name(symbol))))
    out_dir.mkdir(parents=True, exist_ok=True)

    retail = Elf(str(ELF_PATH))
    matcher = Matcher(entry, attempts, retail, out_dir, defsyms,
                      args.jobs, args.budget)

    base = State(seed)
    base = matcher.evaluate(base)
    beam = [base]
    best = base
    stalled = 0
    print('base    : diff %s' % (base.result or {}).get('diff'))

    for generation in range(1, args.max_generations + 1):
        if best.result.get('ok') or matcher.builds >= args.budget:
            break
        if stalled >= args.patience:
            break
        candidates = []
        seen = {base.key}
        for state in beam:
            expanded = extra_variants(state)
            for name, _ in ml.TRANSFORMS:
                if name in state.ops:
                    continue
                try:
                    text, extra = ml.apply_transforms(state.src, [name])
                except Exception:  # noqa: BLE001
                    continue
                if text != state.src:
                    expanded.append(State(text, state.ops + (name,),
                                          tuple(extra)))
            for candidate in expanded:
                if candidate.key in seen:
                    continue
                seen.add(candidate.key)
                candidates.append(candidate)
        limit = max(args.beam * 24, 48)
        candidates = candidates[:limit]
        if not candidates:
            break
        evaluated = matcher.evaluate_many(candidates)
        pool = [state for state in evaluated if state.result]
        pool.sort(key=lambda s: (s.result['diff'], len(s.ops)))
        improved = False
        if pool and pool[0].result['diff'] < best.result['diff']:
            best = pool[0]
            improved = True
        if any(state.result.get('ok') for state in pool):
            best = next(state for state in pool if state.result['ok'])
            improved = True
        beam = pool[:args.beam]
        stalled = 0 if improved else stalled + 1
        label = ' '.join(best.ops) or '(base)'
        print('gen %-3d : %d candidates, %d builds, best diff %s  [%s]' % (
            generation, len(candidates), matcher.builds,
            best.result['diff'], label))
        if best.result.get('ok'):
            break

    exact = bool(best.result and best.result.get('ok'))
    write_bundle(out_dir, best, address, symbol, size, exact)
    print()
    print('finished: %s, builds %d/%d, best diff %s' % (
        'EXACT' if exact else 'no exact match', matcher.builds,
        args.budget, best.result.get('diff')))
    print('bundle  : %s' % out_dir)
    if exact:
        print_next_steps(best, address, symbol, size,
                         out_dir / 'winner.cpp', item['unit'])
        return 0
    return 1


if __name__ == '__main__':
    sys.exit(main())
