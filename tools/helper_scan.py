"""Helper scanner: find functions that need the asm-volatile conversion helpers.

Retail sometimes converts with an inline asm instead of a C cast. In
CodeWarrior 3.0b38 that leaves a fingerprint (TOOLS.md section 6, "field
loaded twice / redundant andi / mtc1 zero"):

  int->float   mtc1 rX,$fN ; nop ; cvt.s.w $fN,$fN      (Vu0IntToFloat)
               the hazard nop and the in-place convert; a C cast converts
               into a fresh register and gets the mtc1 scheduled early
  float->int   cvt.w.s $fN,$fN ; mfc1 rX,$fN            (Vu0FloatToInt)
               in-place convert (a C cast writes a fresh register)
  side effects of an asm volatile in the function (no cross-block load CSE)
               andi 0xffff right after lhu, dsll32/dsra32 16 after lh,
               several `mtc1 zero` in one function

Commands

    python -B tools/helper_scan.py scan [--all] [--min 1]
        rank functions by the fingerprint; unmatched ones by default, --all
        includes matched ones. Also lists the unregistered drafts it finds.
        -> build/helper_scan/scan.md, scan.json
    python -B tools/helper_scan.py validate
        precision/recall of the fingerprint on matched functions, using
        "does the source call Vu0IntToFloat/Vu0FloatToInt" as the truth
    python -B tools/helper_scan.py try DIR [--minutes 4] [--jobs 8]
        on one draft dir (build.py): rewrite `(float)x` -> Vu0IntToFloat(x)
        and `(int)f` -> Vu0FloatToInt(f) (one site at a time, combined by the
        shuffler's hill climb, with the shuffler's other rewrites after), adds
        `#include "include/vu0.h"` when missing -> build/helper_scan/try/<addr>/
    python -B tools/helper_scan.py batch [--max-words 80] [--minutes 3]
        `try` on every unregistered draft whose retail code has the
        int->float or float->int fingerprint

A helper is only allowed where the byte match needs it: the result is a
candidate, not a licence to sprinkle helpers. Never add filler asm.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
OUT = BUILD / 'helper_scan'
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
import shuffle  # noqa: E402

COP1 = 0x11
HELPERS = re.compile(r'\bVu0(IntToFloat|FloatToInt)\s*\(')


def fields(word):
    return {
        'op': word >> 26, 'rs': (word >> 21) & 31, 'rt': (word >> 16) & 31,
        'rd': (word >> 11) & 31, 'sa': (word >> 6) & 31, 'funct': word & 63,
        'imm': word & 0xffff,
    }


def is_mtc1(f):
    return f['op'] == COP1 and f['rs'] == 4 and f['funct'] == 0 and f['sa'] == 0


def is_mfc1(f):
    return f['op'] == COP1 and f['rs'] == 0 and f['funct'] == 0 and f['sa'] == 0


def cvt(f, fmt, funct):
    """(fs, fd) for cvt.* with the given fmt/funct, else None."""
    if f['op'] == COP1 and f['rs'] == fmt and f['funct'] == funct:
        return f['rd'], f['sa']        # fs is bits 11-15, fd bits 6-10
    return None


def fingerprint(code):
    words = [int.from_bytes(code[i:i + 4], 'little') for i in range(0, len(code) - 3, 4)]
    fs = [fields(w) for w in words]
    result = {'i2f': 0, 'i2f_any': 0, 'f2i': 0, 'andi': 0, 'sext': 0, 'zero': 0}
    for index, f in enumerate(fs):
        # int -> float: mtc1 rX,$fN ; nop ; cvt.s.w $fN,$fN
        pair = cvt(f, 20, 0x20)
        if pair:
            source, dest = pair
            if source == dest:
                result['i2f_any'] += 1
                if index >= 2 and words[index - 1] == 0 and is_mtc1(fs[index - 2]) \
                        and fs[index - 2]['rd'] == source:
                    result['i2f'] += 1
        # float -> int: cvt.w.s $fN,$fN ; mfc1 rX,$fN
        pair = cvt(f, 16, 0x24)
        if pair and pair[0] == pair[1]:
            for ahead in fs[index + 1:index + 3]:
                if is_mfc1(ahead) and ahead['rd'] == pair[0]:
                    result['f2i'] += 1
                    break
        # andi 0xffff right after lhu of the same register
        if f['op'] == 0x0c and f['imm'] == 0xffff and index:
            prev = fs[index - 1]
            if prev['op'] == 0x25 and prev['rt'] == f['rs']:
                result['andi'] += 1
        # dsll32 x,16 ; dsra32 x,16 straight after lh
        if f['op'] == 0 and f['funct'] == 0x3c and f['sa'] == 16 and 0 < index < len(fs) - 1:
            nxt, prev = fs[index + 1], fs[index - 1]
            if nxt['op'] == 0 and nxt['funct'] == 0x3f and nxt['sa'] == 16 and \
                    prev['op'] == 0x21 and prev['rt'] == f['rt']:
                result['sext'] += 1
        if is_mtc1(f) and f['rt'] == 0:
            result['zero'] += 1
    result['zero'] = max(0, result['zero'] - 1)   # one shared zero is normal
    result['score'] = 4 * (result['i2f'] + result['f2i']) + result['andi'] + \
        result['sext'] + (result['zero'] if result['zero'] >= 2 else 0)
    return result


def all_functions():
    import siblings
    seeds, targets = siblings.functions()
    return seeds, targets


def source_uses_helper(row):
    source = row.get('source')
    if not source:
        return False
    path = (DECOMP / 'config' / source).resolve()
    if not path.exists():
        path = (DECOMP / source).resolve()
    try:
        text = path.read_text(encoding='utf-8', errors='replace')
    except OSError:
        return False
    return bool(HELPERS.search(text))


def draft_dirs():
    """{address: build.py} for unregistered draft dirs (newest wins)."""
    registered = wb.manifest_by_address()
    found = {}
    for path in BUILD.glob('*/*/build.py'):
        if path.parts[-3] in ('shuffle', 'helper_scan', 'blame', 'flywheel', 'asm_probe'):
            continue
        match = re.match(r'^([0-9a-f]{6})(?![0-9a-f])', path.parent.name)
        if not match:
            continue
        value = int(match.group(1), 16)
        if value in registered:
            continue
        if value not in found or path.stat().st_mtime > found[value].stat().st_mtime:
            found[value] = path
    return found


def cmd_scan(args):
    seeds, targets = all_functions()
    rows = list(targets.values()) + (list(seeds.values()) if args.all else [])
    drafts = draft_dirs()
    hits = []
    for row in rows:
        code = wb.retail_code(row['address'], row['size'])
        fp = fingerprint(code)
        if fp['score'] >= args.min:
            row = dict(row, **fp)
            row['matched'] = row['address'] in seeds
            row['draft'] = str(drafts[row['address']].parent.relative_to(DECOMP)) \
                if row['address'] in drafts else ''
            hits.append(row)
    hits.sort(key=lambda r: (-(r['i2f'] + r['f2i']), -r['score'], r['size']))
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'scan.json').write_text(json.dumps(hits, indent=1) + '\n', encoding='utf-8')
    lines = ['# helper fingerprint scan', '',
             '%d of %d functions scored >= %d. i2f = `mtc1;nop;cvt.s.w` in place '
             '(Vu0IntToFloat), f2i = `cvt.w.s;mfc1` in place (Vu0FloatToInt); andi/sext/'
             'zero are the no-CSE side effects of an asm volatile.' % (
                 len(hits), len(rows), args.min), '',
             '| address | name | size | i2f | f2i | andi | sext | zero | draft |',
             '|---|---|---:|---:|---:|---:|---:|---:|---|']
    for r in hits:
        lines.append('| %s | %s | %d | %d | %d | %d | %d | %d | %s |' % (
            hex(r['address']), r['name'][:40] + (' (C)' if r['matched'] else ''), r['size'],
            r['i2f'], r['f2i'], r['andi'], r['sext'], r['zero'], r['draft']))
    (OUT / 'scan.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    conv = [r for r in hits if r['i2f'] + r['f2i']]
    print('%d functions with the fingerprint, %d with a helper-style conversion, '
          '%d of those have a draft' % (len(hits), len(conv),
                                        sum(1 for r in conv if r['draft'])))
    for r in conv[:args.top]:
        print('  %s %-40s %5d  i2f %d f2i %d  %s' % (hex(r['address']), r['name'][:40],
                                                    r['size'], r['i2f'], r['f2i'], r['draft']))
    print('report: %s' % (OUT / 'scan.md'))


def cmd_validate(args):
    seeds, _ = all_functions()
    tp = fp_ = fn = 0
    misses, false = [], []
    for row in seeds.values():
        uses = source_uses_helper(row)
        print_fp = fingerprint(wb.retail_code(row['address'], row['size']))
        flagged = print_fp['i2f'] + print_fp['f2i'] > 0
        if uses and flagged:
            tp += 1
        elif uses:
            fn += 1
            misses.append(row['name'])
        elif flagged:
            fp_ += 1
            false.append('%s %s' % (hex(row['address']), row['name']))
    print('matched functions: %d; helper in source: %d' % (len(seeds), tp + fn))
    print('fingerprint: %d true positives, %d missed, %d flagged without a helper' % (
        tp, fn, fp_))
    if misses:
        print('missed:', ', '.join(misses[:20]))
    if false:
        print('flagged without helper:', ', '.join(false[:20]))


# ---------------------------------------------------------------------------
# try: the conversion rewrite as a shuffle generator


def cast_operand(masked, start):
    """End offset of the unary expression starting at `start` (after a cast)."""
    index = start
    while index < len(masked) and masked[index] in ' \t':
        index += 1
    if index >= len(masked):
        return None
    if masked[index] == '(':
        depth = 0
        for pos in range(index, len(masked)):
            if masked[pos] == '(':
                depth += 1
            elif masked[pos] == ')':
                depth -= 1
                if depth == 0:
                    return index, pos + 1
        return None
    match = shuffle.ATOM_RE.match(masked, index)
    if not match:
        return None
    end = match.end()
    if end < len(masked) and masked[end] == '(':
        depth = 0
        for pos in range(end, len(masked)):
            if masked[pos] == '(':
                depth += 1
            elif masked[pos] == ')':
                depth -= 1
                if depth == 0:
                    end = pos + 1
                    break
    return index, end


CAST = re.compile(r'\(\s*(float|f32|int|s32|signed int)\s*\)')


def gen_helper(ctx):
    edits = []
    include = []
    if 'vu0.h' not in ctx.text:
        include = [(0, 0, '#include "include/vu0.h"\n')]
    for match in CAST.finditer(ctx.masked, ctx.body_start, ctx.body_end):
        span = cast_operand(ctx.masked, match.end())
        if not span:
            continue
        start, end = span
        operand = ctx.text[start:end]
        helper = 'Vu0IntToFloat' if match.group(1) in ('float', 'f32') else 'Vu0FloatToInt'
        if operand.startswith('(') and operand.endswith(')'):
            inner = operand[1:-1]
        else:
            inner = operand
        new = '%s(%s)' % (helper, inner)
        edits.append(('helper %s(%s)' % (helper, inner.strip()[:30]),
                      include + [(match.start(), end, new)]))
    return edits


shuffle.GENERATORS['helper'] = (gen_helper, 4)

# vu0.h copy helpers with the same (dst, src) signature: retail call sites
# differ only in which one they used (register order, dead moves, schedule)
COPY_FAMILIES = [
    ['sceVu0CopyVector', 'Vu0CopyVector', 'Vu0CopyVectorMove', 'Vu0CopyVectorMoveW',
     'Vu0CopyVectorMoveI', 'Vu0CopyVectorSched'],
    ['sceVu0CopyMatrix', 'Vu0CopyMatrixMove', 'Vu0CopyMatrixMoveW', 'Vu0CopyMatrixSrcRW',
     'Vu0CopyMatrixDstRW'],
]
COPY_CALL = re.compile(r'\b(%s)\s*\(' % '|'.join(
    sorted((name for family in COPY_FAMILIES for name in family), key=len, reverse=True)))


def gen_copy_swap(ctx):
    """Swap one copy-helper call for another of the same family."""
    edits = []
    for match in COPY_CALL.finditer(ctx.masked, ctx.body_start, ctx.body_end):
        name = match.group(1)
        family = next(f for f in COPY_FAMILIES if name in f)
        line = ctx.text.count('\n', 0, match.start()) + 1
        for other in family:
            if other != name:
                edits.append(('copy_swap line %d %s -> %s' % (line, name, other),
                              [(match.start(1), match.end(1), other)]))
    return edits


shuffle.GENERATORS['copy_swap'] = (gen_copy_swap, 3)
KINDS = ['helper', 'copy_swap']


def merge_parts(first, second):
    """Both edits' parts, or None when they overlap (identical parts kept once)."""
    parts = list(first)
    for part in second:
        if part in parts:
            continue
        if any(part[0] < other[1] and other[0] < part[1] for other in parts) or \
                any(part[0] == other[0] == part[1] == other[1] for other in parts):
            return None
        parts.append(part)
    return parts


