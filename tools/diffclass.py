"""Classify word-level differences between a build and the retail function.

The point is to stop re-reading the same disassembly: every mismatch is put in
a named bucket (register allocation, member offset, gp symbol, delay slot,
ternary polarity, ...) and annotated with the source-shape lever that usually
fixes it.

    python decomp/tools/diffclass.py --address 0x3818f0 \
        --candidate decomp/build/tmp/emf2-normal/walk.elf --symbol emf6_normal_walk__FP15classEMNPC_CORE

    python decomp/tools/diffclass.py --address 0x381b80 \
        --source decomp/build/tmp/standup.cpp --like 0x381b80 --defsym ...

    python decomp/tools/diffclass.py --pair 0x0045102a:0x0045102b --pair ...

With --source the candidate is built first with workbench.build_score, so the
same command also serves as a one-shot near-miss report.
"""

from __future__ import annotations

import argparse
import collections
import difflib
import json
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402

REG = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3',
       't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
       's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7',
       't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']

FUNDAMENTAL = {0x14: 'void', 0x03: 'uchar', 0x05: 'short', 0x08: 'int'}
SPECIAL_NAMES = {
    0x00: 'sll', 0x02: 'srl', 0x03: 'sra', 0x04: 'sllv', 0x06: 'srlv',
    0x07: 'srav', 0x08: 'jr', 0x09: 'jalr', 0x0a: 'movz', 0x0b: 'movn',
    0x0c: 'syscall', 0x0d: 'break', 0x0f: 'sync', 0x10: 'mfhi',
    0x11: 'mthi', 0x12: 'mflo', 0x13: 'mtlo', 0x18: 'mult', 0x19: 'multu',
    0x1a: 'div', 0x1b: 'divu', 0x20: 'add', 0x21: 'addu', 0x22: 'sub',
    0x23: 'subu', 0x24: 'and', 0x25: 'or', 0x26: 'xor', 0x27: 'nor',
    0x2a: 'slt', 0x2b: 'sltu', 0x2d: 'daddu', 0x2c: 'dadd', 0x2e: 'dsub',
    0x2f: 'dsubu', 0x3c: 'dsll32', 0x3e: 'dsrl32', 0x3f: 'dsra32',
}
BRANCH_NAMES = {
    0x04: 'beq', 0x05: 'bne', 0x06: 'blez', 0x07: 'bgtz',
    0x01: 'regimm', 0x14: 'beql', 0x15: 'bnel', 0x16: 'blezl', 0x17: 'bgtzl',
}
MEMORY_NAMES = {
    0x20: 'lb', 0x24: 'lbu', 0x21: 'lh', 0x25: 'lhu', 0x23: 'lw',
    0x27: 'lwu', 0x1b: 'ld', 0x28: 'sb', 0x29: 'sh', 0x2b: 'sw',
    0x3f: 'sd', 0x1e: 'lq', 0x1a: 'sq', 0x26: 'lwl', 0x2a: 'lwr',
    0x22: 'lwl', 0x2e: 'swl', 0x2d: 'swr',
}

