"""Blame: which source lines of a draft produce the wrong instructions.

For big functions a word count says little. This tool aligns the draft's code
with retail (difflib over words with branch offsets masked, so one extra
instruction does not make the rest of the function look wrong), then maps
every candidate instruction back to the source line that emitted it, using the
line table of a `-g` compile of the same source (`-g` does not change MWCC's
code; the tool checks that the instruction count is the same).

    python -B tools/blame.py build/group2/37da60            # draft dir (build.py)
    python -B tools/blame.py build/group2/37da60/build.py
    python -B tools/blame.py 0x37da60 --source x.cpp [--defs x.defsyms]
    python -B tools/blame.py DIR --context 2 --top 15

Output (also written to build/blame/<addr>/):
  * matched percentage, and the aligned edit count (what shuffle.py --aligned
    minimises);
  * annotated.cpp: the source with `/* ok 12 | bad 3 */` per line that emits
    code; lines that are fully right are the ones not to touch;
  * report.md: the worst lines first, each with the retail and draft
    instructions of its mismatched hunks side by side, plus retail-only hunks
    (instructions the draft never emits) attributed to the nearest line.

Work from the top of report.md: a hunk where only registers differ is an
allocation problem (declaration order, temps: shuffle.py); a hunk with extra
or missing instructions is a different expression or an inline (asm_probe.py
for redundant sign-extends).
"""

from __future__ import annotations

import argparse
import difflib
import json
import struct
import subprocess
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
OUT = BUILD / 'blame'
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(BUILD))

import workbench as wb  # noqa: E402
import shuffle  # noqa: E402
from dwarf1 import line_rows  # noqa: E402
from match import Elf  # noqa: E402
from decode import decode_word  # noqa: E402
import r5900  # noqa: E402

OBJDUMP = BUILD / 'toolchains' / 'ps2dev' / 'ee' / 'bin' / 'mips64r5900el-ps2-elf-objdump.exe'


def words(blob):
    return [int.from_bytes(blob[i:i + 4], 'little') for i in range(0, len(blob) - 3, 4)]


def symbol_offset(elf, symbol, address):
    try:
        return elf.function(symbol)
    except Exception:  # noqa: BLE001
        names = elf.functions_at(address)
        if names:
            return elf.function(names[0])
        raise


def line_map(target, symbol):
    """{offset in function: source line} from a -g object compile."""
    config = target.config
    with tempfile.TemporaryDirectory(prefix='blame-') as folder:
        obj = Path(folder) / 'function.o'
        command = [str(config['compiler']), '-c', config.get('opt', '-O3'), '-cwd', 'include',
                   '-I%s' % target.source.parent, '-I%s' % target.source.parent.parent,
                   '-I%s' % (DECOMP / 'src'), *(config.get('flags') or ()), '-g',
                   '-o', str(obj), str(target.source)]
        subprocess.run(command, check=True, timeout=120, stdout=subprocess.PIPE,
                       stderr=subprocess.PIPE)
        elf = Elf(str(obj))
        start, size = symbol_offset(elf, symbol, 0)
        data = elf.section_data(elf.sections[elf.names.index('.line')])
    rows = []
    offset = 0
    while offset + 8 <= len(data):
        length = struct.unpack_from('<I', data, offset)[0]
        if length < 8:
            break
        try:
            rows += line_rows(data, offset)
        except ValueError:
            pass
        offset += length
    rows = sorted((pc - start, line) for pc, line, _ in rows if start <= pc < start + size)
    result = {}
    current = None
    index = 0
    for position in range(0, size, 4):
        while index < len(rows) and rows[index][0] <= position:
            current = rows[index][1]
            index += 1
        result[position] = current
    return result, size


