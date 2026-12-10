"""Climb: exhaustive steepest-descent over single-line moves (big functions).

shuffle.py samples a few hundred rewrites per step and only moves statements
inside one straight run.  On big functions most of the remaining error is
statement order *across* blocks, and the sample rarely contains the one move
that helps.  This tool (generalised from the big-10 thread's hc.py, which took
draw_tag_make 0x133960 from ~300 aligned edits to byte-identical) tries every
move of every line of a region to every other position, builds them all in
parallel, takes the best, and repeats until nothing improves.

    python -B tools/climb.py DIR                     # whole function body
    python -B tools/climb.py DIR --mark-a 'for (i' --mark-b 'return'
    python -B tools/climb.py DIR --lines 120 180     # 1-based source lines
    python -B tools/climb.py DIR --range 0x134100 0x134400   # score this retail range
    python -B tools/climb.py DIR --max-dist 20 --jobs 12 --minutes 60 --write

Score: aligned edits (difflib over words with branch fields masked; registers
count), restricted to --range when given, ties broken by the whole function.
Moves are line moves, not syntax-aware: a move across a brace changes the
program, and that is allowed (retail decides).  A candidate that does not
compile is dropped.

Output: build/climb/<addr>/best.cpp and log.txt; --write also updates the
draft source in place (the original is kept as <name>.pre-climb).
Cost: n lines x d positions builds per step; give a region or --max-dist for
functions over ~80 lines.
"""

from __future__ import annotations

import argparse
import difflib
import hashlib
import json
import queue
import re
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
OUT = DECOMP / 'build' / 'climb'
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
import shuffle  # noqa: E402

INF = 10 ** 9


def words(blob):
    return [int.from_bytes(blob[i:i + 4], 'little') for i in range(0, len(blob) - 3, 4)]


def edits(result, function, lo=None, hi=None):
    """(edits inside [lo, hi) retail addresses, edits overall)."""
    address = int(function['address'])
    expected = words(wb.retail_code(address, result['expected_size']))
    actual = words(shuffle.full_candidate(result, function))
    matcher = difflib.SequenceMatcher(None, [shuffle.align_key(w) for w in expected],
                                      [shuffle.align_key(w) for w in actual], autojunk=False)
    total = in_range = 0
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == 'equal':
            bad = [k for k in range(i2 - i1) if expected[i1 + k] != actual[j1 + k]]
            total += len(bad)
            if lo is not None:
                in_range += sum(1 for k in bad if lo <= address + 4 * (i1 + k) < hi)
            continue
        cost = max(i2 - i1, j2 - j1)
        total += cost
        if lo is not None and lo <= address + 4 * i1 < hi:
            in_range += cost
    return (in_range if lo is not None else total), total


class Scorer:
    def __init__(self, target, work, jobs, lo=None, hi=None):
        self.target, self.work, self.lo, self.hi = target, Path(work), lo, hi
        self.slots = queue.Queue()
        for index in range(jobs):
            self.slots.put(index)
        self.cache, self.lock = {}, threading.Lock()
        self.builds = 0

    def __call__(self, text):
        key = hashlib.sha1(text.encode('utf-8')).hexdigest()
        with self.lock:
            if key in self.cache:
                return self.cache[key]
        slot = self.slots.get()
        try:
            folder = self.work / ('slot%d' % slot)
            folder.mkdir(parents=True, exist_ok=True)
            source = folder / self.target.source.name
            for attempt in range(5):
                try:
                    source.write_text(text, encoding='utf-8')
                    break
                except PermissionError:
                    time.sleep(0.5 * (attempt + 1))
            else:
                return (INF, INF)
            try:
                result = wb.build_score(source, self.target.function, self.target.config,
                                        work=folder)
                score = (INF, INF) if result.get('error') else \
                    edits(result, self.target.function, self.lo, self.hi)
            except Exception:  # noqa: BLE001
                score = (INF, INF)
        finally:
            self.slots.put(slot)
        with self.lock:
            self.cache[key] = score
            self.builds += 1
        return score