HINTS = {
    'ternary': 'ternary polarity: try `(x != 0 ? A : B)` and '
               '`(x == 0 ? B : A)`; MWCC picks movz vs movn from the form',
    'boolean': 'boolean canonicalisation: 3.0b38 folds `cond ? 0 : 1` to '
               'sltu+xori; the 2005 compiler emits movz.  Try the '
               '`(x == 1) != 0 || ...` form or a bool local',
    'or-add': 'use `+` instead of `|` (or the reverse); unsigned index '
              'arithmetic often chooses the other opcode',
    'add-width': 'pointer vs integer arithmetic width: cast the intermediate '
                 'to int or make one operand a pointer',
    'load-width': 'member signedness/width: char vs int, lb vs lbu, lw vs ld',
    'store-width': 'store width: check the declared member/local type',
    'member-offset': 'struct member offset: use the recovered class layout '
                     'instead of a raw `(char *)base + N` access',
    'frame': 'stack frame layout: local declaration order/sizes, or an '
             '`int[4]` scratch local to pin the frame',
    'gp': 'gp-relative global: wrong --defsym value, or the object needs '
          '`__attribute__((section(".sdata")))`',
    'absolute': 'absolute address: fix --defsym, or force %hi/%lo with '
                '`__attribute__((section(".data")))`',
    'delay': 'delay-slot fill/scheduling: move the store or assignment before '
             'the call; try declaration order',
    'layout': 'basic-block layout: switch case order, `break` vs `return` '
              'funnel, or branch polarity',
    'allocation': 'register allocation: declaration order, operand '
                  'commutativity, or a temporary local',
    'scheduling': 'instruction scheduling: same instruction multiset, '
                  'different order; try declaration order and store-before-call',
    'constant': 'constant materialisation: check the literal, frame number or '
                'table index; try a signed/unsigned variant',
    'branch': 'branch polarity/target: invert the condition or reorder the '
              'arms; a pad `asm("nop")` may be needed for alignment',
    'undecoded': 'undecoded word: inspect the raw encoding',
}


def reg(number):
    return REG[number] if 0 <= number < 32 else 'r%d' % number


def opname(info):
    op = info['op']
    if op == 0:
        return SPECIAL_NAMES.get(info['fn'], 'special_%02x' % info['fn'])
    if op in MEMORY_NAMES:
        return MEMORY_NAMES[op]
    if op in BRANCH_NAMES:
        return BRANCH_NAMES[op]
    if op == 2:
        return 'j'
    if op == 3:
        return 'jal'
    if op == 0x0f:
        return 'lui'
    if op in (0x08, 0x09):
        return 'addiu' if op == 0x09 else 'addi'
    if op in (0x0c, 0x0d):
        return 'andi' if op == 0x0c else 'ori'
    if op in (0x0e,):
        return 'xori'
    if op == 0x0a:
        return 'slti'
    if op == 0x0b:
        return 'sltiu'
    if op in (0x18, 0x19):
        return 'daddiu' if op == 0x19 else 'daddi'
    if op in (0x10, 0x11, 0x12, 0x13):
        return 'cop%d' % (op - 0x10)
    return 'op_%02x' % op


def shape(info):
    """Mnemonic-only key used to align the two instruction streams."""
    name = opname(info)
    if info['op'] == 0x01:
        name += '_%d' % ((info['rt'] >> 0) & 0x1f)
    return name


def align(expected, actual):
    """Return edit blocks (equal/replace/delete/insert) over word lists."""
    left = [shape(wb.word_fields(word)) for word in expected]
    right = [shape(wb.word_fields(word)) for word in actual]
    matcher = difflib.SequenceMatcher(None, left, right, autojunk=False)
    return matcher.get_opcodes()


