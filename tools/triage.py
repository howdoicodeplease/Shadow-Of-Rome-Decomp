"""Classify near-miss functions by the reason their words differ.

`match_batch` ranks a pool by differing-word count, but a two-word miss caused
by a branch-target pad cannot be fixed the same way as a two-word miss caused
by a load width, and one of them may not be fixable from source at all.  This
tool recompiles the winning variant of each near miss and labels every
differing word, then prints a worklist ordered by category.

It reads the log line format that `match_batch` prints (or a `--report` JSON),
so no re-search is needed:

    0x144c20   96 diff 1   addr-symbols+pad-return 3.0       -O3 remove_add_model...

    python decomp/tools/triage.py decomp/build/call_batch6.log ^
        --drafts decomp/build/call-pipeline/drafts-256 --limit 200
"""

import argparse
import collections
import json
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

import match_lab as lab  # noqa: E402
import match_batch as mb  # noqa: E402
from decode import dump  # noqa: E402

LINE = re.compile(
    r'^(0x[0-9a-f]+)\s+(\d+)\s+(?:diff\s+(\d+)|MATCH)\s+(\S+)\s+(\S+)\s+(-O\d)\s+(\S+)')
BRANCH = ('beq', 'bne', 'b ', 'blez', 'bgtz', 'bltz', 'bgez', 'bal', 'j ')
LOADS = ('lb', 'lbu', 'lh', 'lhu', 'lw', 'lq', 'ld', 'lwc1', 'ldc1')
STORES = ('sb', 'sh', 'sw', 'sq', 'sd', 'swc1', 'sdc1')


def mnemonic(text):
    return text.strip().split('  ', 1)[-1].split(None, 1)[0] if text.strip() else ''


def instruction(text):
    return text.strip().split('  ', 1)[-1].strip()


def classify(retail, candidate, offset, size):
    a, b = instruction(retail), instruction(candidate)
    ma, m_b = mnemonic(retail), mnemonic(candidate)
    if ma.startswith('nop') or m_b.startswith('nop'):
        return 'pad'
    if any(ma.startswith(x) for x in BRANCH) or any(m_b.startswith(x) for x in BRANCH):
        return 'branch'
    if (any(ma.startswith(x) for x in LOADS) and any(m_b.startswith(x) for x in LOADS)) \
            or (any(ma.startswith(x) for x in STORES) and any(m_b.startswith(x) for x in STORES)):
        if ma[:2] != m_b[:2]:
            return 'width'
    if ma in ('addu', 'daddu') and m_b in ('addu', 'daddu'):
        return 'commutative'
    if ma == m_b:
        return 'regalloc'
    if offset >= size - 16:
        return 'epilogue'
    return 'other'


def read_log(path):
    raw = path.read_bytes()
    if raw[:2] in (b'\xff\xfe', b'\xfe\xff'):
        return raw.decode('utf-16', errors='replace')
    if b'\x00' in raw[:200]:
        return raw.decode('utf-16-le', errors='replace')
    return raw.decode('utf-8', errors='replace')


def rows_from_log(path):
    rows = []
    for line in read_log(path).splitlines():
        match = LINE.match(line)
        if not match or match.group(3) is None:
            continue
        rows.append({
            'address': match.group(1),
            'size': int(match.group(2)),
            'diff': int(match.group(3)),
            'label': match.group(4),
            'toolchain': match.group(5),
            'opt': match.group(6),
            'name': match.group(7),
        })
    return rows


def rows_from_report(path):
    rows = []
    for row in json.loads(path.read_text(encoding='utf-8')):
        if row.get('ok'):
            continue
        rows.append({
            'address': row['address'], 'size': int(row['size']),
            'diff': int(row['diff']), 'label': row['label'],
            'toolchain': row['toolchain'], 'opt': row['opt'],
            'name': row.get('name', ''), 'source': row.get('source'),
            'defsyms': row.get('defsyms'),
        })
    return rows


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    parser.add_argument('--drafts', type=Path, required=True)
    parser.add_argument('--limit', type=int, default=0)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--json-out', type=Path)
    args = parser.parse_args(argv)

    if args.log.suffix == '.json':
        rows = rows_from_report(args.log)
    else:
        rows = rows_from_log(args.log)
    rows.sort(key=lambda r: r['diff'])
    if args.limit:
        rows = rows[:args.limit]
    retail = json.loads(lab.RETAIL.read_text(encoding='utf-8'))
    work = DECOMP / 'build' / 'triage'
    work.mkdir(parents=True, exist_ok=True)

    results = []
    for row in rows:
        address = int(row['address'], 16)
        entry = mb.load_entry(retail, address)
        draft = args.drafts / ('0x%x.cpp' % address)
        if entry is None or not draft.exists():
            continue
        defsyms = list(row.get('defsyms') or ())
        side = draft.with_suffix('.defsyms')
        if not defsyms and side.exists():
            defsyms = [line.strip() for line in side.read_text(encoding='utf-8').splitlines()
                       if line.strip()]
        transforms = () if row['label'] == 'base' else tuple(row['label'].split('+'))
        try:
            text, extra = lab.apply_transforms(draft.read_text(encoding='utf-8'), transforms)
        except Exception:  # noqa: BLE001
            continue
        defsyms += list(extra)
        source = work / ('0x%x.cpp' % address)
        source.write_text(text, encoding='utf-8')
        result = lab.compare(source, entry, work, lab.TOOLCHAINS[row['toolchain']],
                            row['opt'], tuple(defsyms))
        if result['ok'] or 'expected' not in result:
            continue
        categories = collections.Counter()
        for index in range(0, min(len(result['expected']), len(result['actual'])), 4):
            if result['expected'][index:index + 4] == result['actual'][index:index + 4]:
                continue
            category = classify(
                dump(result['expected'][index:index + 4].hex(),
                     address + index).strip().split('  ', 1)[-1],
                dump(result['actual'][index:index + 4].hex(),
                     address + index).strip().split('  ', 1)[-1],
                index, int(row['size']))
            categories[category] += 1
        results.append({**row, 'categories': dict(categories),
                        'primary': categories.most_common(1)[0][0] if categories else 'other'})

    summary = collections.Counter(r['primary'] for r in results)
    print('triaged:', len(results))
    for category, count in summary.most_common():
        print('%-12s %d' % (category, count))
    print()
    for category, _ in summary.most_common():
        print('==', category)
        for r in [x for x in results if x['primary'] == category][:12]:
            print('  %s %4d diff %-2d %-28s %s' % (
                r['address'], r['size'], r['diff'], r['name'][:28],
                ','.join('%s:%d' % kv for kv in sorted(r['categories'].items()))))
    if args.json_out:
        args.json_out.write_text(json.dumps(results, indent=1) + '\n', encoding='utf-8')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
