import argparse
import json
import shutil
import subprocess
import sys
from pathlib import Path


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('diffs')
    parser.add_argument('addresses', nargs='+')
    parser.add_argument('--extra', action='append', default=[])
    parser.add_argument('--dry-run', action='store_true')
    args = parser.parse_args()
    rows = json.loads(Path(args.diffs).read_text())
    for token in args.addresses:
        address = int(token, 16)
        row = next(r for r in rows if r['address'] == address)
        unit = Path(row['unit']).stem
        target_dir = Path('decomp/src') / unit
        target_dir.mkdir(parents=True, exist_ok=True)
        target = target_dir / ('%x_%s.cpp' % (address, row['retail_name']))
        shutil.copyfile(row['source'], target)
        command = [
            'python', 'decomp/tools/register_function.py',
            '--address', '0x%x' % address, '--size', str(row['size']),
            '--symbol', row['symbol'], '--source', 'src/%s/%s' % (unit, target.name),
            '--flag=-Cpp_exceptions=off', '--flag=-sdatathreshold=0',
            '--flag=-opt', '--flag=full',
        ]
        for definition in list(row['defsyms']) + list(args.extra):
            command += ['--defsym', definition]
        if args.dry_run:
            command.append('--dry-run')
        run = subprocess.run(command, capture_output=True, text=True)
        tail = (run.stdout or run.stderr).strip().splitlines()
        print('%#x %s -> %s' % (address, row['retail_name'],
                                tail[-1] if tail else 'no output'))


if __name__ == '__main__':
    main()
