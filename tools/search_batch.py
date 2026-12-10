#!/usr/bin/env python3
"""search_batch.py -- batch source-shape search with a top-K archive.

This is the batch companion to auto_match.py.  It runs the same beam search
over one or more retail ranges, but:

  * uses ONE pinned toolchain/optimisation per candidate instead of trying
    -O2 and 3.0 on every state, so a 1,000-build budget buys 1,000 distinct
    sources rather than ~330;
  * keeps a persistent result cache keyed by source hash and flags, so a
    re-run only compiles new candidates;
  * archives the best K candidates per function (not just the winner), with
    the differing-word count and the applied operations, for hand review;
  * accepts a slot file that enumerates function-specific shape alternatives
    (pointer spelling, declaration order, assignment form, ...) as the base
    generation, so the budget is spent on meaningful variants.

It never edits decomp/src, the manifest or SLES_529.50.  An exact candidate
still goes through register_function.py and the normal gate.

Usage
-----
    python decomp/tools/search_batch.py --address 0x3854a0 \
        --seed 0x3854a0=decomp/build/tmp/ebl1_src.cpp \
        --defsym entry__14classSCR_BLOODFP15SCR_BLOOD_ENTRYUc=0x384f10 \
        --slots 0x3854a0=ebl_slots.json --budget 1000 --jobs 8

Slot file format
----------------
    {
      "slots": [
        {"find": "exact text", "choices": ["...", "..."],
         "regex": false},
        ...
      ],
      "base_limit": 512
    }

`find` is a literal (or a regular expression when `regex` is true) and the
Cartesian product of all choices is evaluated as the base generation.
"""

from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import itertools
import json
import re
import subprocess
import sys
import time
from dataclasses import dataclass
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

import auto_match as am  # noqa: E402
import match_lab as ml  # noqa: E402
import remaining as rem  # noqa: E402
from build_function import build  # noqa: E402
from match import Elf  # noqa: E402

ELF_PATH = DECOMP.parent / 'SLES_529.50'
FLAGS = ('-Cpp_exceptions=off', '-sdatathreshold=0', '-opt', 'full')
BAD = 10 ** 9


@dataclass
class Target:
    address: int
    size: int
    symbol: str
    unit: str
    seed: Path | None = None
    defsyms: tuple = ()
    slots: Path | None = None


def key_for(address: int, src: str, toolchain: str, opt: str,
            gp: str | None, defsyms) -> str:
    h = hashlib.sha1()
    h.update(('full-symbol-v2|%08x|%s|%s|%s|%s|%s' % (
        address, src, toolchain, opt, gp, ','.join(defsyms))).encode('utf-8'))
    return h.hexdigest()[:20]


def jsonable(result: dict) -> dict:
    out = dict(result)
    attempt = out.get('attempt')
    if attempt:
        out['attempt'] = [str(attempt[0]), attempt[1], attempt[2]]
    if 'defsyms' in out:
        out['defsyms'] = list(out['defsyms'])
    return out


def safe(name: str) -> str:
    return re.sub(r'[^A-Za-z0-9_.-]+', '_', name)[:96]


def resolve_targets(values: list[str], size_override: int | None):
    ranges = rem.load_ranges()
    symbols = rem.load_symbols()
    out = []
    for value in values:
        item = rem.find_range(value, ranges, symbols)
        if item is None:
            raise SystemExit('target not found: %s' % value)
        out.append(Target(
            address=item['address'],
            size=size_override or item['size'],
            symbol=rem.symbol_for(item['address'], item['names'], symbols),
            unit=item['unit'],
        ))
    return out


def auto_seed(address: int) -> Path | None:
    tag = '%08x' % address
    patterns = [
        DECOMP / 'build' / 'auto-match' / (tag + '_*') / 'winner.cpp',
        DECOMP / 'build' / 'auto-match' / (tag + '_*') / 'best.cpp',
        DECOMP / 'build' / 'scaffold' / ('*' + tag + '*') / 'starter.cpp',
    ]
    for pattern in patterns:
        matches = sorted(pattern.parent.glob(pattern.name))
        if matches:
            return matches[0]
    return None