def pair_search(target, text, base_name, out, jobs, limit=4000):
    """Every pair of helper/copy edits on `text` (neither may help alone)."""
    edits = shuffle.all_edits(text, base_name, KINDS)
    evaluate = shuffle.Evaluator(target, out / 'pairs', jobs)
    candidates = []
    for i in range(len(edits)):
        for j in range(i + 1, len(edits)):
            parts = merge_parts(edits[i][2], edits[j][2])
            if parts is not None:
                candidates.append(([edits[i][1], edits[j][1]], parts))
    candidates = candidates[:limit]
    best = None
    from concurrent.futures import ThreadPoolExecutor

    def score(item):
        trail, parts = item
        new = shuffle.apply_edit(text, parts)
        return evaluate(new), new, trail
    with ThreadPoolExecutor(jobs) as pool:
        for value, new, trail in pool.map(score, candidates):
            if value[0] < shuffle.INF and (best is None or value < best[0]):
                best = (value, new, trail)
                if value[0] == 0:
                    break
    return best, len(candidates)


def try_draft(build_py, args):
    source, config, address = shuffle.load_build_py(build_py)
    target = shuffle.Target(source, config, address)
    base_name = target.function['name'].split('::')[-1]
    edits = shuffle.all_edits(target.text, base_name, KINDS)
    if not edits:
        print('%s: no (float)/(int) casts or copy helpers in the draft' % hex(target.address))
        return {'address': hex(target.address), 'casts': 0}
    ns = argparse.Namespace(jobs=args.jobs, minutes=args.minutes, max_builds=0, seed=None,
                            neighbourhood=600, perm_limit=5040, skip=None,
                            only=None if args.all_rewrites else list(KINDS),
                            no_inlines=False, aligned='auto')
    out = OUT / 'try' / ('%x' % target.address)   # not build/shuffle: the flywheel writes there
    result = shuffle.run_target(target, ns, out=out)
    result['sites'] = len(edits)
    if not result.get('matched') and result.get('best') and len(edits) <= 120:
        # pairs from the best text: a helper and a copy swap that only work together
        text = Path(result['best']).read_text(encoding='utf-8')
        best, tried = pair_search(target, text, base_name, out, args.jobs)
        print('pair search: %d pairs, best %s' % (tried, best[0][0] if best else None))
        if best and best[0][0] < result['best_words']:
            (out / 'best.cpp').write_text(best[1], encoding='utf-8')
            result['best_words'] = best[0][0]
            result['matched'] = best[0][0] == 0
            result['trail'] = result.get('trail', []) + best[2]
            (out / 'result.json').write_text(json.dumps(result, indent=1) + '\n',
                                             encoding='utf-8')
            if result['matched']:
                print('MATCH (pair): %s' % (out / 'best.cpp'))
    return result


