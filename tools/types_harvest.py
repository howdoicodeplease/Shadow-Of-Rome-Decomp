#!/usr/bin/env python3
"""Harvest the structs, globals, macros and inline helpers the groups wrote.

Every matched source in src/ re-declares what it needs: partial class views
with `_pad_` members, `extern` globals pinned by defsym, macros such as
RAND_STEP and inline helpers such as FLAG_CHK / SinF.  Several of them unlock
matches (the game-flag block at 0x552230 as one struct, the PRNG as one
assignment expression, sin/cos as inline functions), but each new draft has
to find them again.  This tool collects them in one place.

    python -B tools/types_harvest.py scan [--drafts]
        reads src/**/*.cpp (and build/group*/ drafts with --drafts) and writes
        build/shared_types/catalog.md   what exists, where, how often
        build/shared_types/known_types.h  the richest variant of each struct,
            extern decls with their addresses, recurring macros and inline
            helpers, each behind its own #ifndef KT_<NAME> guard
        build/shared_types/catalog.json

    python -B tools/types_harvest.py lookup GAME_FLAG
    python -B tools/types_harvest.py lookup 0x552230
    python -B tools/types_harvest.py lookup RAND_STEP
        every variant of a struct / global / macro / inline, with its sources

known_types.h is a catalogue to copy from, not a shared header: copy the
pieces a draft needs (or #include it from a draft for a quick start).  The
shared headers in src/include are not touched.  For DWARF layouts of whole
classes use tools/emit_types.py instead (see TOOLS.md).
"""

from __future__ import annotations

import argparse
import collections
import json
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
SRC = DECOMP / 'src'
OUT = DECOMP / 'build' / 'shared_types'
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
from shuffle import mask, matching_brace, find_functions  # noqa: E402

AGG = re.compile(r'\b(struct|class|union)\s+([A-Za-z_]\w*)\s*(:[^{;]*)?\{')
EXTERN = re.compile(r'^\s*extern\s+(?!"C")([^;()=]*?)\b([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*'
                    r'(__attribute__\s*\(\(.*?\)\))?\s*;', re.M)
DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(\([^)]*\))?[ \t]*(.*?)$', re.M)
DAT = re.compile(r'DAT_([0-9a-fA-F]{8})')


def norm(text):
    text = text.replace('\\\n', ' ')
    text = re.sub(r'//[^\n]*', '', text)
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    return re.sub(r'\s+', ' ', text).strip()


def source_defsyms():
    """source path (resolved) -> {name: address} from the manifest commands."""
    result = {}
    for entry in wb.manifest_entries():
        for variant in entry.get('variants') or ():
            source = variant.get('source')
            if not source:
                continue
            parsed = wb.parse_command(variant.get('command') or [])
            names = {}
            for item in parsed['defsyms']:
                name, _, value = item.partition('=')
                address = wb.parse_int(value)
                if address is not None:
                    names[name] = address
            result[str((wb.BUILD / source).resolve())] = names
    return result


def harvest(paths):
    defsyms = source_defsyms()
    aggregates = collections.defaultdict(list)
    globals_ = collections.defaultdict(list)
    macros = collections.defaultdict(list)
    inlines = collections.defaultdict(list)
    for path in paths:
        try:
            text = path.read_text(encoding='utf-8', errors='replace')
        except OSError:
            continue
        rel = path.relative_to(DECOMP).as_posix()
        masked = mask(text)
        for match in AGG.finditer(masked):
            # top level only: no unclosed brace before it
            if masked.count('{', 0, match.start()) != masked.count('}', 0, match.start()):
                continue
            close = matching_brace(masked, match.end() - 1)
            if close < 0:
                continue
            end = masked.find(';', close)
            body = text[match.start():end + 1 if end >= 0 else close + 1]
            members = masked[match.end():close].count(';')
            aggregates[match.group(2)].append({'source': rel, 'text': body.strip(),
                                               'members': members,
                                               'pads': body.count('_pad')})
        known = defsyms.get(str(path.resolve()), {})
        for match in EXTERN.finditer(masked):
            name = match.group(2)
            if name in ('C',):
                continue
            decl = text[match.start():match.end()].strip()
            address = known.get(name)
            dat = DAT.search(name)
            if address is None and dat:
                address = int(dat.group(1), 16)
            globals_[name].append({'source': rel, 'decl': decl, 'address': address,
                                   'type': norm(match.group(1)) + (match.group(3) or '')})
        for match in DEFINE.finditer(text):
            name = match.group(1)
            if name.startswith('RECOVERED_') or name.endswith('_CPP') or name.endswith('_H'):
                continue
            line_end = match.end()
            body = match.group(0)
            while body.rstrip().endswith('\\'):
                nxt = text.find('\n', line_end + 1)
                nxt = len(text) if nxt < 0 else nxt
                body += '\n' + text[line_end + 1:nxt]
                line_end = nxt
            macros[name].append({'source': rel, 'text': body.strip()})
        for func in find_functions(masked):
            if not func['inline']:
                continue
            body = text[func['header']:func['close'] + 1].strip()
            body = re.sub(r'^(?:\s*//[^\n]*\n)+', '', body)
            inlines[func['base']].append({'source': rel, 'text': body})
    return aggregates, globals_, macros, inlines


