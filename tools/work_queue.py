"""Rank the remaining backlog by expected match cost.

`family_scan.py next` ranks by structural similarity alone.  This queue adds
the bookkeeping the sessions actually use: C-only versus assembly-only, size
bucket, how many seeds the unit already has, known compiler/scheduler blockers,
and whether the target is a family leaf with a high-similarity verified seed.

    python decomp/tools/work_queue.py
    python decomp/tools/work_queue.py --bucket small --limit 20
    python decomp/tools/work_queue.py --unit emf2.cpp --exclude-known
    python decomp/tools/work_queue.py --summary
"""

from __future__ import annotations

import argparse
import json
import math
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402

KNOWN_BLOCKERS = {
    'Emc_env_com_turn_spd_set': 'needs 2005 MWCC movz zero-form',
    'draw': 'needs 2005 late at-constant scheduler',
    'salvo_stack_check': 'truncating addu folded by all usable compilers',
    'Call_L1': 'allocator tie (v1/a0 vs a1/v1)',
    'update_lv': 'first lq hoist',
    'update_lc': 'first lq hoist',
    'EFC_PCKT_SYS::call': 'a2/a3 role swap',
    'Set_obj_package_effect': 'missing initial sll v0,zero,2',
    'action_end_term_check': 'branch polarity/layout',
    'emf2_normal_stand_up': 'store scheduling around the call (now solved by mutate)',
    'em42_normal_walk': 'dispatch delay-slot fill',
    'Rpccall_Safe_thread': 'patched linker stub, not real code',
}

BUCKETS = {
    'tiny': (0, 128),
    'small': (129, 256),
    'mid': (257, 512),
    'large': (513, 1024),
    'huge': (1025, 1 << 30),
}


def bucket_name(size):
    for name, (low, high) in BUCKETS.items():
        if low <= size <= high:
            return name
    return 'unknown'


def load_report(refresh=False):
    if refresh or not wb.FAMILY_REPORT.exists():
        subprocess.run([sys.executable, str(TOOLS / 'family_scan.py'), 'scan'],
                       cwd=str(wb.PROJECT), check=True)
    return wb.load_json(wb.FAMILY_REPORT, {'next': [], 'units': []})


def verified_by_unit():
    counts = {}
    for entry in wb.manifest_entries():
        function = wb.resolve(int(entry['address'], 16), quiet=True)
        unit = (function.get('units') or [''])[0]
        counts[unit] = counts.get(unit, 0) + 1
    return counts


def known_blocker(item):
    name = item.get('name') or item.get('symbol') or ''
    for needle, reason in KNOWN_BLOCKERS.items():
        if needle in name:
            return reason
    return None


def score(item, unit_counts, asm_addresses):
    address = int(item['address'], 16)
    seed_similarity = float(item.get('seed_sim') or 0.0)
    unit = item.get('unit') or ''
    value = seed_similarity * 45.0
    value += min(8.0, math.log2(1 + unit_counts.get(unit, 0)) * 2.0)
    size = int(item.get('size', 0))
    value += 18 if size <= 128 else 14 if size <= 256 else 9 if size <= 512 else 4 if size <= 1024 else 0
    value += float(item.get('tractability') or 0.0) * 10.0
    if address not in asm_addresses:
        value += 4.0
    if seed_similarity >= 0.75:
        value += 8.0
    value -= 6.0 * len(item.get('blockers') or [])
    if known_blocker(item):
        value -= 25.0
    return value


def why(item, unit_counts, asm_addresses):
    reasons = []
    seed = item.get('seed')
    if seed:
        reasons.append('seed %s %.2f' % (seed.get('symbol', '?'), seed['sim']))
    if int(item.get('size', 0)) <= 256:
        reasons.append('small')
    if int(item['address'], 16) not in asm_addresses:
        reasons.append('no asm')
    if unit_counts.get(item.get('unit')):
        reasons.append('%d seeds' % unit_counts[item['unit']])
    if item.get('detectors'):
        reasons.append(','.join(item['detectors']))
    if item.get('blockers'):
        reasons.append('blocked:' + ','.join(item['blockers']))
    blocker = known_blocker(item)
    if blocker:
        reasons.append('known:' + blocker)
    return '; '.join(reasons) if reasons else 'generic'


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--limit', type=int, default=30)
    parser.add_argument('--bucket', choices=sorted(BUCKETS))
    parser.add_argument('--min-size', type=int)
    parser.add_argument('--max-size', type=int)
    parser.add_argument('--unit', help='unit name substring')
    parser.add_argument('--exclude-known', action='store_true')
    parser.add_argument('--refresh', action='store_true')
    parser.add_argument('--summary', action='store_true')
    parser.add_argument('--json', action='store_true')
    args = parser.parse_args(argv)

    report = load_report(args.refresh)
    verified = {int(entry['address'], 16) for entry in wb.manifest_entries()}
    asm_addresses = {int(entry['address'], 16) for entry in wb.asm_entries()}
    unit_counts = verified_by_unit()
    rows = []
    for item in report.get('next', []):
        address = int(item['address'], 16)
        if address in verified:
            continue
        size = int(item.get('size', 0))
        if args.bucket and bucket_name(size) != args.bucket:
            continue
        if args.min_size is not None and size < args.min_size:
            continue
        if args.max_size is not None and size > args.max_size:
            continue
        if args.unit and args.unit not in (item.get('unit') or ''):
            continue
        blocker = known_blocker(item)
        if args.exclude_known and blocker:
            continue
        item = dict(item)
        item['queue_score'] = round(score(item, unit_counts, asm_addresses), 2)
        item['why'] = why(item, unit_counts, asm_addresses)
        item['bucket'] = bucket_name(size)
        item['asm'] = address in asm_addresses
        item['known_blocker'] = blocker
        rows.append(item)
    rows.sort(key=lambda item: (-item['queue_score'], item['size']))

    if args.summary:
        summary = {}
        for item in rows:
            entry = summary.setdefault(item['bucket'], {'count': 0, 'bytes': 0,
                                                        'c_only': 0})
            entry['count'] += 1
            entry['bytes'] += item['size']
            if not item['asm']:
                entry['c_only'] += 1
        print(wb.table(['bucket', 'functions', 'bytes', 'no-transcription'],
                       [[name, summary[name]['count'], summary[name]['bytes'],
                         summary[name]['c_only']]
                        for name in BUCKETS if name in summary]))
        print('total %d functions / %d bytes' % (
            len(rows), sum(item['size'] for item in rows)))
        return 0

    if args.json:
        print(json.dumps(rows[:args.limit], indent=1))
        return 0
    table_rows = []
    for index, item in enumerate(rows[:args.limit], 1):
        table_rows.append([index, item['address'], item['size'], item['bucket'],
                           item['unit'], item['queue_score'], item['why']])
    print(wb.table(['#', 'address', 'size', 'bucket', 'unit', 'score', 'why'],
                   table_rows))
    print('\n%d candidates (of %d ranked); %d already have assembly transcription'
          % (len(rows), len(report.get('next', [])),
             sum(1 for item in rows if item['asm'])))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