def gen_helper_for_text(target):
    base = target.function['name'].split('::')[-1]
    return [edit for edit in shuffle.all_edits(target.text, base, ['helper'])]


def cmd_try(args):
    spec = Path(args.target)
    if spec.is_dir():
        spec = spec / 'build.py'
    try_draft(spec, args)


def strip_helpers(text):
    """Vu0IntToFloat(x) -> (float)(x), Vu0FloatToInt(x) -> (int)(x)."""
    masked = shuffle.mask(text)
    pieces = []
    last = 0
    for match in HELPERS.finditer(masked):
        open_index = match.end() - 1
        depth = 0
        for pos in range(open_index, len(masked)):
            if masked[pos] == '(':
                depth += 1
            elif masked[pos] == ')':
                depth -= 1
                if depth == 0:
                    break
        cast = '(float)' if match.group(1) == 'IntToFloat' else '(int)'
        pieces.append(text[last:match.start()] + cast + text[open_index:pos + 1])
        last = pos + 1
    pieces.append(text[last:])
    return ''.join(pieces)


def cmd_selftest(args):
    """Turn a matched source's helpers back into casts; `try` must restore them."""
    address = wb.parse_int(wb.resolve(args.address, quiet=True)['address'])
    variant = wb.entry_variant(address)
    if not variant:
        raise SystemExit('%s is not registered' % hex(address))
    source = (BUILD / variant['source']).resolve()
    config = {key: variant[key] for key in ('compiler', 'opt', 'flags', 'defsyms', 'gp',
                                            'rodata', 'sdata', 'data')}
    config['compiler'] = str(config['compiler'])
    text = source.read_text(encoding='utf-8')
    stripped = strip_helpers(text)
    if stripped == text:
        raise SystemExit('the source calls no conversion helper')
    out = OUT / 'selftest' / ('%x' % address)
    out.mkdir(parents=True, exist_ok=True)
    broken = out / source.name
    broken.write_text(stripped, encoding='utf-8')
    target = shuffle.Target(broken, config, hex(address))
    target.function['symbol'] = wb.manifest_by_address()[address]['symbol']
    # keep the original folder on the include path
    target.config['flags'] = list(target.config['flags']) + ['-I%s' % source.parent]
    ns = argparse.Namespace(jobs=args.jobs, minutes=args.minutes, max_builds=0, seed=None,
                            neighbourhood=600, perm_limit=5040, skip=None, only=['helper'],
                            no_inlines=False, aligned='auto')
    result = shuffle.run_target(target, ns, out=out)
    return 0 if result.get('matched') else 1