def variants(rows, key='text'):
    counter = collections.Counter(norm(row[key]) for row in rows)
    first = {}
    for row in rows:
        first.setdefault(norm(row[key]), row)
    return [(count, first[text]) for text, count in counter.most_common()]


def richest(rows):
    return max(rows, key=lambda row: (row['members'] - row['pads'], row['members'],
                                      -len(row['text'])))


def cmd_scan(args):
    paths = sorted(SRC.glob('**/*.cpp'))
    paths = [path for path in paths if not path.name.startswith('_')]
    if args.drafts:
        paths += sorted((DECOMP / 'build').glob('group*/*/*.cpp'))
    aggregates, globals_, macros, inlines = harvest(paths)
    OUT.mkdir(parents=True, exist_ok=True)
    catalog = {
        'aggregates': {name: {'sources': len({row['source'] for row in rows}),
                              'variants': len(variants(rows)),
                              'richest': richest(rows)['source']}
                       for name, rows in aggregates.items()},
        'globals': {name: {'sources': len({row['source'] for row in rows}),
                           'address': next((hex(row['address']) for row in rows
                                            if row['address'] is not None), None),
                           'types': sorted({row['type'] for row in rows})}
                    for name, rows in globals_.items()},
        'macros': {name: {'sources': len({row['source'] for row in rows}),
                          'variants': len(variants(rows))}
                   for name, rows in macros.items()},
        'inlines': {name: {'sources': len({row['source'] for row in rows}),
                           'variants': len(variants(rows))}
                    for name, rows in inlines.items()},
    }
    (OUT / 'catalog.json').write_text(json.dumps(catalog, indent=1) + '\n', encoding='utf-8')
    raw = {'aggregates': aggregates, 'globals': globals_, 'macros': macros, 'inlines': inlines}
    (OUT / 'raw.json').write_text(json.dumps(raw) + '\n', encoding='utf-8')

    # known_types.h
    header = ['// Generated by tools/types_harvest.py from %d sources. Do not edit; re-run scan.'
              % len(paths),
              '// A catalogue to copy from: each entry is guarded so a draft can',
              '// #define KT_<NAME> first to skip one it already declares.',
              '', '#ifndef KNOWN_TYPES_H', '#define KNOWN_TYPES_H', '']
    shared_aggs = sorted((name for name, rows in aggregates.items()
                          if len({row['source'] for row in rows}) >= args.min_sources),
                         key=lambda name: -len(aggregates[name]))
    header.append('// ---- structs/classes used by %d+ sources (richest variant) ----'
                  % args.min_sources)
    for name in shared_aggs:
        best = richest(aggregates[name])
        header += ['', '// %s: %d sources, %d variants; from %s' % (
            name, len({row['source'] for row in aggregates[name]}),
            len(variants(aggregates[name])), best['source']),
            '#ifndef KT_%s' % name, '#define KT_%s' % name, best['text'], '#endif']
    header += ['', '// ---- globals with a known address ----']
    for name, rows in sorted(globals_.items(), key=lambda kv: (
            next((row['address'] for row in kv[1] if row['address']), 1 << 40), kv[0])):
        address = next((row['address'] for row in rows if row['address'] is not None), None)
        if address is None or len({row['source'] for row in rows}) < args.min_sources:
            continue
        count, row = variants(rows, 'decl')[0]
        header += ['#ifndef KT_%s' % name, '#define KT_%s' % name,
                   '%s  // 0x%x, %d sources' % (row['decl'], address,
                                                len({item['source'] for item in rows})),
                   '#endif']
    header += ['', '// ---- macros used by %d+ sources (most common form) ----' % args.min_sources]
    for name, rows in sorted(macros.items()):
        if len({row['source'] for row in rows}) < args.min_sources:
            continue
        count, row = variants(rows)[0]
        header += ['#ifndef %s' % name, '// %d sources, %d forms; e.g. %s' % (
            len({item['source'] for item in rows}), len(variants(rows)), row['source']),
            row['text'], '#endif']
    header += ['', '// ---- inline helpers used by %d+ sources (most common form) ----'
               % args.min_sources]
    for name, rows in sorted(inlines.items()):
        if len({row['source'] for row in rows}) < args.min_sources:
            continue
        count, row = variants(rows)[0]
        header += ['', '// %s: %d sources, %d forms; e.g. %s' % (
            name, len({item['source'] for item in rows}), len(variants(rows)), row['source']),
            '#ifndef KT_INLINE_%s' % name, '#define KT_INLINE_%s' % name,
            '#if 0  // helpers depend on the draft\'s own types: copy, do not include',
            row['text'], '#endif', '#endif']
    header += ['', '#endif', '']
    (OUT / 'known_types.h').write_text('\n'.join(header), encoding='utf-8')

    # catalog.md
    lines = ['# Known types, globals, macros and inline helpers', '',
             'tools/types_harvest.py scan over %d sources. `python -B tools/types_harvest.py '
             'lookup NAME|0xADDR` prints every variant.' % len(paths), '',
             '## Globals by address (2+ sources)', '',
             '| address | name | sources | types |', '|---|---|---:|---|']
    for name, info in sorted(catalog['globals'].items(),
                             key=lambda kv: (kv[1]['address'] or 'z', kv[0])):
        if info['sources'] >= 2 and info['address']:
            lines.append('| %s | %s | %d | %s |' % (info['address'], name, info['sources'],
                                                     '; '.join(info['types'])[:120]))
    lines += ['', '## Structs/classes (2+ sources)', '',
              '| name | sources | variants | richest in |', '|---|---:|---:|---|']
    for name, info in sorted(catalog['aggregates'].items(), key=lambda kv: -kv[1]['sources']):
        if info['sources'] >= 2:
            lines.append('| %s | %d | %d | %s |' % (name, info['sources'], info['variants'],
                                                    info['richest']))
    for title, key in (('Macros', 'macros'), ('Inline helpers', 'inlines')):
        lines += ['', '## %s (2+ sources)' % title, '', '| name | sources | forms |',
                  '|---|---:|---:|']
        for name, info in sorted(catalog[key].items(), key=lambda kv: -kv[1]['sources']):
            if info['sources'] >= 2:
                lines.append('| %s | %d | %d |' % (name, info['sources'], info['variants']))
    (OUT / 'catalog.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('%d sources: %d structs, %d globals, %d macros, %d inline helpers' % (
        len(paths), len(aggregates), len(globals_), len(macros), len(inlines)))
    print('wrote %s, %s' % (OUT / 'known_types.h', OUT / 'catalog.md'))
    return 0


