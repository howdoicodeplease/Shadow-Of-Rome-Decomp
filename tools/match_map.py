"""Map how much of a function a candidate reproduces, block by block.

A big function never matches on the first attempt.  The useful signal is not
"diff 412" but *where* the candidate diverges and how much of the function is
already correct.  This tool compiles a candidate, compares it word by word with
retail, and reports:

  * matching words and percentage,
  * the longest runs of consecutive matching words (blocks),
  * the first divergences with both disassemblies,
  * optionally a JSON record for tracking progress over time.

    python decomp/tools/match_map.py --address 0x21d130 --source draft.cpp `
        --defsym-file draft.defsyms --transform addr-symbols

It is the working tool for functions above ~1 KB: fix the earliest divergence,
re-run, and watch the matched prefix grow without regressing later blocks.
"""

import argparse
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
import match_batch as mb  # noqa: E402


def instruction(block, address):
    return dump(block.hex(), address).strip().split('  ', 1)[-1]


def build_debug(source, entry, work, compiler, opt, defsyms):
    """Compile with line info and return (object, [(address, line)], source_name).

    The retail linker rejects the debug object ("relocations in generic ELF"),
    so the object is never linked: its line table is relative to the .text
    section, and shifting by the retail address gives the source line for any
    candidate word.  Debug information does not change code generation, and the
    non-debug build is the one compared.
    """
    obj = work / 'candidate-debug.o'
    try:
        subprocess.run(
            [str(compiler), '-c', opt, '-cwd', 'include',
             '-I' + str(source.parent), '-I' + str(source.parent.parent), '-g',
             '-o', str(obj), str(source)],
            check=True, timeout=120, stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL)
    except Exception:  # noqa: BLE001
        return None
    try:
        import dwarf1
        elf = Elf(str(obj))
        debug_indices = [i for i, name in enumerate(elf.names) if name == '.debug']
        stmt_list = None
        source_name = ''
        for index in debug_indices:
            data = elf.section_data(elf.sections[index])
            try:
                tag, _, values = dwarf1.record(data, 0)
            except Exception:  # noqa: BLE001
                continue
            if tag != 0x11:
                continue
            source_name = source_name or values.get(0x38) or ''
            if values.get(0x106) is not None:
                stmt_list = values[0x106]
                break
        if stmt_list is None:
            return None
        line_indices = [i for i, name in enumerate(elf.names) if name == '.line']
        if not line_indices:
            return None
        line_data = elf.section_data(elf.sections[line_indices[0]])
        rows = dwarf1.line_rows(line_data, stmt_list)
        text = [section for section in elf.sections
                if section[2] & 4 and section[5] > 0]
        base = min((section[3] for section in text), default=0)
        shift = int(entry['address'], 16) - base
        return obj, sorted((pc + shift, line, column) for pc, line, column in rows), \
            source_name
    except Exception:  # noqa: BLE001
        return None