def auto_defsyms(address: int) -> tuple:
    tag = '%08x' % address
    values = []
    for pattern in [
            DECOMP / 'build' / 'auto-match' / (tag + '_*') / 'best.txt',
            DECOMP / 'build' / 'scaffold' / ('*' + tag + '*') / 'register.txt',
            DECOMP / 'build' / 'scaffold' / ('*' + tag + '*') / 'defsyms.txt']:
        for path in sorted(pattern.parent.glob(pattern.name)):
            for line in path.read_text(encoding='utf-8',
                                      errors='replace').splitlines():
                match = re.search(r'--defsym\s+(\S+)', line)
                if match:
                    values.append(match.group(1))
                elif re.match(r'^\s*[A-Za-z_]\w*=0x[0-9a-fA-F]+\s*$', line):
                    values.append(line.strip())
    seen = set()
    out = []
    for value in values:
        name = value.split('=', 1)[0]
        if name not in seen:
            seen.add(name)
            out.append(value)
    return tuple(out)


def load_slots(path: Path):
    data = json.loads(Path(path).read_text(encoding='utf-8'))
    slots = data.get('slots', [])
    limit = int(data.get('base_limit', 512))
    return slots, limit


def apply_slots(src: str, slots) -> list[tuple[str, tuple]]:
    """Cartesian product of the slot alternatives."""
    choices = []
    for slot in slots:
        find = slot['find']
        opts = slot.get('choices') or [find]
        optional = bool(slot.get('optional'))
        pattern = re.compile(find) if slot.get('regex') else find
        choices.append([(pattern, opt, optional, choice) for choice, opt in enumerate(opts)])
    out = []
    for combo in itertools.product(*choices):
        text = src
        ops = []
        ok = True
        for index, (find, opt, optional, choice) in enumerate(combo):
            if hasattr(find, 'sub'):
                new = find.sub(lambda _m, o=opt: o, text)
            else:
                if find not in text:
                    if optional:
                        continue
                    ok = False
                    break
                new = text.replace(find, opt)
            text = new
            ops.append('slot%d=%d' % (index, choice))
        if ok:
            out.append((text, tuple(ops)))
    return out


STATEMENT_RE = re.compile(
    r'^[ \t]*(?:[A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*|'
    r'\s*\[[^\]]*\])*\s*=[^;]+;|'
    r'[A-Za-z_]\w*\s*\([^;]*\)\s*;)[ \t]*$')


def statement_variants(state: am.State) -> list[am.State]:
    """Swap every pair of adjacent simple statements in the source."""
    src = state.src
    applied = set(state.ops)
    lines = src.splitlines(keepends=True)
    spots = [i for i, line in enumerate(lines)
             if STATEMENT_RE.match(line.rstrip('\r\n'))]
    out = []
    for pos in range(len(spots) - 1):
        for gap in (1, 2):
            if pos + gap >= len(spots):
                continue
            first, second = spots[pos], spots[pos + gap]
            if second != first + gap:
                continue
            label = 'swap-stmt:%d+%d' % (pos, gap)
            if label in applied:
                continue
            swapped = list(lines)
            swapped[first], swapped[second] = swapped[second], swapped[first]
            out.append(am.State(''.join(swapped), state.ops + (label,),
                                state.extra_defs))
    return out


