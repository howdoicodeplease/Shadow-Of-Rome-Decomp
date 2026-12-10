"""Record the closest remaining drafts under the retail optimiser settings.

Runs each call-pipeline draft with 3.0b38 `-O3 -Cpp_exceptions=off -opt full`,
records the differing-byte count, and writes a ranked JSON list.  The closest
entries are the candidates for a transform search.

    python decomp/build/tco-test/diff_batch.py --folder decomp/build/call-pipeline/drafts-256
"""

import argparse
import concurrent.futures
import json
import sys
from pathlib import Path

sys.path.insert(0, 'decomp/tools')
import match_lab as lab  # noqa: E402
import match_batch as mb  # noqa: E402

MANIFEST = Path('decomp/config/retail-functions.json')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--folder', required=True)
    parser.add_argument('--out', required=True)
    parser.add_argument('--limit', type=int, default=0)
    args = parser.parse_args()
    folder = Path(args.folder)
    retail = json.loads(lab.RETAIL.read_text())
    registered = {int(entry['address'], 16) for entry in
                  json.loads(MANIFEST.read_text(encoding='utf-8'))['functions']}
    paths = [path for path in sorted(folder.glob('*.cpp'))
             if int(path.stem, 16) not in registered]
    if args.limit:
        paths = paths[:args.limit]
    work = Path('decomp/build/match-batch/diffs') / folder.name
    work.mkdir(parents=True, exist_ok=True)

    def try_one(path):
        address = int(path.stem, 16)
        entry = mb.load_entry(retail, address)
        if entry is None:
            return None
        side = path.with_suffix('.defsyms')
        defsyms = tuple(line.strip() for line in
                        side.read_text(encoding='utf-8').splitlines()
                        if line.strip()) if side.exists() else ()
        out = work / ('%x' % address)
        out.mkdir(parents=True, exist_ok=True)
        result = lab.compare(path, entry, out, lab.TOOLCHAINS['3.0b38'], '-O3',
                             defsyms,
                             extra_flags=('-Cpp_exceptions=off', '-opt', 'full'))
        return {'address': address, 'size': entry['size'], 'diff': result['diff'],
                'ok': result['ok'], 'symbol': entry['symbol'],
                'retail_name': entry.get('retail_name') or entry['symbol'].split('__')[0],
                'unit': entry.get('unit') or 'c_recovered.cpp',
                'source': str(path), 'defsyms': list(defsyms)}

    rows = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:
        for result in pool.map(try_one, paths):
            if result:
                rows.append(result)
    rows.sort(key=lambda r: (not r['ok'], r['diff']))
    Path(args.out).write_text(json.dumps(rows, indent=1) + '\n', encoding='utf-8')
    print('rows', len(rows), 'exact', sum(1 for r in rows if r['ok']))
    for row in rows[:25]:
        print('%#x %3d diff %d %s' % (row['address'], row['size'], row['diff'],
                                     row['retail_name']))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
