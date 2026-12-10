"""Inline asm outside src/include/vu0.h: detection, audit and the gate rule.

Registered functions whose source contains inline asm (asm("nop") filler or
any other raw asm statement) outside the approved vu0.h helpers count as
"C with inline asm", not clean C. The ones registered before 2026-12-05 are
listed in config/asm-in-c.json and stay registered; no new ones may be added.

    python -B tools/asm_check.py             # check (gate step); exit 1 on a new one
    python -B tools/asm_check.py --report    # rewrite build/asm_audit.md
    python -B tools/asm_check.py --file F    # check one source file
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[1]
MANIFEST = DECOMP / 'config' / 'retail-functions.json'
ALLOWLIST = DECOMP / 'config' / 'asm-in-c.json'
REPORT = DECOMP / 'build' / 'asm_audit.md'

_ASM = re.compile(r'\b(?:__asm__|__asm|asm)\b\s*(?:volatile|__volatile__)?\s*[({]')
_NOP = re.compile(r'\b(?:__asm__|__asm|asm)\b\s*(?:volatile|__volatile__)?\s*\(\s*"\s*nop\s*"\s*\)')


def strip_comments(text):
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    return re.sub(r'//[^\n]*', '', text)


def scan_text(text):
    """(asm statements, of which plain asm("nop")) in one source's own text."""
    body = strip_comments(text)
    return len(_ASM.findall(body)), len(_NOP.findall(body))


def source_path(variant_source):
    path = (DECOMP / 'tools' / variant_source.replace('\\', '/')).resolve()
    return path


def audit():
    """Registered entries whose source has inline asm outside vu0.h."""
    entries = json.loads(MANIFEST.read_text(encoding='utf-8'))['functions']
    rows, seen = [], set()
    for entry in entries:
        address = int(entry['address'], 16)
        if address in seen:
            continue
        for variant in entry.get('variants', []):
            path = source_path(variant['source'])
            if path.name == 'vu0.h' or not path.exists():
                continue
            count, nops = scan_text(path.read_text(encoding='utf-8', errors='replace'))
            if count:
                seen.add(address)
                rows.append({'address': address, 'size': int(entry.get('size') or 0),
                             'symbol': entry.get('symbol') or '',
                             'source': path.relative_to(DECOMP).as_posix(),
                             'asm': count, 'nop_only': count == nops})
                break
    return rows


def allowlist():
    if not ALLOWLIST.exists():
        return set()
    data = json.loads(ALLOWLIST.read_text(encoding='utf-8'))
    return {int(a, 16) for a in data.get('addresses', [])}


def totals(rows=None):
    rows = audit() if rows is None else rows
    return len(rows), sum(r['size'] for r in rows)


def write_report(rows):
    lines = ['# Registered sources with inline asm outside vu0.h', '',
             'Counted as "C with inline asm", apart from clean C. Rewrite '
             'backlog: the nop-only rows first. Regenerate with '
             '`python -B tools/asm_check.py --report`.', '',
             '| address | function | bytes | kind | asm stmts | source |',
             '|---|---|---:|---|---:|---|']
    for r in sorted(rows, key=lambda r: (not r['nop_only'], r['address'])):
        lines.append('| 0x%x | %s | %d | %s | %d | %s |' % (
            r['address'], r['symbol'].split('__')[0] or '?', r['size'],
            'nop-only' if r['nop_only'] else 'other asm', r['asm'], r['source']))
    nop = [r for r in rows if r['nop_only']]
    lines += ['', 'Total %d functions / %d bytes; nop-only %d / %d bytes.' % (
        len(rows), sum(r['size'] for r in rows), len(nop),
        sum(r['size'] for r in nop))]
    REPORT.parent.mkdir(parents=True, exist_ok=True)
    REPORT.write_text('\n'.join(lines) + '\n', encoding='utf-8')


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--report', action='store_true')
    parser.add_argument('--file', type=Path)
    parser.add_argument('--write-allowlist', action='store_true',
                        help='freeze the current set (one-time; needs approval)')
    args = parser.parse_args(argv)
    if args.file:
        count, nops = scan_text(args.file.read_text(encoding='utf-8', errors='replace'))
        print('%s: %d inline asm statement(s), %d asm("nop")' % (args.file, count, nops))
        return 1 if count else 0
    rows = audit()
    if args.write_allowlist:
        ALLOWLIST.write_text(json.dumps(
            {'note': 'Registered before 2026-12-05 with inline asm outside vu0.h; '
                     'kept registered, counted as C with inline asm. No additions.',
             'addresses': ['0x%x' % r['address'] for r in sorted(rows, key=lambda r: r['address'])]},
            indent=1) + '\n', encoding='utf-8')
    if args.report:
        write_report(rows)
    allowed = allowlist()
    new = [r for r in rows if r['address'] not in allowed]
    count, size = totals(rows)
    print('C with inline asm: %d functions / %d bytes (%d nop-only)' % (
        count, size, sum(1 for r in rows if r['nop_only'])))
    if new:
        print('NEW inline asm outside vu0.h (not allowed):')
        for r in new:
            print('  0x%x %s %s' % (r['address'], r['symbol'], r['source']))
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