def function_body(lines, name):
    """(first, last) 0-based line indexes strictly inside the function's braces."""
    header = None
    for index, line in enumerate(lines):
        if re.search(r'\b%s\s*\(' % re.escape(name), line) and not line.startswith((' ', '\t')) \
                and not line.rstrip().endswith(';'):
            header = index
    if header is None:
        raise SystemExit('function %s not found in the source; give --lines or --mark-a/b' % name)
    depth, start = 0, None
    for index in range(header, len(lines)):
        for char in lines[index]:
            if char == '{':
                depth += 1
                if start is None:
                    start = index + 1
            elif char == '}':
                depth -= 1
                if depth == 0 and start is not None:
                    return start, index
    raise SystemExit('unbalanced braces in %s' % name)


def movable(line):
    text = line.strip()
    return bool(text) and not text.startswith(('//', '/*', '#'))


def candidates(lines, first, last, max_dist):
    seen = set()
    for i in range(first, last):
        if not movable(lines[i]):
            continue
        for j in range(first, last + 1):
            if j in (i, i + 1) or (max_dist and abs(j - i) > max_dist):
                continue
            moved = lines[:]
            line = moved.pop(i)
            moved.insert(j if j < i else j - 1, line)
            text = '\n'.join(moved)
            if text not in seen:
                seen.add(text)
                yield 'line %d -> before %d' % (i + 1, j + 1), text


def climb(target, region=None, lo=None, hi=None, max_dist=0, jobs=8, minutes=60.0,
          out=None, log=print):
    out = Path(out or OUT / ('%x' % target.address))
    out.mkdir(parents=True, exist_ok=True)
    scorer = Scorer(target, out / 'work', jobs, lo, hi)
    text = target.text
    lines = text.split('\n')
    if region is None:
        first, last = function_body(lines, target.function['name'].split('::')[-1])
    else:
        first, last = region
    if not max_dist and last - first > 80:
        max_dist = 20
    base_total = scorer(text)[1]

    def keyed(score):
        # in a retail range, a move must not buy range edits with whole-function ones
        if lo is None or score[0] >= INF:
            return score
        return (score[0] + max(0, score[1] - base_total), score[1])

    best = keyed(scorer(text))
    start = best
    log('base %s, region lines %d-%d (%d lines), max-dist %s' % (
        best, first + 1, last, last - first, max_dist or 'none'))
    if best[0] >= INF:
        return {'address': hex(target.address), 'error': 'base does not build'}
    started = time.time()
    trail = []
    while best[0] > 0 and time.time() - started < minutes * 60:
        pool_items = list(candidates(lines, first, last, max_dist))
        with ThreadPoolExecutor(jobs) as pool:
            scores = list(pool.map(lambda item: keyed(scorer(item[1])), pool_items))
        pick = min(range(len(scores)), key=lambda k: scores[k]) if scores else None
        if pick is None or scores[pick] >= best:
            log('no improving move among %d (%.0fs)' % (len(pool_items), time.time() - started))
            break
        best = scores[pick]
        text = pool_items[pick][1]
        lines = text.split('\n')
        trail.append(pool_items[pick][0])
        log('step %d: %s -> %s (%d candidates, %.0fs)' % (
            len(trail), pool_items[pick][0], best, len(pool_items), time.time() - started))
        (out / target.source.name).write_text(text, encoding='utf-8')
    (out / 'best.cpp').write_text(text, encoding='utf-8')
    result = {'address': hex(target.address), 'name': target.label, 'start': start,
              'best': best, 'matched': best[1] == 0, 'steps': trail, 'builds': scorer.builds,
              'seconds': round(time.time() - started), 'best_source': str(out / 'best.cpp')}
    (out / 'result.json').write_text(json.dumps(result, indent=1) + '\n', encoding='utf-8')
    return result


