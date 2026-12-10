"""Skeleton: use the retail line table to lay out and check big functions.

The retail ELF still carries its DWARF 1 `.line` section: for every
instruction of every function, matched or not, the line of the original
source file that produced it.  That gives, before any C is written, the number
of source lines a function had, their order, where loops close (line numbers
jump back), and which lines were scheduled into each other.

    python -B tools/skeleton.py show 0x1fe3c0
        the retail code grouped by original source line (in line order), with
        the relative line number of each (+0 = the line of the first
        instruction, normally the function's opening line)
    python -B tools/skeleton.py emit 0x1fe3c0
        -> build/skeleton/<addr>/skeleton.cpp: a body with one comment slot per
        original line at the same relative line, holding that line's retail
        instructions.  Write each statement on its slot's line and the -g line
        table of the draft will match retail's line for line.
    python -B tools/skeleton.py check build/<group>/<addr>
        compile the draft with -g, align it with retail, and compare which
        relative line produced each instruction: lists retail lines whose code
        the draft emits from a different line (or not at all) -> a
        statement-level diff of a big function.  Also prints the line offset
        that makes the most instructions agree, so drafts that do not follow
        the skeleton's spacing still get a useful report.
    python -B tools/skeleton.py stats [--min-size 2000]
        per unmatched function: retail source lines, loops, size

Relative line numbers only work when the draft keeps the original spacing; the
check reports the best constant offset, and lines that disagree beyond it.
"""

from __future__ import annotations

import argparse
import difflib
import json
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
OUT = DECOMP / 'build' / 'skeleton'
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

import workbench as wb  # noqa: E402
from dwarf1 import line_rows  # noqa: E402

_ROWS = None


def retail_rows():
    """Sorted (pc, line) rows of the whole retail .line section."""
    global _ROWS
    if _ROWS is None:
        image = wb.elf()
        data = image.section_data(image.sections[image.names.index('.line')])
        rows, offset = [], 0
        while offset + 8 <= len(data):
            length = struct.unpack_from('<I', data, offset)[0]
            if length < 8:
                break
            try:
                rows += [(pc, line) for pc, line, _ in line_rows(data, offset)]
            except ValueError:
                pass
            offset += length
        _ROWS = sorted(rows)
    return _ROWS


def function_lines(address, size):
    """[line per instruction] for one retail function (None before the first row)."""
    import bisect
    rows = retail_rows()
    current = None
    result = []
    k = bisect.bisect_left(rows, (address, 0))
    for pc in range(address, address + size, 4):
        while k < len(rows) and rows[k][0] <= pc:
            current = rows[k][1]
            k += 1
        result.append(current)
    return result


def words(blob):
    return [int.from_bytes(blob[i:i + 4], 'little') for i in range(0, len(blob) - 3, 4)]


def disasm(code, address, work):
    import blame
    work.mkdir(parents=True, exist_ok=True)
    return blame.listing(code, address, work)


def grouped(address, size):
    lines = function_lines(address, size)
    base = next((line for line in lines if line), 0)
    groups = defaultdict(list)
    for index, line in enumerate(lines):
        groups[(line - base) if line else None].append(index)
    return base, lines, groups


def cmd_show(args, emit=False):
    function = wb.resolve(args.address, quiet=True)
    address, size = int(function['address']), int(function['size'])
    base, lines, groups = grouped(address, size)
    code = wb.retail_code(address, size)
    text = disasm(code, address, OUT / ('%x' % address) / 'work')
    unit = ((function.get('inventory') or {}).get('compilation_units') or [{}])[0].get('source', '?')
    out = ['// %s 0x%x, %d bytes: %d original source lines (%s line %d onward)' % (
        function['name'], address, size, len([g for g in groups if g is not None]), unit, base)]
    backs = sum(1 for a, b in zip(lines, lines[1:]) if a and b and b < a)
    out.append('// line number goes back %d times (loops, scheduling)' % backs)
    if not emit:
        for rel in sorted(groups, key=lambda r: (r is None, r or 0)):
            indexes = groups[rel]
            out.append('')
            out.append('L+%s (%d insns)%s' % (rel, len(indexes), '' if len(set(
                range(indexes[0], indexes[-1] + 1))) == len(indexes) else '  [interleaved]'))
            for k in indexes:
                out.append('    %06x  %s' % (address + 4 * k, text.get(k, '')))
        print('\n'.join(out))
        return
    top = max(g for g in groups if g is not None)
    body = []
    for rel in range(0, top + 1):
        if rel in groups:
            parts = ['%06x %s' % (address + 4 * k, text.get(k, '')) for k in groups[rel]]
            body.append('    /* L+%d: %s */' % (rel, ' | '.join(parts)[:400]))
        else:
            body.append('')
    folder = OUT / ('%x' % address)
    folder.mkdir(parents=True, exist_ok=True)
    info = wb.signature(address) or {}

    def type_name(entry):
        entry = entry or {}
        return entry.get('fundamental_type', '').replace('integer', 'int') or \
            '/* %s */ int' % (entry.get('name') or 'type')
    params = ', '.join('%s %s' % (type_name(item.get('type')), item.get('name') or 'arg%d' % k)
                       for k, item in enumerate(info.get('formal_parameters') or []))
    signature = '%s %s(%s)' % (type_name(info.get('return_type')) if info.get('return_type')
                               else 'void', function['name'], params)
    signature = signature.replace('/* type */ int', 'void') if not info.get('return_type') else signature
    skeleton = out + ['// One comment slot per original line, at the same relative line.',
                      '// Keep the signature/opening brace on L+0 (or note the offset that',
                      '// `skeleton.py check` reports) and write each statement on its slot.',
                      signature.rstrip(';') + ' {'] + body[1:] + ['}']
    path = folder / 'skeleton.cpp'
    path.write_text('\n'.join(skeleton) + '\n', encoding='utf-8')
    print('wrote %s (%d slots over %d lines)' % (path, len(groups), top + 1))


