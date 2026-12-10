#!/usr/bin/env python3
"""asm_bulk.py -- bulk-transcribe C-impossible ranges into the asm corpus.

The blocker report (`decomp/build/family-report.json`) classifies the remaining
ranges by why C cannot express them: `copy16_lq_sq`, `cop2`, `gp_dispatcher`.
This tool selects those ranges, emits the corpus' `.word`-per-instruction
source, and either verifies a staged pilot (default) or appends the entries to
`decomp/config/asm-functions.json` with `--add`.

    python decomp/tools/asm_bulk.py --blocked copy16_lq_sq --limit 20
    python decomp/tools/asm_bulk.py --blocked copy16_lq_sq --add --limit 0

Pilot mode writes under decomp/build/asm-pilot and never edits the manifest.
It assembles, links at the retail address and compares every range.  --add
writes decomp/src/asm/<addr>_<symbol>.s, backs up the manifest and appends the
entries; run asm_verify.py and metrics.py afterwards.

This is transcription, not C decompilation: it only counts in the combined
assembly metric.  It is the intended path for ranges where every local C form
loses a byte-exact detail (the lq/sq materialisation fold, COP2 macros, gp
dispatch tail jumps).
"""

from __future__ import annotations

import argparse
import concurrent.futures
import json
import os
import re
import shutil
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
ROOT = DECOMP.parent
BUILD = DECOMP / 'build'
ASM_DIR = DECOMP / 'src' / 'asm'
ASM_MANIFEST = DECOMP / 'config' / 'asm-functions.json'
C_MANIFEST = DECOMP / 'config' / 'retail-functions.json'
FAMILY = BUILD / 'family-report.json'
RANGES = BUILD / 'retail-functions.json'
ELF_PATH = ROOT / 'SLES_529.50'

sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(BUILD))
import asm_verify  # noqa: E402
from match import Elf  # noqa: E402


def safe_symbol(address: int) -> str:
    return 'asm_%08x' % address


def source_text(address: int, size: int, words: list[int]) -> str:
    name = safe_symbol(address)
    lines = ['    .set noreorder', '    .text', '    .globl %s' % name,
             '%s:' % name]
    for index, word in enumerate(words):
        lines.append('L_%08x:' % (address + index * 4))
        lines.append('    .word 0x%08x' % word)
    return '\n'.join(lines) + '\n'


def load_blocked(blockers: list[str]) -> list[dict]:
    report = json.loads(FAMILY.read_text(encoding='utf-8'))
    wanted = set(blockers)
    rows = {}
    for row in report.get('next', []):
        ids = set(map(str, row.get('blockers') or []))
        if not (ids & wanted):
            continue
        address = int(str(row['address']), 0)
        rows.setdefault(address, {
            'address': address,
            'size': int(row['size']),
            'row': row,
        })
    return [rows[key] for key in sorted(rows)]