def line_at(rows, address):
    best = None
    for pc, line, _ in rows:
        if pc <= address:
            best = line
        else:
            break
    return best


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--address', required=True)
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--defsym-file', type=Path)
    parser.add_argument('--transform', action='append', default=[])
    parser.add_argument('--toolchain', default='3.0')
    parser.add_argument('--opt', default='-O3')
    parser.add_argument('--first', type=int, default=8,
                        help='show this many divergences')
    parser.add_argument('--runs', type=int, default=8,
                        help='show this many of the longest matching runs')
    parser.add_argument('--matrix', action='store_true',
                        help='try every toolchain and optimisation set, keep the best coverage')
    parser.add_argument('--json-out', type=Path)
    parser.add_argument('--no-lines', action='store_true',
                        help='skip the -g build and the source line mapping')
    args = parser.parse_args(argv)

    retail = json.loads(lab.RETAIL.read_text(encoding='utf-8'))
    address = int(args.address, 16)
    entry = mb.load_entry(retail, address)
    if entry is None:
        raise SystemExit('address not in the retail table')
    defsyms = list(args.defsym)
    if args.defsym_file:
        defsyms += [line.strip() for line in
                    args.defsym_file.read_text(encoding='utf-8').splitlines()
                    if line.strip()]
    source_text = args.source.read_text(encoding='utf-8')
    text, extra = lab.apply_transforms(source_text, tuple(args.transform))
    defsyms += list(extra)
    work = DECOMP / 'build' / 'match-map' / ('0x%x' % address)
    work.mkdir(parents=True, exist_ok=True)
    source = work / 'candidate.cpp'
    source.write_text(text, encoding='utf-8')

    result = lab.compare(source, entry, work, lab.TOOLCHAINS[args.toolchain],
                         args.opt, tuple(defsyms))
    if args.matrix:
        import flag_probe
        scored = []
        for toolchain in lab.TOOLCHAINS:
            for optim, extra, label in flag_probe.FLAG_SETS:
                folder = work / ('m_%s_%s' % (toolchain, label))
                folder.mkdir(parents=True, exist_ok=True)
                attempt = lab.compare(source, entry, folder, lab.TOOLCHAINS[toolchain],
                                      optim, tuple(defsyms), extra)
                if attempt.get('ok'):
                    print('%s: MATCH on %s %s %s' % (entry['address'], toolchain,
                                                     optim, ' '.join(extra)))
                    if args.json_out:
                        args.json_out.write_text(json.dumps({
                            'address': entry['address'], 'name': entry['retail_name'],
                            'size': entry['size'], 'matched_words': int(entry['size']) // 4,
                            'total_words': int(entry['size']) // 4, 'percent': 100.0,
                            'toolchain': toolchain, 'opt': optim, 'flags': list(extra),
                        }, indent=1) + '\n', encoding='utf-8')
                    return 0
                if 'expected' not in attempt:
                    continue
                count = sum(1 for i in range(0, min(len(attempt['expected']),
                                                   len(attempt['actual'])), 4)
                            if attempt['expected'][i:i + 4] == attempt['actual'][i:i + 4])
                scored.append((count, toolchain, optim, extra, label, attempt))
        if scored:
            scored.sort(key=lambda item: -item[0])
            print('matrix (best 5):')
            for count, toolchain, optim, extra, label, _ in scored[:5]:
                print('  %-9s %-10s %d words' % (toolchain, label, count))
            count, toolchain, optim, extra, label, result = scored[0]
            args.toolchain, args.opt = toolchain, optim
    if result.get('ok'):
        print('%s: MATCH, %d bytes' % (entry['address'], entry['size']))
        return 0
    if 'expected' not in result:
        print('build failed:', result.get('error'))
        return 2

    expected = result['expected']
    actual = result['actual']
    total = min(len(expected), len(actual)) // 4
    matches = [expected[i:i + 4] == actual[i:i + 4] for i in range(0, total * 4, 4)]
    matched = sum(matches)

    lines = None
    source_name = ''
    if not args.no_lines:
        debug = build_debug(source, entry, work, lab.TOOLCHAINS[args.toolchain],
                            args.opt, tuple(defsyms))
        if debug:
            _, rows, source_name = debug
            lines = rows

    runs = []
    start = None
    for index, same in enumerate(matches):
        if same and start is None:
            start = index
        elif not same and start is not None:
            runs.append((index - start, start))
            start = None
    if start is not None:
        runs.append((len(matches) - start, start))
    runs.sort(reverse=True)

    print('%s %s (%d bytes)' % (entry['address'], entry['retail_name'], entry['size']))
    print('matched words: %d / %d (%.1f%%)' % (matched, total, 100.0 * matched / max(total, 1)))
    print('longest runs:')
    for length, start in runs[:args.runs]:
        print('  %4d words at +0x%03x (0x%x)' % (length, start * 4, address + start * 4))
    print('divergences:')
    shown = 0
    index = 0
    while index < total and shown < args.first:
        if matches[index]:
            index += 1
            continue
        begin = index
        while index < total and not matches[index]:
            index += 1
        print('  +0x%03x (0x%x..0x%x), %d word(s)' % (
            begin * 4, address + begin * 4, address + index * 4, index - begin))
        if lines:
            line = line_at(lines, address + begin * 4)
            if line:
                print('    source: %s:%d' % (source_name, line))
        for word in range(begin, min(index, begin + 4)):
            at = address + word * 4
            print('    %08x  retail %-24s candidate %s' % (
                at, instruction(expected[word * 4:word * 4 + 4], at),
                instruction(actual[word * 4:word * 4 + 4], at)))
        if index - begin > 4:
            print('    ... %d more' % (index - begin - 4))
        shown += 1

    if args.json_out:
        args.json_out.write_text(json.dumps({
            'address': entry['address'], 'name': entry['retail_name'], 'size': entry['size'],
            'matched_words': matched, 'total_words': total,
            'percent': round(100.0 * matched / max(total, 1), 2),
            'toolchain': args.toolchain, 'opt': args.opt,
            'runs': [{'words': length, 'offset': start * 4} for length, start in runs[:20]],
        }, indent=1) + '\n', encoding='utf-8')
    return 0 if matched == total else 1


if __name__ == '__main__':
    raise SystemExit(main())
