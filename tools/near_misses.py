"""List the closest worker builds and show an aligned R5900 diff for one.

    python -B decomp/tools/near_misses.py --limit 20
    python -B decomp/tools/near_misses.py --diff 0x26be70

Reads review.json from the run directory (default build/local-decomp-sweep).
"""

import argparse
import json
import sys
from pathlib import Path

from live_diff import PREFIX, instruction_diff
import match_lab as lab
from r5900 import disassemble


DECOMP = Path(__file__).resolve().parents[1]
DEFAULT_RUN = DECOMP / 'build' / 'local-decomp-sweep'


def best_rows(run):
    report = json.loads((run / 'review.json').read_text(encoding='utf-8'))
    return report.get('best_per_function', [])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--run', type=Path, default=DEFAULT_RUN)
    parser.add_argument('--limit', type=int, default=20)
    parser.add_argument('--diff', help='address to show the aligned diff for')
    parser.add_argument('--context', type=int, default=3,
                        help='unchanged instructions around each difference')
    args = parser.parse_args()
    rows = [row for row in best_rows(args.run) if row.get('best')]
    if not rows:
        sys.exit(f'no compiling builds in {args.run}')
    if args.diff:
        wanted = int(args.diff, 16)
        row = next((row for row in rows if int(row['address'], 16) == wanted), None)
        if row is None:
            sys.exit(f'{args.diff} has no compiling build')
        address, size = int(row['address'], 16), row['size']
        retail = lab.Elf(lab.ELF_PATH)
        expected = retail.loaded_bytes(address, size)
        actual = lab.Elf(row['best']['elf']).loaded_bytes(address, row['best']['actual_size'])
        objdump = PREFIX.with_name(PREFIX.name + 'objdump.exe')
        work = args.run / 'diff-work'
        work.mkdir(exist_ok=True)
        reference = disassemble(objdump, work, expected, address)
        candidate = disassemble(objdump, work, actual, address)
        print(f'{row["address"]}  {row["symbol"]}  {size:,} B  '
              f'{row["best"]["words"]} words off')
        print(f'source: {row["best"]["source"]}')
        print('\n'.join(instruction_diff(reference, candidate, args.context)))
        return
    rows.sort(key=lambda row: (row['best']['actual_size'] != row['size'],
                               row['best']['words'], row['size']))
    print(f'{"address":<10} {"words":>5} {"size":>10}  {"status":<10} symbol')
    for row in rows[:args.limit]:
        actual = row['best']['actual_size']
        size = f'{row["size"]:,}' if actual == row['size'] else f'{actual:,}/{row["size"]:,}'
        print(f'{row["address"]:<10} {row["best"]["words"]:>5} {size:>10}  '
              f'{row["status"]:<10} {row["symbol"]}')
    print(f'\n{len(rows):,} closest builds in {args.run}')


if __name__ == '__main__':
    main()