class Searcher:
    def __init__(self, target: Target, args, work: Path, cache: dict):
        self.target = target
        self.args = args
        self.work = work
        self.cache = cache
        self.retail = Elf(str(ELF_PATH))
        self.retail_sha256 = self.retail.sha256
        self.toolchain = (DECOMP / 'build' / 'toolchains' / args.toolchain
                          / 'mwccps2.exe')
        self.attempts = [(self.toolchain, args.opt, args.gp)]
        self.matcher = am.Matcher(
            {'address': '0x%08x' % target.address,
             'size': target.size,
             'symbol': target.symbol,
             'unit': target.unit},
            self.attempts, self.retail, work, list(target.defsyms),
            args.jobs, args.budget, extra_flags=args.flag)
        self.seen = set()
        self.archive = {}
        self.builds = 0
        self.hits = 0

    def cache_key(self, src: str, extra_defs) -> str:
        definitions = am.merge_defs(self.target.defsyms, extra_defs)
        target = f'{self.target.symbol}:{self.target.size}:{self.retail_sha256}'
        return key_for(self.target.address, src, self.args.toolchain,
                       self.args.opt, self.args.gp, (*definitions, target, *self.args.flag))

    def evaluate_many(self, states: list[am.State]) -> list[am.State]:
        pending = []
        for state in states:
            ck = self.cache_key(state.src, state.extra_defs)
            if ck in self.cache:
                state.result = dict(self.cache[ck])
                self.hits += 1
            else:
                pending.append((ck, state))
        if pending and self.matcher.builds < self.args.budget:
            room = self.args.budget - self.matcher.builds
            pending = pending[:max(room, 0)]
            results = self.matcher.evaluate_many([s for _, s in pending])
            for (ck, _), state in zip(pending, results):
                if state.result is not None:
                    if 'code_sha' not in state.result:
                        state.result['code_sha'] = self.code_sha(state)
                    self.cache[ck] = jsonable(state.result)
            self.builds = self.matcher.builds
        return states

    def code_sha(self, state: am.State):
        path = self.work / state.key / 'candidate.elf'
        if not path.exists():
            return None
        try:
            candidate = Elf(str(path))
            address, size = candidate.function(self.target.symbol)
            if address != self.target.address:
                return None
            return hashlib.sha1(
                candidate.code(address, size)).hexdigest()[:16]
        except Exception:  # noqa: BLE001
            return None

    def run(self, seed_src: str, slots, base_limit: int):
        start = time.monotonic()
        base_states = [am.State(seed_src)]
        if slots:
            expanded = apply_slots(seed_src, slots)
            if expanded:
                base_states = [am.State(text, ops)
                               for text, ops in expanded[:base_limit]]
        base_states = self.evaluate_many(base_states)
        for state in base_states:
            if state.result is not None:
                self.archive[state.key] = state
                self.seen.add(state.key)
        pool = sorted([s for s in base_states if s.result],
                      key=lambda s: (s.result['diff'], len(s.ops)))
        beam = pool[:self.args.beam]
        best = beam[0] if beam else None

        for generation in range(1, self.args.max_generations + 1):
            if best is None or best.result.get('ok'):
                break
            if self.matcher.builds >= self.args.budget:
                break
            if (self.args.max_seconds and
                    time.monotonic() - start > self.args.max_seconds):
                break
            candidates = []
            for state in beam:
                expanded = (am.extra_variants(state)
                            + statement_variants(state))
                for name, _ in ml.TRANSFORMS:
                    if name in state.ops:
                        continue
                    try:
                        text, extra = ml.apply_transforms(state.src, [name])
                    except Exception:  # noqa: BLE001
                        continue
                    if text != state.src:
                        expanded.append(am.State(
                            text, state.ops + (name,), tuple(extra)))
                for candidate in expanded:
                    if candidate.key in self.seen:
                        continue
                    self.seen.add(candidate.key)
                    candidates.append(candidate)
            remaining = self.args.budget - self.matcher.builds
            candidates = candidates[:max(remaining, 0)]
            if not candidates:
                break
            evaluated = self.evaluate_many(candidates)
            for state in evaluated:
                if state.result is not None:
                    self.archive[state.key] = state
            pool = sorted([s for s in evaluated if s.result],
                          key=lambda s: (s.result['diff'], len(s.ops)))
            if pool:
                if best is None or pool[0].result['diff'] < best.result['diff']:
                    best = pool[0]
                elif pool[0].result['diff'] == best.result['diff'] and \
                        len(pool[0].ops) < len(best.ops):
                    best = pool[0]
                beam = pool[:self.args.beam]
            print('  gen %-3d builds %4d/%d hits %4d best %s  [%s]' % (
                generation, self.matcher.builds, self.args.budget,
                self.hits, best.result['diff'] if best else '?',
                ' '.join(best.ops) if best else '(base)'), flush=True)
            if best is not None and best.result.get('ok'):
                break

        ordered = sorted(self.archive.values(),
                         key=lambda s: (s.result['diff'], len(s.ops)))
        return ordered, best, time.monotonic() - start


