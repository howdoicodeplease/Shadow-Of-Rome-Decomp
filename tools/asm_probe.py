#!/usr/bin/env python3
"""Inline-asm block probe: find the basic block that retail compiled "unoptimised".

Group 3 found (Om0a_jnt_calc 0x293900) that MWCC 3.0b38 switches off
sign-extension elimination, load CSE and zero-register sharing for a whole
basic block that contains any non-empty inline asm, statements before the asm
included.  Retail shows such blocks as redundant `dsll32/dsra32` pairs after
`lh`, the same field loaded twice, mul/mul/add instead of mula/madd and a
separate `mtc1 zero` per constant.  Empty asm, volatile, pragmas and inline
helpers do not reproduce it.

This tool inserts an asm statement before every statement of the target
function (and, with --inlines, of its static inline helpers), builds each
variant with the draft's build.py CONFIG, and reports two numbers per spot:

    raw        words that differ from retail, as built (aligned with difflib,
               so a missing or extra instruction counts once, not as a shift)
    adjusted   raw minus the visible nop the probe itself adds (asm("nop")
               is visible; the original asm was not), so a spot whose
               adjusted score beats the base marks a poisoned block

    python -B tools/asm_probe.py build/group3/293900 [--inlines] [--jobs 6]
    python -B tools/asm_probe.py 0x29c150 --spell 'asm("nop");' \
        --spell 'sceVu0CopyVector(_probe, _probe);'

Spellings that leave no instruction would match outright; asm("nop") is the
default because it is known to poison.  Output: build/asm_probe/<addr>/
report.md and best.cpp (the best spot, still with the probe statement).
Nothing in src/ or config/ is written.
"""

from __future__ import annotations

import argparse
import difflib
import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
OUT = DECOMP / 'build' / 'asm_probe'
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
import shuffle  # noqa: E402
from match import Elf  # noqa: E402

INF = 10 ** 9


def full_code(result, symbol):
    image = Elf(str(Path(result['work']) / 'candidate.elf'))
    try:
        address, size = image.function(symbol)
    except Exception:  # noqa: BLE001
        names = image.functions_at(result['address'])
        address, size = image.function(names[0])
    return image.code(address, size)


def words(data):
    return [int.from_bytes(data[i:i + 4], 'little') for i in range(0, len(data) - 3, 4)]


def diff_words(left, right):
    """Aligned word diff: robust to the shift a missing/extra instruction causes."""
    if len(left) == len(right):
        plain = sum(1 for a, b in zip(left, right) if a != b)
        if plain <= 8:
            return plain
    matcher = difflib.SequenceMatcher(None, left, right, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in matcher.get_opcodes()
               if tag != 'equal')


def adjusted(raw, extra):
    """The aligned diff counts the probe's own visible nop(s) as inserted words."""
    return max(0, raw - extra)


def probe_points(text, base_name, inlines):
    points = []
    for region in shuffle.regions(text, base_name, include_inlines=inlines):
        previous = None
        for line in region.lines:
            if line.kind == 'blank':
                continue
            braceless = previous is not None and previous.kind in ('control', 'open') and \
                not previous.masked.rstrip().endswith((';', '{', ':'))
            keep = line.kind in ('stmt', 'decl') or (
                line.kind == 'control' and re.match(r'^\s*(if|for|while|switch|return|do)\b',
                                                    line.masked))
            if keep and not braceless:
                points.append((region.name.split('::')[-1], line))
            previous = line
    return points


ASM_STMT = re.compile(r"(?<![A-Za-z0-9_])(__asm__|asm)(\s+(?:volatile|__volatile__))?(\s*\()")


class Toggle:
    """Stand-in for a probe line: a whole-draft variant has no insertion point."""

    def __init__(self, text):
        self.start = -1
        self.text = '(whole draft)'