def cmd_batch(args):
    drafts = draft_dirs()
    rows = []
    for value, path in sorted(drafts.items()):
        function = wb.manifest_by_address().get(value)
        try:
            source, config, address = shuffle.load_build_py(path)
            target = shuffle.Target(source, config, address)
        except BaseException:  # noqa: BLE001
            continue
        fp = fingerprint(wb.retail_code(target.address, int(target.function['size'])))
        copies = bool(COPY_CALL.search(target.text))
        if fp['i2f_any'] + fp['f2i'] == 0 and not copies:
            continue                        # no in-place conversion, no copy helper
        work = OUT / 'work' / ('%x' % value)
        result = wb.build_score(target.source, target.function, target.config, work=work)
        if result.get('error') or result['diff'] > args.max_words or result['diff'] == 0:
            continue
        rows.append((result['diff'], path, fp))
    rows.sort(key=lambda item: item[0])
    print('%d drafts with the conversion fingerprint or a copy helper to try' % len(rows))
    summary = []
    done = set()
    if getattr(args, 'resume', False) and (OUT / 'batch.json').exists():
        summary = json.loads((OUT / 'batch.json').read_text(encoding='utf-8'))
        done = {item.get('draft') for item in summary}
    for diff, path, fp in rows:
        if str(path.parent) in done:
            continue
        print('\n=== %s (%d words, i2f %d f2i %d)' % (path.parent, diff, fp['i2f'], fp['f2i']))
        result = try_draft(path, args)
        result['draft'] = str(path.parent)
        summary.append(result)
        OUT.mkdir(parents=True, exist_ok=True)
        (OUT / 'batch.json').write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8')
    for item in summary:
        print('%s %s -> %s %s' % (item.get('address'), item.get('base_words'),
                                  item.get('best_words'), 'MATCH' if item.get('matched') else ''))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)
    p = sub.add_parser('scan')
    p.add_argument('--all', action='store_true')
    p.add_argument('--min', type=int, default=1)
    p.add_argument('--top', type=int, default=30)
    sub.add_parser('validate')
    p = sub.add_parser('selftest')
    p.add_argument('address')
    p.add_argument('--minutes', type=float, default=3.0)
    p.add_argument('--jobs', type=int, default=8)
    for name in ('try', 'batch'):
        p = sub.add_parser(name)
        if name == 'try':
            p.add_argument('target')
        else:
            p.add_argument('--resume', action='store_true',
                           help='skip drafts already in build/helper_scan/batch.json')
            p.add_argument('--max-words', type=int, default=10 ** 6,
                           help='skip drafts further off than this (default: no limit)')
        p.add_argument('--minutes', type=float, default=3.0)
        p.add_argument('--jobs', type=int, default=8)
        p.add_argument('--all-rewrites', action='store_true',
                       help='let the shuffler use its other rewrites too')
    args = parser.parse_args(argv)
    {'scan': cmd_scan, 'validate': cmd_validate, 'try': cmd_try, 'selftest': cmd_selftest,
     'batch': cmd_batch}[args.command](args)


if __name__ == '__main__':
    main()