def climb_regions(target, args):
    """Fix a big function piece by piece: each region is the draft code of N
    consecutive original source lines, scored on its own retail range."""
    import skeleton
    folder = OUT / ('%x' % target.address) / 'regions'
    folder.mkdir(parents=True, exist_ok=True)
    original = target.text
    current = folder / target.source.name
    current.write_text(target.text, encoding='utf-8')
    target.source = current
    whole = Scorer(target, folder / 'whole', 1)
    start = best = whole(target.text)
    print('start %s' % (best,), flush=True)
    started = time.time()
    done = set()
    while time.time() - started < args.minutes * 60 and best[1] > 0:
        parts = [r for r in skeleton.regions(target, args.regions) if r[4] and r[:2] not in done]
        if not parts:
            break
        lo, hi, first, last, bad = max(parts, key=lambda r: r[4])
        done.add((lo, hi))
        lines = target.text.split('\n')
        body = function_body(lines, target.function['name'].split('::')[-1])
        region = (max(body[0], first - 1 - args.pad), min(body[1], last + args.pad))
        print('region 0x%x-0x%x (%d wrong words), draft lines %d-%d' % (
            lo, hi, bad, region[0] + 1, region[1]), flush=True)
        left = args.minutes * 60 - (time.time() - started)
        result = climb(target, region, lo, hi, args.max_dist, args.jobs,
                       min(left / 60, max(5.0, args.minutes / 4)),
                       out=folder / ('%x' % lo), log=lambda m: print('   ', m, flush=True))
        if result.get('best') is None:
            continue
        text = Path(result['best_source']).read_text(encoding='utf-8')
        score = whole(text)
        if score < best:
            best = score
            target.text = text
            current.write_text(text, encoding='utf-8')
            done.clear()          # code moved: regions may need another pass
            print('  whole function now %s' % (best,), flush=True)
    (OUT / ('%x' % target.address) / 'best.cpp').write_text(target.text, encoding='utf-8')
    print(json.dumps({'address': hex(target.address), 'start': start, 'best': best,
                      'best_source': str(OUT / ('%x' % target.address) / 'best.cpp')}))
    if args.write and best < start:
        source = load_target(args.target).source
        backup = source.with_suffix(source.suffix + '.pre-climb')
        if not backup.exists():
            backup.write_text(original, encoding='utf-8')
        source.write_text(target.text, encoding='utf-8')
    return 0 if best[1] == 0 else 1


def load_target(spec):
    spec = Path(spec)
    if spec.is_dir():
        spec = spec / 'build.py'
    source, config, address = shuffle.load_build_py(spec)
    return shuffle.Target(source, config, address)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('target', help='draft dir or build.py')
    parser.add_argument('--lines', nargs=2, type=int, metavar=('FIRST', 'LAST'))
    parser.add_argument('--mark-a')
    parser.add_argument('--mark-b')
    parser.add_argument('--range', nargs=2, metavar=('LO', 'HI'))
    parser.add_argument('--max-dist', type=int, default=0)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--minutes', type=float, default=60.0)
    parser.add_argument('--write', action='store_true', help='update the draft source in place')
    parser.add_argument('--regions', type=int, default=0, metavar='N',
                        help='climb region by region: N original source lines each (retail '
                             'line table, tools/skeleton.py), worst region first')
    parser.add_argument('--pad', type=int, default=3, help='draft lines added around a region')
    args = parser.parse_args(argv)
    target = load_target(args.target)
    if args.regions:
        return climb_regions(target, args)
    lines = target.text.split('\n')
    region = None
    if args.lines:
        region = (args.lines[0] - 1, args.lines[1])
    elif args.mark_a:
        a = next(i for i, line in enumerate(lines) if args.mark_a in line)
        b = next(i for i, line in enumerate(lines) if i > a and args.mark_b and args.mark_b in line) \
            if args.mark_b else function_body(lines, target.function['name'].split('::')[-1])[1]
        region = (a, b)
    lo = hi = None
    if args.range:
        lo, hi = int(args.range[0], 16), int(args.range[1], 16)
    result = climb(target, region, lo, hi, args.max_dist, args.jobs, args.minutes,
                   log=lambda message: print(message, flush=True))
    print(json.dumps({k: result.get(k) for k in ('address', 'name', 'start', 'best', 'matched',
                                                  'builds', 'seconds', 'best_source', 'error')}))
    if args.write and result.get('best') and result['best'] < result['start']:
        backup = target.source.with_suffix(target.source.suffix + '.pre-climb')
        if not backup.exists():
            backup.write_text(target.text, encoding='utf-8')
        target.source.write_text(Path(result['best_source']).read_text(encoding='utf-8'),
                                 encoding='utf-8')
        print('wrote %s (original kept as %s)' % (target.source, backup.name))
    return 0 if result.get('matched') else 1


if __name__ == '__main__':
    raise SystemExit(main())