def cmd_emit(args):
    cmd_show(args, emit=True)


def regions(target, window=20):
    """Cut a draft into regions of about `window` original source lines.

    Returns [(retail lo, retail hi, first draft line, last draft line, bad)]
    for climb.py: each region's retail address range, the draft lines that
    emit its code (1-based, inclusive), and its count of wrong words."""
    import blame
    import shuffle
    function = target.function
    address, size = int(function['address']), int(function['size'])
    work = OUT / ('%x' % address) / 'regions'
    work.mkdir(parents=True, exist_ok=True)
    result = wb.build_score(target.source, function, target.config, work=work)
    if result.get('error'):
        raise SystemExit('build failed: %s' % result['error'])
    actual = words(shuffle.full_candidate(result, function))
    expected = words(wb.retail_code(address, size))
    draft_map, _ = blame.line_map(target, function['symbol'])
    draft_lines = [draft_map.get(4 * k) for k in range(len(actual))]
    retail_lines = function_lines(address, size)
    matcher = difflib.SequenceMatcher(None, [shuffle.align_key(w) for w in expected],
                                      [shuffle.align_key(w) for w in actual], autojunk=False)
    paired = {}
    for a, b, n in matcher.get_matching_blocks():
        for k in range(n):
            paired[a + k] = b + k
    distinct = sorted({line for line in retail_lines if line})
    cuts = [distinct[k] for k in range(0, len(distinct), window)] + [1 << 30]
    out = []
    for low_line, high_line in zip(cuts, cuts[1:]):
        indexes = [i for i, line in enumerate(retail_lines) if line and low_line <= line < high_line]
        if not indexes:
            continue
        drafts = [draft_lines[paired[i]] for i in indexes if i in paired and draft_lines[paired[i]]]
        bad = sum(1 for i in indexes if i not in paired or expected[i] != actual[paired[i]])
        if not drafts:
            continue
        out.append((address + 4 * min(indexes), address + 4 * (max(indexes) + 1),
                    min(drafts), max(drafts), bad))
    return out