def load_ranges() -> dict:
    payload = json.loads(RANGES.read_text(encoding='utf-8'))
    table = {}
    for item in payload['functions']:
        table[int(item['address'], 16)] = item
    return table


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description='Bulk-transcribe blocked ranges into the asm corpus.')
    parser.add_argument('--blocked', action='append', default=[],
                        help='blocker id (repeatable); default copy16_lq_sq')
    parser.add_argument('--address', action='append', default=[],
                        help='explicit retail address (repeatable)')
    parser.add_argument('--address-file', type=Path,
                        help='one retail address per line')
    parser.add_argument('--limit', type=int, default=20,
                        help='ranges to process; 0 = all (default 20)')
    parser.add_argument('--add', action='store_true',
                        help='write sources and append the asm manifest')
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--out', type=Path,
                        default=BUILD / 'asm-pilot')
    parser.add_argument('--force', action='store_true')
    args = parser.parse_args(argv)

    blockers = args.blocked or ['copy16_lq_sq']
    ranges = load_ranges()
    if args.address or args.address_file:
        values = list(args.address)
        if args.address_file:
            values += [line.strip() for line in
                       args.address_file.read_text(encoding='utf-8').splitlines()
                       if line.strip() and not line.strip().startswith('#')]
        rows = []
        for value in values:
            address = int(value, 0)
            item = ranges.get(address)
            if item is not None:
                rows.append({'address': address,
                             'size': int(item['size']), 'row': {}})
        label = 'addresses'
    else:
        rows = load_blocked(blockers)
        label = 'blockers'
    asm_payload = json.loads(ASM_MANIFEST.read_text(encoding='utf-8'))
    have_asm = {int(item['address'], 16) for item in asm_payload['functions']}
    have_c = {int(item['address'], 16) for item in
              json.loads(C_MANIFEST.read_text(encoding='utf-8'))['functions']}

    selected = []
    skipped = {'asm': 0, 'c': 0, 'missing': 0, 'size': 0}
    for row in rows:
        address = row['address']
        size = row['size']
        if address in have_asm:
            skipped['asm'] += 1
            continue
        if address in have_c:
            skipped['c'] += 1
            continue
        item = ranges.get(address)
        if item is None:
            skipped['missing'] += 1
            continue
        size = int(item['size'])
        if size <= 0 or size % 4:
            skipped['size'] += 1
            continue
        selected.append({'address': address, 'size': size,
                         'symbol': safe_symbol(address)})
    if args.limit:
        selected = selected[:args.limit]

    print('%-9s: %s' % (
        label, ', '.join(blockers) if label == 'blockers'
        else '%d addresses' % len(rows)))
    print('available: %d ranges, %d bytes' % (
        len(rows), sum(row['size'] for row in rows)))
    print('skipped  : asm %d, C %d, missing %d, bad-size %d' % (
        skipped['asm'], skipped['c'], skipped['missing'], skipped['size']))
    print('selected : %d ranges, %d bytes' % (
        len(selected), sum(item['size'] for item in selected)))
    if not selected:
        return 0

    elf = Elf(str(ELF_PATH))
    out_dir = ASM_DIR if args.add else args.out
    out_dir.mkdir(parents=True, exist_ok=True)

    def emit(entry):
        try:
            code = elf.code(entry['address'], entry['size'])
        except Exception as exc:  # noqa: BLE001
            return entry, None, str(exc)[:120]
        words = [int.from_bytes(code[i:i + 4], 'little')
                 for i in range(0, entry['size'], 4)]
        text = source_text(entry['address'], entry['size'], words)
        path = out_dir / ('%08x_%s.s' % (entry['address'], entry['symbol']))
        if path.exists() and not args.force:
            return entry, path, 'exists'
        path.write_text(text, encoding='ascii')
        return entry, path, None

    started = time.monotonic()
    with concurrent.futures.ThreadPoolExecutor(
            max_workers=args.jobs) as pool:
        emitted = list(pool.map(emit, selected))
    failures = [item for item in emitted if item[2] and item[2] != 'exists']
    if failures:
        for entry, path, error in failures[:10]:
            print('  emit failed 0x%08x: %s' % (entry['address'], error))
        return 1

    # Verify each staged/real source with the same assemble/link/compare path
    # as the asm gate.  asm_verify expects source paths relative to decomp/.
    def verify(item):
        entry, path, error = item
        if error == 'exists' and not args.force:
            return entry, {'error': 'exists'}
        relative = '../' + path.relative_to(DECOMP).as_posix()
        outcome = asm_verify.verify({
            'address': '0x%08x' % entry['address'],
            'size': entry['size'],
            'symbol': entry['symbol'],
            'source': relative,
        })
        return entry, outcome

    with concurrent.futures.ThreadPoolExecutor(
            max_workers=args.jobs) as pool:
        checked = list(pool.map(verify, emitted))
    good = [item for item in checked if item[1].get('match')]
    bad = [item for item in checked if not item[1].get('match')]
    bytes_good = sum(item[0]['size'] for item in good)
    print('verified : %d ranges, %d bytes in %.1fs' % (
        len(good), bytes_good, time.monotonic() - started))
    for entry, outcome in bad[:10]:
        print('  verify failed 0x%08x: %s' % (entry['address'], outcome))

    if args.add and good:
        backup = ASM_MANIFEST.with_name(
            ASM_MANIFEST.name + '.bak-%s' % time.strftime('%Y%m%d-%H%M%S'))
        shutil.copy2(ASM_MANIFEST, backup)
        existing = {int(item['address'], 16): item
                    for item in asm_payload['functions']}
        for entry, _ in good:
            existing[entry['address']] = {
                'address': '0x%08x' % entry['address'],
                'size': entry['size'],
                'symbol': entry['symbol'],
                'source': '../src/asm/%08x_%s.s' % (
                    entry['address'], entry['symbol']),
            }
        asm_payload['functions'] = [
            existing[key] for key in sorted(existing)]
        ASM_MANIFEST.write_text(
            json.dumps(asm_payload, indent=1) + '\n', encoding='utf-8')
        print('manifest : %d entries (%s)' % (
            len(asm_payload['functions']), backup.name))
        print('next     : python decomp/tools/asm_verify.py --jobs 12')
        print('           python decomp/tools/metrics.py SLES_529.50 --verify')
        return 0 if not bad else 1

    # Pilot projection from the current metrics if available.
    metrics_path = BUILD / 'retail-metrics.json'
    if metrics_path.exists():
        metrics = json.loads(metrics_path.read_text(encoding='utf-8'))
        current_f = metrics.get('verified_byte_matching_functions', 0)
        current_b = metrics.get('verified_code_bytes', 0)
        total_f = metrics.get('identified_functions', 5456)
        total_b = metrics.get('identified_code_bytes', 2977896)
        asm_f = len(asm_payload['functions'])
        asm_b = sum(int(item['size']) for item in asm_payload['functions'])
        c_addrs = {int(item['address'], 16) for item in
                   json.loads(C_MANIFEST.read_text(encoding='utf-8'))['functions']}
        shared = [item for item in asm_payload['functions']
                  if int(item['address'], 16) in c_addrs]
        shared_b = sum(int(item['size']) for item in shared)
        projected_f = current_f + asm_f - len(shared) + len(good)
        projected_b = current_b + asm_b - shared_b + bytes_good
        print('pilot    : +%d ranges, +%d bytes -> combined %.2f%% ranges, '
              '%.2f%% bytes' % (
                  len(good), bytes_good, projected_f / total_f * 100,
                  projected_b / total_b * 100))
    print('staged   : %s' % out_dir)
    return 0 if not bad else 1


if __name__ == '__main__':
    raise SystemExit(main())
