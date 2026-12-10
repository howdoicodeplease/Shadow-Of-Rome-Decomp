"""Check the pinned data sections of registered functions against retail.

The gate (run_matches.py) compares code bytes only.  A function built with
--rodata/--data/--sdata pinned at a retail address also emits that section's
contents, and a switch jump table or float constant there can differ while
every code word matches (0x1fc410 salvo_area_check: 138/138 words, but its
8-entry jump table at 0x49eb00 sent the cases to the wrong blocks).

For every registered entry whose command pins a data section, this rebuilds
the function from its registry command and compares each pinned section word
by word with retail.

usage: python -B tools/data_audit.py [--jobs N] [--address 0x...] [--report]
                                    [--known config/data-audit-known.json]
  --report   write build/data_audit.json
  --known    addresses already known to differ (fixed later by their owners);
             only other entries fail.  The gate runs with --known.
Exit 1 if an entry (not in --known) differs or does not build.
"""
import argparse
import concurrent.futures
import json
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import workbench as wb  # noqa: E402

DECOMP = HERE.parent
PINS = ('--rodata', '--data', '--sdata')


def pinned(command):
    config = {}
    for index, argument in enumerate(command):
        for pin in PINS:
            if argument == pin and index + 1 < len(command):
                config[pin[2:]] = command[index + 1]
            elif argument.startswith(pin + '='):
                config[pin[2:]] = argument[len(pin) + 1:]
    return config


def check(entry):
    variant = entry['variants'][0]
    config = pinned(variant['command'])
    source = (DECOMP / 'config' / variant['source']).resolve()
    with tempfile.TemporaryDirectory(prefix='data-audit-') as folder:
        output = Path(folder) / 'candidate.elf'
        arguments = [argument.replace('{source}', str(source))
                     .replace('{output}', str(output))
                     for argument in variant['command']]
        process = subprocess.run(arguments, cwd=str(DECOMP / 'config'),
                                 capture_output=True, text=True,
                                 errors='replace', timeout=600)
        if process.returncode or not output.is_file():
            return entry, None, 'build failed: ' + (process.stdout + process.stderr)[-300:]
        return entry, data_check(output, config), None


def data_check(elf_path, config):
    """siblings.data_check, but also for sections whose size is not a
    multiple of 4 (string tables): reads the retail range rounded up and
    compares only the built bytes."""
    from match import Elf
    image = Elf(str(elf_path))
    retail = wb.elf()
    bad = []
    for name, section in zip(image.names, image.sections):
        if not config.get(name.lstrip('.')) or section[5] == 0:
            continue
        address, size = section[3], section[5]
        built = image.section_data(section)
        try:
            original = retail.code(address, (size + 3) & ~3)[:size]
        except Exception:  # noqa: BLE001
            bad.append((name, address, None, None))
            continue
        for offset in range(0, size, 4):
            left = int.from_bytes(built[offset:offset + 4], 'little')
            right = int.from_bytes(original[offset:offset + 4], 'little')
            if left != right:
                bad.append((name, address + offset, left, right))
    return bad


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--jobs', type=int, default=4)
    parser.add_argument('--address', action='append')
    parser.add_argument('--report', action='store_true')
    parser.add_argument('--known')
    args = parser.parse_args()
    manifest = wb.load_json(wb.MANIFEST, {'functions': []})
    entries = [entry for entry in manifest['functions']
               if entry.get('variants') and pinned(entry['variants'][0]['command'])]
    wanted = set()
    if args.address:
        wanted = {int(value, 16) for value in args.address}
        entries = [entry for entry in entries if int(entry['address'], 16) in wanted]
    bad, errors = [], []
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool:
        for entry, diffs, error in pool.map(check, entries):
            name = '%s %s' % (entry['address'], entry.get('symbol', ''))
            if error:
                errors.append({'address': entry['address'], 'error': error})
                print('ERROR', name, error.splitlines()[-1] if error else '')
            elif diffs:
                bad.append({'address': entry['address'], 'symbol': entry.get('symbol'),
                            'diffs': [[section, '0x%x' % address,
                                       None if built is None else '0x%08x' % built,
                                       None if want is None else '0x%08x' % want]
                                      for section, address, built, want in diffs]})
                print('DATA', name, '%d word(s) differ, first at %s 0x%x'
                      % (len(diffs), diffs[0][0], diffs[0][1]))
    print('data_audit: %d pinned entries, %d differ, %d build errors'
          % (len(entries), len(bad), len(errors)))
    if args.report:
        (DECOMP / 'build' / 'data_audit.json').write_text(
            json.dumps({'checked': len(entries), 'bad': bad, 'errors': errors},
                       indent=1), encoding='utf-8')
    known = set()
    if args.known:
        known = {int(item['address'], 16) for item in
                 json.loads(Path(args.known).read_text(encoding='utf-8'))['functions']}
        differing = {int(item['address'], 16) for item in bad}
        for address in sorted(known - differing):
            if not args.address or address in wanted:
                print('KNOWN NOW OK 0x%x: drop it from %s' % (address, args.known))
    new = [item for item in bad if int(item['address'], 16) not in known]
    for item in new:
        print('NEW DATA MISMATCH', item['address'], item['symbol'])
    return 1 if new or errors else 0


if __name__ == '__main__':
    raise SystemExit(main())