def cmd_lookup(args):
    raw_path = OUT / 'raw.json'
    if not raw_path.exists():
        cmd_scan(argparse.Namespace(drafts=False, min_sources=2))
    raw = json.loads(raw_path.read_text(encoding='utf-8'))
    query = args.name
    address = wb.parse_int(query) if re.fullmatch(r'0x[0-9a-fA-F]+', query) else None
    found = False
    for kind in ('aggregates', 'globals', 'macros', 'inlines'):
        for name, rows in raw[kind].items():
            hit = name == query or (address is not None and any(
                row.get('address') == address for row in rows))
            if not hit:
                continue
            found = True
            key = 'decl' if kind == 'globals' else 'text'
            forms = variants(rows, key)
            print('== %s %s: %d uses, %d forms' % (kind[:-1], name, len(rows), len(forms)))
            for count, row in forms[:args.forms]:
                sources = sorted({item['source'] for item in rows
                                  if norm(item[key]) == norm(row[key])})
                print('-- %d x, e.g. %s' % (count, ', '.join(sources[:4])))
                print(row[key])
    if not found:
        print('nothing named %s' % query)
    return 0 if found else 1


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)
    scan = sub.add_parser('scan')
    scan.add_argument('--drafts', action='store_true', help='also build/group*/ drafts')
    scan.add_argument('--min-sources', type=int, default=2)
    lookup = sub.add_parser('lookup')
    lookup.add_argument('name')
    lookup.add_argument('--forms', type=int, default=3)
    args = parser.parse_args(argv)
    return cmd_scan(args) if args.command == 'scan' else cmd_lookup(args)


if __name__ == '__main__':
    raise SystemExit(main())