def listing(code, start, work):
    """{index: 'mnemonic operands'} via GNU objdump (falls back to decode.py)."""
    try:
        lines = r5900.disassemble(OBJDUMP, work, bytes(code), start)
        return {k: line.split(':', 1)[1].split('	', 1)[-1].strip().replace('	', ' ')
                for k, line in enumerate(lines)}
    except Exception:  # noqa: BLE001
        return {k: decode_word(int.from_bytes(code[k * 4:k * 4 + 4], 'little'))
                for k in range(len(code) // 4)}


def asm(word, text):
    return '%08x  %s' % (word, text)


def blame(target, context=1):
    function = target.function
    address = int(function['address'])
    work = OUT / ('%x' % address) / 'work'
    work.mkdir(parents=True, exist_ok=True)
    result = wb.build_score(target.source, function, target.config, work=work)
    if result.get('error'):
        raise SystemExit('build failed: %s' % result['error'])
    expected_code = wb.retail_code(address, result['expected_size'])
    actual_code = shuffle.full_candidate(result, function)
    expected = words(expected_code)
    actual = words(actual_code)
    retail_text = listing(expected_code, address, work)
    draft_text = listing(actual_code, address, work)
    lines, gsize = line_map(target, function['symbol'])
    if gsize // 4 != len(actual):
        print('warning: -g build has %d instructions, normal build %d; line map is approximate'
              % (gsize // 4, len(actual)))
    matcher = difflib.SequenceMatcher(None, [shuffle.align_key(w) for w in expected],
                                      [shuffle.align_key(w) for w in actual], autojunk=False)
    per_line = defaultdict(lambda: [0, 0])
    hunks = defaultdict(list)
    matched = 0
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == 'equal':
            for k in range(i2 - i1):
                exact = expected[i1 + k] == actual[j1 + k]
                line = lines.get((j1 + k) * 4)
                per_line[line][0 if exact else 1] += 1
                matched += exact
                if not exact:
                    hunks[line].append(('branch target', [(i1 + k, expected[i1 + k])],
                                        [(j1 + k, actual[j1 + k])]))
            continue
        left = [(i, expected[i]) for i in range(i1, i2)]
        right = [(j, actual[j]) for j in range(j1, j2)]
        if right:
            owners = defaultdict(list)
            for j, word in right:
                owners[lines.get(j * 4)].append((j, word))
            first = True
            for line, items in owners.items():
                per_line[line][1] += len(items)
                hunks[line].append((tag, left if first else [], items))
                first = False
        else:
            # retail-only instructions: blame the line of the draft word before
            line = lines.get(max(j1 - 1, 0) * 4)
            per_line[line][1] += len(left)
            hunks[line].append(('missing', left, []))
    total = max(len(expected), len(actual))
    edit = shuffle.aligned_score(result, function)
    return {
        'address': address, 'name': function.get('name'), 'source': target.source,
        'expected': len(expected), 'actual': len(actual), 'matched': matched,
        'percent': 100.0 * matched / total if total else 100.0,
        'positional': result['diff'], 'aligned': edit,
        'per_line': dict(per_line), 'hunks': dict(hunks),
        'retail_text': retail_text, 'draft_text': draft_text,
    }


def miner_hints(address, start, end):
    """Exact phrases from tools/inline_miner.py over these retail words, if scanned."""
    try:
        import inline_miner
        return inline_miner.hints_for(address, start, end)[:3]
    except Exception:  # noqa: BLE001
        return []


def write_reports(report, top, context):
    address = report['address']
    out = OUT / ('%x' % address)
    out.mkdir(parents=True, exist_ok=True)
    source_lines = Path(report['source']).read_text(encoding='utf-8').splitlines()
    annotated = []
    for number, text in enumerate(source_lines, 1):
        ok, bad = report['per_line'].get(number, (0, 0))
        tag = ''
        if ok or bad:
            tag = '/* ok %2d | bad %2d */ ' % (ok, bad) if bad else '/* ok %2d        */ ' % ok
        annotated.append('%-22s%s' % (tag, text))
    (out / 'annotated.cpp').write_text('\n'.join(annotated) + '\n', encoding='utf-8')

    md = ['# blame %s %s' % (hex(address), report['name']), '',
          'Source: `%s`' % report['source'], '',
          'Retail %d words, draft %d words. %d words right in place (%.1f%%). '
          'Positional diff %d, aligned edit %d.' % (
              report['expected'], report['actual'], report['matched'], report['percent'],
              report['positional'], report['aligned']), '']
    ranked = sorted(((counts[1], line) for line, counts in report['per_line'].items()
                     if counts[1]), key=lambda item: (-item[0], item[1] or 0))
    md += ['## Worst lines', '', '| line | bad | ok | source |', '|---|---|---|---|']
    for bad, line in ranked[:top]:
        ok = report['per_line'][line][0]
        text = source_lines[line - 1].strip() if line and line <= len(source_lines) else '?'
        md.append('| %s | %d | %d | `%s` |' % (line, bad, ok, text[:70].replace('|', '\\|')))
    md.append('')
    for bad, line in ranked[:top]:
        lo = max(1, (line or 1) - context)
        hi = min(len(source_lines), (line or 1) + context)
        md += ['## line %s (%d bad)' % (line, bad), '', '```cpp']
        md += ['%5d%s %s' % (n, '>' if n == line else ' ', source_lines[n - 1])
               for n in range(lo, hi + 1)]
        md += ['```', '']
        for tag, left, right in report['hunks'].get(line, [])[:6]:
            md += ['%s:' % tag, '', '```', 'retail' + ' ' * 40 + 'draft']
            for k in range(max(len(left), len(right))):
                l_text = asm(left[k][1], report['retail_text'].get(left[k][0], ''))                     if k < len(left) else ''
                r_text = asm(right[k][1], report['draft_text'].get(right[k][0], ''))                     if k < len(right) else ''
                md.append('%-46s%s' % (l_text, r_text))
            md += ['```', '']
            if left:
                for hit in miner_hints(address, left[0][0], left[-1][0] + 1):
                    md.append('inline miner: retail +0x%x..+0x%x is elsewhere `%s` (%s)' % (
                        hit['start'] * 4, hit['end'] * 4, hit['texts'][0][0],
                        ', '.join(hit['texts'][0][2])))
                md.append('')
    (out / 'report.md').write_text('\n'.join(md) + '\n', encoding='utf-8')
    summary = {key: (str(value) if isinstance(value, Path) else value)
               for key, value in report.items() if key not in ('per_line', 'hunks', 'retail_text', 'draft_text')}
    summary['worst_lines'] = [line for _, line in ranked[:top]]
    (out / 'result.json').write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8')
    return out, ranked


def target_from_args(args):
    spec = Path(args.target)
    if spec.is_dir():
        spec = spec / 'build.py'
    if spec.suffix == '.py' and spec.exists():
        source, config, address = shuffle.load_build_py(spec)
        return shuffle.Target(source, config, address)
    if not args.source:
        raise SystemExit('give a draft dir / build.py, or an address with --source')
    gp = None if str(args.gp).lower() in ('none', '') else args.gp
    config = shuffle.config_from_defs(args.target, args.defs, gp)
    return shuffle.Target(args.source, config, args.target)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('target', help='draft dir, build.py, or 0xADDR (with --source)')
    parser.add_argument('--source')
    parser.add_argument('--defs', help='defsyms file (NAME=0xADDR per line)')
    parser.add_argument('--gp', default='0x4b8a70')
    parser.add_argument('--top', type=int, default=12)
    parser.add_argument('--context', type=int, default=1)
    args = parser.parse_args(argv)
    target = target_from_args(args)
    report = blame(target, args.context)
    out, ranked = write_reports(report, args.top, args.context)
    print('%s %s: %d/%d words right (%.1f%%), positional %d, aligned edit %d' % (
        hex(report['address']), report['name'], report['matched'], report['expected'],
        report['percent'], report['positional'], report['aligned']))
    source_lines = Path(report['source']).read_text(encoding='utf-8').splitlines()
    for bad, line in ranked[:args.top]:
        text = source_lines[line - 1].strip() if line and line <= len(source_lines) else '?'
        print('  line %-5s bad %3d  %s' % (line, bad, text[:80]))
    print('report: %s' % (out / 'report.md'))


if __name__ == '__main__':
    main()