def classify_pair(expected_word, actual_word, address=0):
    e = wb.word_fields(expected_word)
    a = wb.word_fields(actual_word)
    if e['word'] == a['word']:
        return {'kind': 'exact', 'hint': ''}
    if (expected_word & 0xfc00ffff) == (actual_word & 0xfc00ffff) == (
            (e['rd'] << 11) | 0x21) and (e['rs'], e['rt']) == (a['rt'], a['rs']):
        return {'kind': 'addu-input-order',
                'hint': 'Try materializing the base and index separately before adding them',
                'detail': 'same destination and effective address, reversed input fields'}
    if 0 in (expected_word, actual_word):
        word = expected_word or actual_word
        rs, rt = (word >> 21) & 31, (word >> 16) & 31
        if word >> 26 == 9 and rs == rt and word & 0xffff == 0:
            return {'kind': 'no-op-encoding',
                    'hint': 'Check padding placement and the original instruction encoding',
                    'detail': 'plain nop versus addiu of zero into the same register'}
    if e['word'] == 0:
        return {'kind': 'delay', 'hint': HINTS['delay'],
                'detail': 'retail nop, build emits an instruction'}
    if a['word'] == 0:
        return {'kind': 'delay', 'hint': HINTS['delay'],
                'detail': 'build nop, retail emits an instruction'}

    if e['op'] != a['op']:
        # load/store width or signedness
        if e['op'] in MEMORY_NAMES and a['op'] in MEMORY_NAMES:
            if (e['rs'], e['simm']) == (a['rs'], a['simm']):
                if e['op'] in (0x28, 0x29, 0x2b, 0x3f, 0x1a):
                    return {'kind': 'store-width', 'hint': HINTS['store-width'],
                            'detail': '%s -> %s' % (MEMORY_NAMES[e['op']],
                                                    MEMORY_NAMES[a['op']])}
                return {'kind': 'load-width', 'hint': HINTS['load-width'],
                        'detail': '%s -> %s' % (MEMORY_NAMES[e['op']],
                                                MEMORY_NAMES[a['op']])}
            return {'kind': 'allocation', 'hint': HINTS['allocation'],
                    'detail': 'load/store base differs'}
        if (e['op'] in BRANCH_NAMES and a['op'] in BRANCH_NAMES):
            return {'kind': 'branch', 'hint': HINTS['branch'],
                    'detail': '%s -> %s' % (opname(e), opname(a))}
        if (e['op'], a['op']) in ((0x0f, 0x0f),):
            pass
        # lui/addiu versus ori/addiu address construction
        if e['op'] == 0x0f or a['op'] == 0x0f:
            return {'kind': 'absolute', 'hint': HINTS['absolute'],
                    'detail': '%s vs %s' % (opname(e), opname(a))}
        if e['op'] in (0x08, 0x09, 0x18, 0x19) and a['op'] in (0x08, 0x09, 0x18, 0x19):
            return {'kind': 'constant', 'hint': HINTS['constant'],
                    'detail': '%s vs %s' % (opname(e), opname(a))}
        return {'kind': 'opcode', 'hint': '',
                'detail': '%s vs %s' % (opname(e), opname(a))}

    # same opcode
    if e['op'] == 0:
        pair = {e['fn'], a['fn']}
        if pair == {0x0a, 0x0b}:
            return {'kind': 'ternary', 'hint': HINTS['ternary'],
                    'detail': 'movz vs movn'}
        if pair == {0x2b, 0x0e}:
            return {'kind': 'boolean', 'hint': HINTS['boolean'],
                    'detail': 'sltu vs xori'}
        if pair == {0x21, 0x25}:
            return {'kind': 'or-add', 'hint': HINTS['or-add'],
                    'detail': 'addu vs or'}
        if pair == {0x21, 0x2d}:
            return {'kind': 'add-width', 'hint': HINTS['add-width'],
                    'detail': 'addu vs daddu'}
        if pair == {0x00, 0x25}:
            return {'kind': 'or-add', 'hint': HINTS['or-add'],
                    'detail': 'move vs or'}
        if e['fn'] != a['fn']:
            return {'kind': 'opcode', 'hint': '',
                    'detail': '%s vs %s' % (opname(e), opname(a))}
        same_fields = (e['rs'] == a['rs'] and e['rt'] == a['rt'] and
                       e['rd'] == a['rd'])
        if e['fn'] in (0x00, 0x02, 0x03) and e['sa'] != a['sa']:
            return {'kind': 'constant', 'hint': HINTS['constant'],
                    'detail': 'shift amount %d vs %d' % (e['sa'], a['sa'])}
        if same_fields and e['sa'] == a['sa']:
            return {'kind': 'exact-fields', 'hint': '', 'detail': ''}
        return {'kind': 'allocation', 'hint': HINTS['allocation'],
                'detail': 'register assignment differs'}

    if e['op'] in MEMORY_NAMES:
        if e['rs'] == a['rs']:
            if e['simm'] != a['simm']:
                base = reg(e['rs'])
                if base == 'sp':
                    return {'kind': 'frame', 'hint': HINTS['frame'],
                            'detail': 'stack offset %d vs %d' % (e['simm'], a['simm'])}
                if base == 'gp':
                    return {'kind': 'gp', 'hint': HINTS['gp'],
                            'detail': 'gp offset %d vs %d' % (e['simm'], a['simm'])}
                return {'kind': 'member-offset', 'hint': HINTS['member-offset'],
                        'detail': 'offset %d vs %d from %s' % (
                            e['simm'], a['simm'], base)}
            if e['rt'] != a['rt']:
                return {'kind': 'allocation', 'hint': HINTS['allocation'],
                        'detail': 'destination register differs'}
            return {'kind': 'opcode', 'hint': '', 'detail': 'memory operand differs'}
        if e['rt'] == a['rt'] and e['simm'] == a['simm']:
            return {'kind': 'allocation', 'hint': HINTS['allocation'],
                    'detail': 'base register differs'}
        return {'kind': 'member-offset', 'hint': HINTS['member-offset'],
                'detail': 'base/offset differ'}

    if e['op'] in BRANCH_NAMES:
        if e['op'] == a['op'] and e['simm'] == a['simm'] and e['rs'] == a['rs'] and e['rt'] == a['rt']:
            return {'kind': 'exact-fields', 'hint': '', 'detail': ''}
        if e['op'] == a['op'] and e['simm'] != a['simm']:
            return {'kind': 'layout', 'hint': HINTS['layout'],
                    'detail': 'branch target differs'}
        return {'kind': 'branch', 'hint': HINTS['branch'],
                'detail': 'branch operands/target differ'}

    if e['op'] == 0x0f:
        return {'kind': 'absolute', 'hint': HINTS['absolute'],
                'detail': 'lui 0x%04x vs 0x%04x' % (e['imm'], a['imm'])}

    if e['op'] in (0x08, 0x09, 0x18, 0x19, 0x0c, 0x0d, 0x0e, 0x0a, 0x0b):
        if e['rs'] == a['rs'] and e['rt'] == a['rt']:
            return {'kind': 'constant', 'hint': HINTS['constant'],
                    'detail': 'immediate %d vs %d' % (e['simm'], a['simm'])}
        return {'kind': 'allocation', 'hint': HINTS['allocation'],
                'detail': 'immediate/register differs'}

    if e['op'] in (2, 3):
        return {'kind': 'layout', 'hint': HINTS['layout'],
                'detail': 'jump target/call differs'}

    if e['op'] in (0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37):
        return {'kind': 'constant', 'hint': HINTS['constant'],
                'detail': 'cache/float operation differs'}

    return {'kind': 'opcode', 'hint': '', 'detail': '%s operands differ' % opname(e)}


