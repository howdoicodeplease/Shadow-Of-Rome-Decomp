"""Try every call-pipeline draft with the retail optimiser settings.

The division-strength-reduction pass only runs with `-opt full`.  Many drafts
that were words away under plain `-O3` match exactly with it.

    python decomp/build/tco-test/optfull_batch.py [--dry-run] [--limit N]
"""

import argparse
import concurrent.futures
import json
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, 'decomp/tools')
import match_lab as lab  # noqa: E402
import match_batch as mb  # noqa: E402

FOLDER = Path('decomp/build/call-pipeline/drafts-256')
WORK = Path('decomp/build/match-batch/optfull-all')
MANIFEST = Path('decomp/config/retail-functions.json')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--dry-run', action='store_true')
    parser.add_argument('--limit', type=int, default=0)
    parser.add_argument('--folder', default=str(FOLDER))
    args = parser.parse_args()
    folder = Path(args.folder)
    retail = json.loads(lab.RETAIL.read_text())
    registered = {int(entry['address'], 16) for entry in
                  json.loads(MANIFEST.read_text(encoding='utf-8'))['functions']}
    paths = [path for path in sorted(folder.glob('*.cpp'))
             if int(path.stem, 16) not in registered]
    if args.limit:
        paths = paths[:args.limit]
    WORK.mkdir(parents=True, exist_ok=True)

    def try_one(path):
        address = int(path.stem, 16)
        entry = mb.load_entry(retail, address)
        if entry is None:
            return None
        side = path.with_suffix('.defsyms')
        defsyms = tuple(line.strip() for line in
                        side.read_text(encoding='utf-8').splitlines()
                        if line.strip()) if side.exists() else ()
        out = WORK / ('%x' % address)
        out.mkdir(parents=True, exist_ok=True)
        result = lab.compare(path, entry, out, lab.TOOLCHAINS['3.0b38'], '-O3',
                             defsyms,
                             extra_flags=('-Cpp_exceptions=off', '-opt', 'full'))
        if not result['ok']:
            return None
        return {'address': address, 'size': entry['size'],
                'symbol': entry['symbol'], 'unit': entry.get('unit') or 'c_recovered.cpp',
                'retail_name': entry.get('retail_name') or entry['symbol'].split('__')[0],
                'source': str(path), 'defsyms': list(defsyms)}

    matches = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:
        for result in pool.map(try_one, paths):
            if result:
                matches.append(result)
                print('MATCH %#x %s' % (result['address'], result['retail_name']))
    print('matches', len(matches), 'of', len(paths))
    Path('decomp/build/optfull-matches.json').write_text(
        json.dumps(matches, indent=1) + '\n', encoding='utf-8')
    if args.dry_run:
        return
    for match in matches:
        unit = Path(match['unit']).stem
        target_dir = Path('decomp/src') / unit
        target_dir.mkdir(parents=True, exist_ok=True)
        target = target_dir / ('%x_%s.cpp' % (match['address'], match['retail_name']))
        shutil.copyfile(match['source'], target)
        command = [
            'python', 'decomp/tools/register_function.py',
            '--address', '0x%x' % match['address'],
            '--size', str(match['size']),
            '--symbol', match['symbol'],
            '--source', 'src/%s/%s' % (unit, target.name),
            '--flag=-Cpp_exceptions=off',
            '--flag=-sdatathreshold=0',
            '--flag=-opt', '--flag=full',
        ]
        for definition in match['defsyms']:
            command += ['--defsym', definition]
        run = subprocess.run(command, capture_output=True, text=True)
        tail = (run.stdout or run.stderr).strip().splitlines()
        print('%#x %s -> %s' % (match['address'], match['retail_name'],
                                tail[-1] if tail else 'no output'))


if __name__ == '__main__':
    main()