def write_bundle(folder: Path, target: Target, ordered, args) -> dict:
    folder.mkdir(parents=True, exist_ok=True)
    distinct = []
    seen_codes = set()
    for state in ordered:
        code = (state.result or {}).get('code_sha')
        if code:
            if code in seen_codes:
                continue
            seen_codes.add(code)
        distinct.append(state)
    top = distinct[:args.top]
    rows = []
    for index, state in enumerate(top, 1):
        (folder / ('top%d.cpp' % index)).write_text(state.src, encoding='utf-8')
        result = state.result or {}
        attempt = result.get('attempt') or (str(args.toolchain), args.opt, args.gp)
        meta = [
            'address: 0x%08x' % target.address,
            'symbol: %s' % target.symbol,
            'size: %d' % target.size,
            'rank: %d' % index,
            'diff: %s' % result.get('diff'),
            'exact: %s' % bool(result.get('ok')),
            'code_sha: %s' % result.get('code_sha'),
            'ops: %s' % (' '.join(state.ops) or '(base)'),
            'toolchain: %s' % Path(str(attempt[0])).parent.name,
            'opt: %s' % attempt[1],
            'gp: %s' % attempt[2],
            'extra compiler flags: %r' % args.flag,
            'defsyms:',
        ]
        for value in target.defsyms:
            meta.append('  %s' % value)
        (folder / ('top%d.txt' % index)).write_text(
            '\n'.join(meta) + '\n', encoding='utf-8')
        rows.append({
            'rank': index,
            'diff': result.get('diff'),
            'exact': bool(result.get('ok')),
            'code_sha': result.get('code_sha'),
            'ops': list(state.ops),
            'source': 'top%d.cpp' % index,
        })
    summary = {
        'address': '0x%08x' % target.address,
        'symbol': target.symbol,
        'size': target.size,
        'unit': target.unit,
        'seed': str(target.seed) if target.seed else None,
        'toolchain': args.toolchain,
        'opt': args.opt,
        'flags': args.flag,
        'gp': args.gp,
        'top': rows,
    }
    (folder / 'results.json').write_text(
        json.dumps(summary, indent=1) + '\n', encoding='utf-8')
    return summary


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description='Batch source-shape search with a top-K archive.')
    parser.add_argument('--address', action='append', default=[],
                        help='retail address or symbol substring (repeatable)')
    parser.add_argument('--targets-file', type=Path,
                        help='one address/symbol per line')
    parser.add_argument('--seed', action='append', default=[],
                        metavar='ADDR=PATH')
    parser.add_argument('--slots', action='append', default=[],
                        metavar='ADDR=PATH')
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--defsym-file', action='append', type=Path,
                        default=[])
    parser.add_argument('--size', type=int, default=0)
    parser.add_argument('--budget', type=int, default=1000)
    parser.add_argument('--beam', type=int, default=6)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--top', type=int, default=5)
    parser.add_argument('--max-generations', type=int, default=40)
    parser.add_argument('--max-seconds', type=float, default=0)
    parser.add_argument('--toolchain', default='3.0b38-030307')
    parser.add_argument('--opt', default='-O3')
    parser.add_argument('--flag', action='append', default=[],
                        help='additional compiler argument, repeatable')
    parser.add_argument('--gp', default=None)
    parser.add_argument('--out', type=Path, default=None)
    parser.add_argument('--cache', type=Path, default=None)
    parser.add_argument('--no-cache', action='store_true')
    args = parser.parse_args(argv)

    values = list(args.address)
    if args.targets_file:
        values += [line.strip() for line in
                   args.targets_file.read_text(encoding='utf-8').splitlines()
                   if line.strip() and not line.strip().startswith('#')]
    if not values:
        raise SystemExit('no targets: use --address or --targets-file')

    seeds = {}
    slots_map = {}
    for value in args.seed:
        addr, path = value.split('=', 1)
        seeds[int(addr, 0)] = Path(path)
    for value in args.slots:
        addr, path = value.split('=', 1)
        slots_map[int(addr, 0)] = Path(path)

    targets = resolve_targets(values, args.size or None)
    defsyms = list(args.defsym)
    for path in args.defsym_file:
        defsyms += [line.strip() for line in
                    path.read_text(encoding='utf-8').splitlines()
                    if line.strip() and not line.strip().startswith('#')]

    timestamp = time.strftime('%Y%m%d-%H%M%S')
    out_root = (args.out if args.out else
                DECOMP / 'build' / 'search-batch' / timestamp)
    out_root.mkdir(parents=True, exist_ok=True)
    cache_path = (args.cache if args.cache else
                  DECOMP / 'build' / 'search-batch' / 'cache.json')
    cache = {}
    if not args.no_cache and cache_path.exists():
        try:
            cache = json.loads(cache_path.read_text(encoding='utf-8'))
        except Exception:  # noqa: BLE001
            cache = {}

    summary = {'run': timestamp, 'targets': [], 'cache': str(cache_path)}
    for target in targets:
        target.seed = seeds.get(target.address) or auto_seed(target.address)
        target.slots = slots_map.get(target.address)
        target.defsyms = tuple(defsyms) + auto_defsyms(target.address)
        seen = set()
        deduped = []
        for value in target.defsyms:
            name = value.split('=', 1)[0]
            if name not in seen:
                seen.add(name)
                deduped.append(value)
        target.defsyms = tuple(deduped)

        print('=== 0x%08x %s (%d B) seed=%s' % (
            target.address, target.symbol, target.size, target.seed))
        if target.seed is None or not target.seed.exists():
            print('  no seed; skipped')
            summary['targets'].append({
                'address': '0x%08x' % target.address,
                'symbol': target.symbol,
                'status': 'no-seed',
            })
            continue
        seed_src = target.seed.read_text(encoding='utf-8')
        slots = []
        base_limit = 512
        if target.slots and target.slots.exists():
            slots, base_limit = load_slots(target.slots)
            print('  slots: %d, base limit %d' % (len(slots), base_limit))
        folder = out_root / ('%08x_%s' % (
            target.address, safe(target.symbol)))
        folder.mkdir(parents=True, exist_ok=True)
        (folder / 'seed.cpp').write_text(seed_src, encoding='utf-8')
        searcher = Searcher(target, args, folder, cache)
        ordered, best, seconds = searcher.run(seed_src, slots, base_limit)
        result = write_bundle(folder, target, ordered, args)
        result.update({
            'status': 'exact' if best and best.result.get('ok') else 'best',
            'best_diff': best.result['diff'] if best else None,
            'builds': searcher.matcher.builds,
            'cache_hits': searcher.hits,
            'seconds': round(seconds, 1),
        })
        summary['targets'].append(result)
        print('  -> %s diff %s, %d builds, %.1fs, bundle %s' % (
            result['status'], result.get('best_diff'), result['builds'],
            result['seconds'], folder), flush=True)

    (out_root / 'run.json').write_text(
        json.dumps(summary, indent=1) + '\n', encoding='utf-8')
    if not args.no_cache:
        cache_path.parent.mkdir(parents=True, exist_ok=True)
        cache_path.write_text(json.dumps(cache) + '\n', encoding='utf-8')
    print('run summary: %s' % (out_root / 'run.json'))
    return 0 if all(t.get('status') == 'exact'
                    for t in summary['targets']) else 1


if __name__ == '__main__':
    sys.exit(main())