def compare_code(expected, actual, address=0, *, limit=200):
    expected_words = [int.from_bytes(expected[i:i + 4], 'little')
                      for i in range(0, len(expected) - 3, 4)]
    actual_words = [int.from_bytes(actual[i:i + 4], 'little')
                    for i in range(0, len(actual) - 3, 4)]
    blocks = align(expected_words, actual_words)
    exact = 0
    categories = collections.Counter()
    rows = []
    for tag, i1, i2, j1, j2 in blocks:
        if tag == 'equal':
            for offset in range(i2 - i1):
                ew = expected_words[i1 + offset]
                aw = actual_words[j1 + offset]
                if ew == aw:
                    exact += 1
                else:
                    info = classify_pair(ew, aw, address + (i1 + offset) * 4)
                    categories[info['kind']] += 1
                    if len(rows) < limit:
                        rows.append({
                            'address': address + (i1 + offset) * 4,
                            'expected': ew, 'actual': aw,
                            'expected_text': wb.instruction_text(ew),
                            'actual_text': wb.instruction_text(aw),
                            **info,
                        })
        elif tag == 'replace':
            for offset in range(max(i2 - i1, j2 - j1)):
                if i1 + offset < i2 and j1 + offset < j2:
                    ew = expected_words[i1 + offset]
                    aw = actual_words[j1 + offset]
                    info = classify_pair(ew, aw, address + (i1 + offset) * 4)
                    categories[info['kind']] += 1
                    if len(rows) < limit:
                        rows.append({
                            'address': address + (i1 + offset) * 4,
                            'expected': ew, 'actual': aw,
                            'expected_text': wb.instruction_text(ew),
                            'actual_text': wb.instruction_text(aw),
                            **info,
                        })
                elif i1 + offset < i2:
                    ew = expected_words[i1 + offset]
                    categories['deleted'] += 1
                    if len(rows) < limit:
                        rows.append({
                            'address': address + (i1 + offset) * 4,
                            'expected': ew, 'actual': None,
                            'expected_text': wb.instruction_text(ew),
                            'actual_text': '',
                            'kind': 'deleted', 'hint': HINTS['scheduling'],
                            'detail': 'retail word missing from build',
                        })
                else:
                    aw = actual_words[j1 + offset]
                    categories['inserted'] += 1
                    if len(rows) < limit:
                        rows.append({
                            'address': address + (j1 + offset) * 4,
                            'expected': None, 'actual': aw,
                            'expected_text': '',
                            'actual_text': wb.instruction_text(aw),
                            'kind': 'inserted', 'hint': HINTS['scheduling'],
                            'detail': 'build word absent from retail',
                        })
        elif tag == 'delete':
            for offset in range(i2 - i1):
                ew = expected_words[i1 + offset]
                categories['deleted'] += 1
                if len(rows) < limit:
                    rows.append({
                        'address': address + (i1 + offset) * 4,
                        'expected': ew, 'actual': None,
                        'expected_text': wb.instruction_text(ew),
                        'actual_text': '',
                        'kind': 'deleted', 'hint': HINTS['scheduling'],
                        'detail': 'retail word missing from build',
                    })
        elif tag == 'insert':
            for offset in range(j2 - j1):
                aw = actual_words[j1 + offset]
                categories['inserted'] += 1
                if len(rows) < limit:
                    rows.append({
                        'address': address + (j1 + offset) * 4,
                        'expected': None, 'actual': aw,
                        'expected_text': '',
                        'actual_text': wb.instruction_text(aw),
                        'kind': 'inserted', 'hint': HINTS['scheduling'],
                        'detail': 'build word absent from retail',
                    })

    # Adjacent swap is much more informative than a bucket of allocations.
    for index in range(len(rows) - 1):
        first, second = rows[index], rows[index + 1]
        if (first.get('kind') == 'allocation' and second.get('kind') == 'allocation'
                and first.get('actual') == second.get('expected')
                and first.get('expected') == second.get('actual')):
            first['kind'] = second['kind'] = 'scheduling'
            first['hint'] = second['hint'] = HINTS['scheduling']
            first['detail'] = second['detail'] = 'adjacent instructions swapped'

    summary = {
        'exact': exact,
        'retail_words': len(expected_words),
        'build_words': len(actual_words),
        'mismatched': sum(categories.values()),
        'categories': dict(categories.most_common()),
        'rows': rows,
    }
    if len(expected_words) == len(actual_words):
        if collections.Counter(expected_words) == collections.Counter(actual_words):
            summary['verdict'] = 'pure scheduling / same word multiset'
        elif [wb.word_fields(word)['text'] for word in expected_words] == [
                wb.word_fields(word)['text'] for word in actual_words]:
            summary['verdict'] = 'same instructions, different encodings'
        else:
            summary['verdict'] = 'code shape differs'
    else:
        summary['verdict'] = 'size differs by %d words' % (
            len(actual_words) - len(expected_words))
    return summary


