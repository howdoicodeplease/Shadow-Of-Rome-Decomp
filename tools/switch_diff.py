"""Compare R5900 jump-table cases by opcode and verify relocated branch targets."""

import argparse
from collections import defaultdict
from itertools import zip_longest
import json
from pathlib import Path
import struct

from match import Elf


BRANCHES = frozenset((1, 4, 5, 6, 7, 20, 21, 22, 23))


def number(text):
    return int(text, 0)


def pair(text):
    left, right = text.split(':', 1)
    return number(left), number(right)


def table_cases(elf, address, size, table, count, limit=None):
    targets = struct.unpack(f'<{count}I', elf.loaded_bytes(table, count * 4))
    end = address + size if limit is None else limit
    if not address < end <= address + size or not all(
        address <= target < end and target % 4 == 0 for target in targets
    ):
        raise ValueError('jump table contains an unaligned or out-of-range target')
    starts = sorted(set(targets))
    blocks = {}
    for start, stop in zip(starts, [*starts[1:], end]):
        code = elf.loaded_bytes(start, stop - start)
        blocks[start] = list(struct.unpack(f'<{len(code) // 4}I', code))
    return targets, blocks


def branch_destination(word, address):
    opcode = word >> 26
    if (opcode in BRANCHES or
            (16 <= opcode <= 19 and ((word >> 21) & 31) == 8)):
        immediate = word & 0xffff
        if immediate >= 0x8000:
            immediate -= 0x10000
        return address + 4 + immediate * 4
    return None


def trim_padding(code):
    end = len(code)
    while end and code[end - 1] == 0:
        end -= 1
    if end and end < len(code):
        last = code[end - 1]
        if branch_destination(last, 0) is not None or last >> 26 in (2, 3) or (
                last >> 26 == 0 and last & 63 in (8, 9)):
            end += 1
    return code[:end]


def compare_case(retail, candidate, left, right, counterparts):
    exact = retail == candidate
    retail = trim_padding(retail)
    candidate = trim_padding(candidate)
    changes = []
    unknown = []
    for index, (expected, actual) in enumerate(zip_longest(retail, candidate)):
        if expected is None or actual is None:
            changes.append(index)
            continue
        expected_target = branch_destination(expected, left + index * 4)
        actual_target = branch_destination(actual, right + index * 4)
        if expected_target is None or actual_target is None:
            if expected != actual:
                changes.append(index)
            continue
        if expected >> 16 != actual >> 16:
            changes.append(index)
        elif expected_target == left + (actual_target - right) and (
                left <= expected_target < left + 4 * len(retail) and
                right <= actual_target < right + 4 * len(candidate)):
            continue
        elif expected_target in counterparts:
            if actual_target not in counterparts[expected_target]:
                changes.append(index)
        else:
            unknown.append(dict(word=index, retail=hex(expected_target), candidate=hex(actual_target)))
    return dict(exact_bytes=exact, verified=not changes and not unknown,
                retail_words=len(retail), candidate_words=len(candidate),
                differences=changes, unresolved_branches=unknown)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('retail', type=Path)
    parser.add_argument('candidate', type=Path)
    parser.add_argument('--address', type=number, required=True)
    parser.add_argument('--size', type=number, required=True)
    parser.add_argument('--symbol', required=True)
    parser.add_argument('--table', type=number, required=True)
    parser.add_argument('--candidate-table', type=number)
    parser.add_argument('--count', type=number, required=True)
    parser.add_argument('--first', type=number, default=0)
    parser.add_argument('--case-end', type=pair, metavar='RETAIL:CANDIDATE',
                        help='optional end of case bodies, before shared exit code')
    parser.add_argument('--anchor', type=pair, action='append', default=[],
                        metavar='RETAIL:CANDIDATE', help='corresponding shared branch destinations')
    parser.add_argument('--json', type=Path, required=True)
    args = parser.parse_args()
    retail, candidate = Elf(args.retail), Elf(args.candidate)
    entry, size = candidate.function(args.symbol)
    retail_end, candidate_end = args.case_end or (None, None)
    left, retail_blocks = table_cases(
        retail, args.address, args.size, args.table, args.count, retail_end)
    right, candidate_blocks = table_cases(
        candidate, entry, size, args.candidate_table or args.table, args.count, candidate_end)
    counterparts = defaultdict(set)
    for source, dest in [*zip(left, right), *args.anchor]:
        counterparts[source].add(dest)
    rows = [dict(opcode=hex(args.first + index), retail=hex(source), candidate=hex(dest),
                 **compare_case(retail_blocks[source], candidate_blocks[dest], source, dest, counterparts))
            for index, (source, dest) in enumerate(zip(left, right))]
    verified = sum(row['verified'] for row in rows)
    report = dict(entries=args.count, verified=verified,
                  exact_bytes=sum(row['exact_bytes'] for row in rows),
                  unresolved_entries=sum(bool(row['unresolved_branches']) for row in rows), cases=rows)
    args.json.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(f'{verified}/{args.count} case entries verified after checking branch destinations')


if __name__ == '__main__':
    main()