def cmd_check(args):
    import blame
    import shuffle
    spec = Path(args.target)
    if spec.is_dir():
        spec = spec / 'build.py'
    source, config, address = shuffle.load_build_py(spec)
    target = shuffle.Target(source, config, address)
    function = target.function
    address, size = int(function['address']), int(function['size'])
    work = OUT / ('%x' % address) / 'check'
    work.mkdir(parents=True, exist_ok=True)
    result = wb.build_score(target.source, function, target.config, work=work)
    if result.get('error'):
        raise SystemExit('build failed: %s' % result['error'])
    actual = words(shuffle.full_candidate(result, function))
    expected = words(wb.retail_code(address, size))
    draft_map, _ = blame.line_map(target, function['symbol'])
    draft_lines = [draft_map.get(4 * k) for k in range(len(actual))]
    retail_lines = function_lines(address, size)
    rbase = next((line for line in retail_lines if line), 0)
    matcher = difflib.SequenceMatcher(None, [shuffle.align_key(w) for w in expected],
                                      [shuffle.align_key(w) for w in actual], autojunk=False)
    pairs = []          # (retail index, draft index) for aligned instructions
    for a, b, n in matcher.get_matching_blocks():
        pairs += [(a + k, b + k) for k in range(n)]
    paired = dict(pairs)
    # retail line -> draft lines that emit its (aligned) instructions
    to_draft = defaultdict(Counter)
    missing = Counter()
    count = Counter()
    for i, line in enumerate(retail_lines):
        rel = (line or rbase) - rbase
        count[rel] += 1
        j = paired.get(i)
        if j is None or draft_lines[j] is None:
            missing[rel] += 1
        else:
            to_draft[rel][draft_lines[j]] += 1
    main = {rel: c.most_common(1)[0][0] for rel, c in to_draft.items()}
    # retail lines in the order retail emits them first; keep the longest run
    # whose draft lines also increase (LIS); the rest are out of order
    order = []
    for line in retail_lines:
        rel = (line or rbase) - rbase
        if rel in main and rel not in order:
            order.append(rel)
    import bisect
    tails, tails_idx, prev = [], [], [-1] * len(order)
    for k, rel in enumerate(order):
        value = main[rel]
        pos = bisect.bisect_right(tails, value)
        if pos == len(tails):
            tails.append(value)
            tails_idx.append(k)
        else:
            tails[pos] = value
            tails_idx[pos] = k
        prev[k] = tails_idx[pos - 1] if pos else -1
    keep = set()
    k = tails_idx[-1] if tails_idx else -1
    while k >= 0:
        keep.add(order[k])
        k = prev[k]
    owners = defaultdict(set)
    for rel, line in main.items():
        owners[line].add(rel)
    source_lines = target.source.read_text(encoding='utf-8', errors='replace').splitlines()

    def text(line):
        if not line or not 0 < line <= len(source_lines):
            return ''
        return source_lines[line - 1].strip()[:60].replace('|', '\\|')

    problems = []
    for rel in sorted(count):
        notes = []
        if rel in main and rel not in keep:
            notes.append('out of order')
        if rel in to_draft and len(to_draft[rel]) > 1:
            notes.append('split over draft lines %s' % ', '.join(
                str(l) for l, _ in to_draft[rel].most_common(4)))
        if rel in main and len(owners[main[rel]]) > 1:
            notes.append('draft line %d also emits L+%s' % (main[rel], ','.join(
                str(r) for r in sorted(owners[main[rel]]) if r != rel)))
        if missing[rel]:
            notes.append('%d of %d insns unaligned' % (missing[rel], count[rel]))
        if notes:
            problems.append('| L+%d | %d | %s | `%s` | %s |' % (
                rel, count[rel], main.get(rel, '-'), text(main.get(rel)), '; '.join(notes)))
    report = ['# skeleton check 0x%x %s' % (address, function['name']), '',
              'Retail has %d source lines; the draft emits their aligned code from %d lines. '
              '%d retail lines are out of order relative to the draft, %d instructions have no '
              'aligned partner.' % (len(count), len(owners), len(main) - len(keep),
                                    len(expected) - len(pairs)), '',
              '| retail line | insns | draft line | draft text | problem |', '|---|---|---|---|---|']
    report += problems
    path = OUT / ('%x' % address) / 'check.md'
    path.write_text('\n'.join(report) + '\n', encoding='utf-8')
    print('\n'.join(report[:6 + 40]))
    print('report: %s' % path)


def cmd_stats(args):
    matched = set(wb.manifest_by_address())
    rows = []
    for item in wb.inventory()['functions']:
        address, size = int(item['address'], 16), int(item['size'])
        if address in matched or size < args.min_size:
            continue
        lines = function_lines(address, size)
        known = [line for line in lines if line]
        if not known:
            continue
        backs = sum(1 for a, b in zip(lines, lines[1:]) if a and b and b < a)
        rows.append({'address': hex(address), 'name': (item.get('names') or ['?'])[0],
                     'size': size, 'lines': len(set(known)), 'span': max(known) - min(known) + 1,
                     'backs': backs})
    rows.sort(key=lambda r: -r['size'])
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'stats.json').write_text(json.dumps(rows, indent=1) + '\n', encoding='utf-8')
    for row in rows[:args.top]:
        print('%(address)s %(name)-34s %(size)6d bytes  %(lines)4d lines over %(span)4d  '
              'back-jumps %(backs)d' % row)
    print('%d unmatched functions >= %d bytes have retail line info' % (len(rows), args.min_size))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)
    p = sub.add_parser('show')
    p.add_argument('address')
    p = sub.add_parser('emit')
    p.add_argument('address')
    p = sub.add_parser('check')
    p.add_argument('target')
    p = sub.add_parser('stats')
    p.add_argument('--min-size', type=int, default=2000)
    p.add_argument('--top', type=int, default=40)
    args = parser.parse_args(argv)
    {'show': cmd_show, 'emit': cmd_emit, 'check': cmd_check, 'stats': cmd_stats}[
        args.command](args)


if __name__ == '__main__':
    main()