def toggle_variants(text):
    """Each asm(...) statement with volatile flipped, then all of them flipped."""
    matches = list(ASM_STMT.finditer(text))
    variants = []

    def flip(match):
        keyword, vol, paren = match.group(1), match.group(2), match.group(3)
        return keyword + paren if vol else '%s volatile%s' % (keyword, paren)
    for match in matches:
        line = text.count(chr(10), 0, match.start()) + 1
        new = text[:match.start()] + flip(match) + text[match.end():]
        variants.append(('line %d %s' % (line, 'drop volatile' if match.group(2)
                                         else 'add volatile'), new))
    if len(matches) > 1:
        new = ASM_STMT.sub(flip, text)
        variants.append(('all %d flipped' % len(matches), new))
    if any(m.group(2) for m in matches):
        variants.append(('all non-volatile', ASM_STMT.sub(
            lambda m: m.group(1) + m.group(3), text)))
    if any(not m.group(2) for m in matches):
        variants.append(('all volatile', ASM_STMT.sub(
            lambda m: '%s volatile%s' % (m.group(1), m.group(3)), text)))
    return variants


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('target', help='draft dir, build.py or address')
    parser.add_argument('--spell', action='append',
                        help='statement to insert (default asm("nop");)')
    parser.add_argument('--nop-words', type=int, default=None,
                        help='visible words each probe adds (default 1 for asm("nop"), else 0)')
    parser.add_argument('--volatile', action='store_true',
                        help='also probe with __asm__ volatile("nop"); (a non-empty volatile '
                             'asm turns off cross-block load CSE for the whole function)')
    parser.add_argument('--toggle', action='store_true',
                        help='also try the draft with each existing asm statement '
                             'volatile flipped (one at a time, then all at once)')
    parser.add_argument('--inlines', action='store_true')
    parser.add_argument('--jobs', type=int, default=6)
    parser.add_argument('--top', type=int, default=25)
    args = parser.parse_args(argv)

    spec = Path(args.target)
    if spec.is_dir():
        spec = spec / 'build.py'
    if not spec.exists():
        spec = shuffle.find_build_dir(args.target)
        if spec is None:
            raise SystemExit('no build.py for %s' % args.target)
    source, config, address = shuffle.load_build_py(spec)
    target = shuffle.Target(source, config, address)
    base_name = target.function['name'].split('::')[-1]
    out = OUT / ('%x' % target.address)
    out.mkdir(parents=True, exist_ok=True)
    retail = words(wb.retail_code(target.address, target.function['size']))
    symbol = target.function['symbol']

    def build(text, slot):
        work = out / 'work' / ('slot%d' % slot)
        work.mkdir(parents=True, exist_ok=True)
        path = work / target.source.name
        path.write_text(text, encoding='utf-8')
        result = wb.build_score(path, target.function, target.config, work=work)
        if result.get('error'):
            return None
        return words(full_code(result, symbol))

    base = build(target.text, 0)
    if base is None:
        raise SystemExit('base draft does not build')
    base_diff = diff_words(base, retail)
    spells = args.spell or ['asm("nop");']
    if args.volatile and '__asm__ volatile("nop");' not in spells:
        spells = spells + ['__asm__ volatile("nop");']
    points = probe_points(target.text, base_name, args.inlines)
    print('%s %s: base %d words, %d probe points x %d spellings' % (
        hex(target.address), base_name, base_diff, len(points), len(spells)))

    jobs = []
    for spell in spells:
        extra = args.nop_words if args.nop_words is not None else (1 if 'nop' in spell else 0)
        for function_name, line in points:
            indent = re.match(r'^\s*', line.text).group(0)
            text = target.text[:line.start] + indent + spell + '\n' + target.text[line.start:]
            jobs.append((spell, extra, function_name, line, text))

    if args.toggle:
        variants = toggle_variants(target.text)
        print('%d volatile toggles' % len(variants))
        for label, text in variants:
            jobs.append(('toggle: ' + label, 0, base_name, Toggle(text), text))

    def run(item):
        index, (spell, extra, function_name, line, text) = item
        built = build(text, index % args.jobs + 1)
        if built is None:
            return None
        raw = diff_words(built, retail)
        return {'spell': spell, 'function': function_name,
                'line': target.text.count('\n', 0, line.start) + 1 if line.start >= 0 else 0,
                'statement': line.text.strip()[:70], 'raw': raw,
                'adjusted': adjusted(raw, extra), 'text': text}

    rows = []
    with ThreadPoolExecutor(args.jobs) as pool:
        for result in pool.map(run, enumerate(jobs)):
            if result:
                rows.append(result)
    rows.sort(key=lambda row: (row['adjusted'], row['raw']))
    if rows:
        (out / 'best.cpp').write_text(rows[0]['text'], encoding='utf-8')
    lines = ['# asm block probe: %s (%s)' % (base_name, hex(target.address)), '',
             'Base draft: %d words. "adjusted" removes the probe\'s own nop; a spot that '
             'beats the base marks a block retail compiled with inline asm in it.' % base_diff, '',
             '| adjusted | raw | line | function | statement | spelling |',
             '|---:|---:|---:|---|---|---|']
    for row in rows[:args.top]:
        lines.append('| %d | %d | %d | %s | `%s` | `%s` |' % (
            row['adjusted'], row['raw'], row['line'], row['function'],
            row['statement'].replace('|', '/'), row['spell']))
    (out / 'report.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    (out / 'report.json').write_text(json.dumps(
        [{key: value for key, value in row.items() if key != 'text'} for row in rows],
        indent=1) + '\n', encoding='utf-8')
    print('\n'.join(lines[4:4 + min(len(rows), args.top) + 2]))
    print('report: %s' % (out / 'report.md'))
    better = [row for row in rows if row['adjusted'] < base_diff]
    return 0 if better else 1


if __name__ == '__main__':
    raise SystemExit(main())