def format_summary(summary, *, max_rows=40, show_hints=True):
    lines = []
    lines.append('exact %d / retail %d words; build %d words; %s' % (
        summary['exact'], summary['retail_words'], summary['build_words'],
        summary['verdict']))
    if summary['categories']:
        lines.append('buckets: ' + ', '.join(
            '%s=%d' % item for item in summary['categories'].items()))
    shown_hints = set()
    for row in summary['rows'][:max_rows]:
        expected = row['expected_text'] or '-'
        actual = row['actual_text'] or '-'
        lines.append('  %08x  %-10s  retail %-38s build %s' % (
            row['address'] % (1 << 32), row['kind'], expected, actual))
        if show_hints and row.get('hint') and row['kind'] not in shown_hints:
            shown_hints.add(row['kind'])
            lines.append('             -> %s' % row['hint'])
        elif show_hints and row.get('detail') and row['kind'] not in shown_hints:
            shown_hints.add(row['kind'])
            lines.append('             -> %s' % row['hint'])
    return '\n'.join(lines)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--address', required=True,
                        help='retail function address')
    parser.add_argument('--size', type=lambda value: int(value, 0))
    parser.add_argument('--symbol')
    parser.add_argument('--candidate', type=Path,
                        help='candidate ELF to inspect')
    parser.add_argument('--source', type=Path,
                        help='build this source first')
    parser.add_argument('--like', help='copy build config from this manifest address')
    parser.add_argument('--opt', default=None)
    parser.add_argument('--compiler', type=Path, default=None)
    parser.add_argument('--flag', action='append', default=[])
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--gp')
    parser.add_argument('--rodata')
    parser.add_argument('--sdata')
    parser.add_argument('--max-rows', type=int, default=40)
    parser.add_argument('--json', action='store_true')
    parser.add_argument('--pair', action='append', default=[],
                        help='expected:actual hex word pair, repeatable')
    args = parser.parse_args(argv)

    address = int(args.address, 0)
    function = wb.resolve(address, quiet=True)
    if args.size:
        function['size'] = args.size
    if args.symbol:
        function['symbol'] = args.symbol

    if args.pair:
        expected = b''.join(int(item.split(':')[0], 0).to_bytes(4, 'little')
                            for item in args.pair)
        actual = b''.join(int(item.split(':')[1], 0).to_bytes(4, 'little')
                          for item in args.pair)
        summary = compare_code(expected, actual, address)
    elif args.source:
        config = wb.default_config(args.like) if args.like else wb.default_config()
        config['opt'] = args.opt or config['opt']
        if args.compiler:
            config['compiler'] = args.compiler
        if args.flag:
            config['flags'] = list(args.flag)
        if args.defsym:
            config['defsyms'] = list(args.defsym)
        config['gp'] = args.gp or config.get('gp')
        config['rodata'] = args.rodata or config.get('rodata')
        config['sdata'] = args.sdata or config.get('sdata')
        result = wb.build_score(args.source, function, config,
                                work=wb.MUTATE / ('diff-%x' % address))
        if result.get('error'):
            print('BUILD FAIL', result['error'])
            return 2
        summary = compare_code(result['expected'], result['actual'], address,
                               limit=args.max_rows)
        summary['build'] = {
            'candidate_size': result['candidate_size'],
            'expected_size': result['expected_size'],
            'diff': result['diff'],
        }
    elif args.candidate:
        image = wb.Elf(str(args.candidate))
        symbol = args.symbol or function['symbol']
        try:
            got, got_size = image.function(symbol)
        except Exception:
            names = image.functions_at(address)
            if not names:
                raise SystemExit('candidate has no function at %s' % wb.hexaddr(address))
            got, got_size = image.function(names[0])
        available = min(got_size, function['size'],
                        wb.executable_available(image, got)) & ~3
        summary = compare_code(wb.retail_code(address, available),
                               image.code(got, available), address,
                               limit=args.max_rows)
    else:
        raise SystemExit('give --candidate, --source or --pair')

    if args.json:
        print(json.dumps(summary, indent=1))
    else:
        print(format_summary(summary, max_rows=args.max_rows))
    return 0 if summary['mismatched'] == 0 and summary['retail_words'] == summary['build_words'] else 1


if __name__ == '__main__':
    raise SystemExit(main())
