#!/usr/bin/env python3
"""remaining.py -- worklist and scaffold generator for the remaining ranges.

The decomp is a long tail: the manifest holds the verified functions, the
DWARF-derived range table holds everything identified, and FAMILIES.md ranks
what is left.  This tool joins those sources so a target can be picked and
scaffolded without manual lookups.

Commands
--------
    python decomp/tools/remaining.py list
    python decomp/tools/remaining.py list --write
    python decomp/tools/remaining.py scaffold 0x3b3e10
    python decomp/tools/remaining.py status

`list` prints a ranked worklist (family score, size, unit, known blockers).
With --write it also refreshes decomp/build/REMAINING.md and remaining.json.

`scaffold ADDRESS|SYMBOL` writes a per-target bundle under
decomp/build/scaffold/:

    <addr>_<name>.md          disassembly, DWARF context, callees, layouts
    <addr>_<name>.cpp         starter source skeleton
    <addr>_<name>_probe.py    ready-to-run multi.run() driver
    <addr>_<name>_register.txt  register_function.py command template

`status` prints verified/remaining totals and the near-miss ledger summary.

The tool is advisory: it never edits SLES_529.50, the manifest or STATUS.md.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DECOMP = ROOT / 'decomp'
BUILD = DECOMP / 'build'
OBJDUMP = (BUILD / 'toolchains' / 'ps2dev' / 'ee' / 'bin'
           / 'mips64r5900el-ps2-elf-objdump.exe')
ELF = ROOT / 'SLES_529.50'
MANIFEST = DECOMP / 'config' / 'retail-functions.json'
ASM_MANIFEST = DECOMP / 'config' / 'asm-functions.json'
RANGES = BUILD / 'retail-functions.json'
REPORT = BUILD / 'family-report.json'
SYMBOLS = BUILD / 'retail-symbols.json'
LAYOUTS = BUILD / 'class-layouts.json'
STATUS = DECOMP / 'STATUS.md'
SCAFFOLD = BUILD / 'scaffold'

FUNDAMENTAL = {
    'signed integer': 'int',
    'unsigned integer': 'unsigned int',
    'signed char': 'signed char',
    'unsigned char': 'unsigned char',
    'signed short': 'short',
    'unsigned short': 'unsigned short',
    'signed long': 'long',
    'unsigned long': 'unsigned long',
    'signed long long': 'long long',
    'unsigned long long': 'unsigned long long',
    'float': 'float',
    'double': 'double',
    'void': 'void',
}


# ---------------------------------------------------------------- data access

def load_json(path: Path):
    with path.open('r', encoding='utf-8') as fh:
        return json.load(fh)


def load_ranges() -> list[dict]:
    data = load_json(RANGES)
    out = []
    for item in data.get('functions', []):
        try:
            addr = int(item['address'], 16)
        except (KeyError, ValueError):
            continue
        units = item.get('compilation_units') or [{}]
        out.append({
            'address': addr,
            'size': int(item.get('size', 0)),
            'names': item.get('names') or [],
            'unit': units[0].get('source', '') if units else '',
        })
    return out


def load_verified() -> set[int]:
    verified: set[int] = set()
    for path in (MANIFEST, ASM_MANIFEST):
        if not path.exists():
            continue
        for item in load_json(path).get('functions', []):
            try:
                verified.add(int(item['address'], 16))
            except (KeyError, ValueError):
                pass
    return verified


def load_report() -> dict:
    if not REPORT.exists():
        return {'next': [], 'units': [], 'blocked': [], 'totals': {}}
    return load_json(REPORT)


def load_symbols() -> dict[int, dict]:
    if not SYMBOLS.exists():
        return {}
    data = load_json(SYMBOLS).get('by_address', {})
    out = {}
    for key, value in data.items():
        try:
            out[int(key, 16)] = value
        except (TypeError, ValueError):
            continue
    return out


def symbol_for(addr: int, names: list[str], symbols: dict[int, dict]) -> str:
    entry = symbols.get(addr)
    if entry and entry.get('linkage'):
        return entry['linkage']
    if names:
        return names[0]
    return 'func_%x' % addr


def remaining_ranges() -> tuple[list[dict], dict[int, dict]]:
    ranges = load_ranges()
    verified = load_verified()
    report = load_report()
    ranked = {}
    for index, item in enumerate(report.get('next', [])):
        try:
            ranked[int(item['address'], 16)] = (index, item)
        except (KeyError, ValueError):
            continue
    left = []
    for item in ranges:
        if item['address'] in verified:
            continue
        entry = ranked.get(item['address'])
        row = dict(item)
        row['ranked'] = entry[1] if entry else None
        row['rank'] = entry[0] if entry else 10 ** 6
        left.append(row)
    left.sort(key=lambda r: (r['rank'], r['size'], r['address']))
    return left, symbols_by_address()


def symbols_by_address() -> dict[int, dict]:
    return load_symbols()


# ------------------------------------------------------------------- helpers

def parse_int(text: str) -> int | None:
    try:
        return int(text, 0)
    except ValueError:
        return None


def find_range(target: str, ranges: list[dict],
               symbols: dict[int, dict]) -> dict | None:
    value = parse_int(target)
    if value is not None:
        for item in ranges:
            if item['address'] == value:
                return item
        return None
    needle = target.lower()
    partial = None
    for item in ranges:
        names = [name.lower() for name in item['names']]
        entry = symbols.get(item['address']) or {}
        linkage = (entry.get('linkage') or '').lower()
        base = linkage.split('__', 1)[0]
        if needle in names or needle == linkage or needle == base:
            return item
        if partial is None and (any(needle in name for name in names) or
                                needle in linkage):
            partial = item
    return partial


def run_objdump(address: int, size: int) -> list[str]:
    proc = subprocess.run(
        [str(OBJDUMP), '-D', '-b', 'elf32-little', '-m', 'mips:5900',
         '--start-address', hex(address), '--stop-address', hex(address + size),
         str(ELF)],
        capture_output=True, text=True)
    lines = []
    for line in proc.stdout.splitlines():
        if ':\t' not in line:
            continue
        left, right = line.split(':\t', 1)
        try:
            instr_addr = int(left.strip().split()[-1], 16)
        except (IndexError, ValueError):
            continue
        if address <= instr_addr < address + size:
            lines.append((instr_addr, right.strip()))
    return lines


def run_dwarf(address: int) -> dict | None:
    proc = subprocess.run(
        [sys.executable, str(DECOMP / 'tools' / 'function_context.py'),
         str(ELF), '--address', hex(address), '--objdump', str(OBJDUMP)],
        capture_output=True, text=True)
    if proc.returncode != 0:
        return None
    try:
        return json.loads(proc.stdout)
    except json.JSONDecodeError:
        return None


def render_type(node: dict | None) -> str:
    if not node:
        return 'void'
    if 'type_reference' in node:
        base = node['type_reference'].get('name', 'void')
    elif 'fundamental_type' in node:
        base = FUNDAMENTAL.get(node['fundamental_type'],
                               node['fundamental_type'])
    else:
        base = node.get('name', 'void')
    modifiers = node.get('modifiers') or []
    if 'pointer' in modifiers:
        base = base + ' *'
    if 'reference' in modifiers:
        base = base + ' &'
    return base


def parse_callees(disasm: list[tuple[int, str]],
                  symbols: dict[int, dict]) -> list[dict]:
    out = []
    seen = set()
    for _, text in disasm:
        match = re.search(r'\bjal\s+(?:0x)?([0-9a-fA-F]+)', text)
        if not match:
            continue
        target = int(match.group(1), 16)
        if target in seen:
            continue
        seen.add(target)
        entry = symbols.get(target) or {}
        out.append({
            'address': target,
            'linkage': entry.get('linkage') or '',
            'size': entry.get('size') or 0,
        })
    return out


def clean_insn(text: str) -> str:
    text = re.sub(r'^[0-9a-fA-F]{8}\s*', '', text)
    return re.sub(r'\s+', ' ', text).strip()


def parse_globals(disasm: list[tuple[int, str]]) -> list[dict]:
    """Best-effort lui/addiu and lui/load absolute-address recovery."""
    out = []
    seen = set()
    for index, (addr, text) in enumerate(disasm):
        match = re.search(r'\blui\s+(\w+),0x([0-9a-fA-F]+)', text)
        if not match:
            continue
        reg = match.group(1)
        upper = int(match.group(2), 16) << 16
        for look in disasm[index + 1:index + 4]:
            other = look[1]
            use = re.search(r'([-0-9]+)\(%s\)' % re.escape(reg), other)
            if use:
                value = (upper + int(use.group(1))) & 0xffffffff
                if value not in seen and value >= 0x100000:
                    seen.add(value)
                    out.append({'address': value, 'via': '%s + %s' % (
                        clean_insn(text), clean_insn(other))})
                break
            add = re.search(r'\baddiu\s+%s,%s,([-0-9]+)' % (
                re.escape(reg), re.escape(reg)), other)
            if add:
                value = (upper + int(add.group(1))) & 0xffffffff
                if value not in seen and value >= 0x100000:
                    seen.add(value)
                    out.append({'address': value, 'via': '%s + %s' % (
                        clean_insn(text), clean_insn(other))})
                break
    return out


TYPE_CODES = {
    'v': 'void', 'i': 'int', 'l': 'long', 's': 'short', 'c': 'char',
    'f': 'float', 'd': 'double', 'b': 'bool', 'x': 'long long',
}


def _parse_mangled_types(text: str) -> list[str] | None:
    types = []
    index = 0
    while index < len(text):
        pointers = 0
        while index < len(text) and text[index] in 'PR':
            pointers += 1
            index += 1
        if index >= len(text):
            return None
        unsigned = False
        if text[index] == 'U':
            unsigned = True
            index += 1
        if index >= len(text):
            return None
        char = text[index]
        if char.isdigit():
            end = index
            while end < len(text) and text[end].isdigit():
                end += 1
            length = int(text[index:end])
            index = end
            name = text[index:index + length]
            index += length
            if len(name) != length:
                return None
            base = name if name.startswith('class') else 'class' + name
        elif char in TYPE_CODES:
            base = TYPE_CODES[char]
            index += 1
            if unsigned:
                base = 'unsigned ' + base
        else:
            return None
        types.append(base + ' *' * pointers)
    return types


def demangle_param_types(linkage: str) -> list[str] | None:
    """Recover the parameter type list from a Metrowerks linkage name."""
    if '__' not in linkage:
        return None
    tail = linkage.split('__', 1)[1]
    for position, char in enumerate(tail):
        if char != 'F':
            continue
        parsed = _parse_mangled_types(tail[position + 1:])
        if parsed is not None:
            return parsed
    return None


def layout_for(type_name: str, layouts: dict) -> dict | None:
    name = type_name.strip()
    if name.startswith('class'):
        name = name[5:]
    return layouts.get(name) or layouts.get(type_name)


def format_layout(node: dict) -> list[str]:
    lines = []
    for member in node.get('members', [])[:40]:
        lines.append('    +0x%03x  %s  (%s)' % (
            int(member.get('offset', 0)), member.get('declaration',
                                                      member.get('name', '')),
            member.get('name', '')))
    return lines


def safe_name(text: str) -> str:
    return re.sub(r'[^A-Za-z0-9_]+', '_', text)


WORD_NUMBERS = {
    'one': 1, 'two': 2, 'three': 3, 'four': 4, 'five': 5,
    'six': 6, 'seven': 7, 'eight': 8, 'nine': 9, 'ten': 10,
}


def near_miss_ledger() -> dict[str, int]:
    """Map ledger names to their best recorded differing-word count.

    Rows without a measured count are skipped instead of being treated as
    zero-word misses.
    """
    if not STATUS.exists():
        return {}
    out: dict[str, int] = {}
    for line in STATUS.read_text(encoding='utf-8').splitlines():
        if ' near miss' not in line:
            continue
        match = re.match(r'\| `([^`]+)`', line)
        if not match:
            continue
        words: list[int] = []
        words += [int(value) for value in
                  re.findall(r'(\d+)\s*(?:differing\s+)?words?', line)]
        words += [int(value) for value in re.findall(r'(\d+)-word', line)]
        words += [(int(value) + 3) // 4 for value in
                  re.findall(r'(\d+)-byte\s+gap', line)]
        for written, value in WORD_NUMBERS.items():
            if re.search(r'\b%s\s+words?\b' % written, line, re.IGNORECASE):
                words.append(value)
        if words:
            out[match.group(1)] = min(words)
    return out


def ledger_words(name: str, ledger: dict[str, int]) -> int | None:
    base = name.split('__', 1)[0].lower()
    best = None
    for key, words in ledger.items():
        key_lower = key.lower()
        matched = key_lower == base
        if not matched and key_lower.endswith('*'):
            matched = base.startswith(key_lower[:-1])
        if not matched and len(key_lower) >= 6:
            matched = key_lower in base or base in key_lower
        if matched and (best is None or words < best):
            best = words
    return best


# -------------------------------------------------------------------- list

def cmd_list(args) -> int:
    left, symbols = remaining_ranges()
    report = load_report()
    rows = left
    if args.max_size:
        rows = [r for r in rows if r['size'] <= args.max_size]
    if args.unit:
        needle = args.unit.lower()
        rows = [r for r in rows if needle in r['unit'].lower()]
    if args.sort == 'size':
        rows.sort(key=lambda r: (r['size'], r['address']))
    elif args.sort == 'tractability':
        rows.sort(key=lambda r: (-(
            (r['ranked'] or {}).get('tractability') or 0), r['size']))
    shown = rows if args.limit <= 0 else rows[:args.limit]

    print('remaining ranges: %d of %d (verified ranges %d)' % (
        len(left), len(load_ranges()), len(load_verified())))
    if args.max_size or args.unit:
        print('filtered: %d' % len(rows))
    print()
    ledger = near_miss_ledger()
    header = ('%4s  %-10s %6s  %-26s %-34s %-22s %6s %5s %5s'
              % ('#', 'address', 'size', 'unit', 'symbol', 'family', 'score',
                 'calls', 'near'))
    print(header)
    print('-' * len(header))
    for pos, item in enumerate(shown, 1):
        entry = item['ranked'] or {}
        name = symbol_for(item['address'], item['names'], symbols)
        near = ledger_words(name, ledger)
        print('%4d  %-10s %6d  %-26s %-34s %-22s %6.2f %5s %5s' % (
            pos, '0x%08x' % item['address'], item['size'],
            item['unit'][:26], name[:34],
            (entry.get('family') or '-')[:22],
            entry.get('score') or 0.0, entry.get('calls', '-'),
            '%dw' % near if near is not None else '-'))

    if args.json:
        payload = []
        for item in rows:
            entry = item['ranked'] or {}
            name = symbol_for(item['address'], item['names'], symbols)
            payload.append({
                'address': '0x%08x' % item['address'],
                'size': item['size'],
                'unit': item['unit'],
                'symbol': name,
                'family': entry.get('family'),
                'score': entry.get('score'),
                'tractability': entry.get('tractability'),
                'calls': entry.get('calls'),
                'branches': entry.get('branches'),
                'blockers': entry.get('blockers') or [],
                'ledger_words': ledger_words(name, ledger),
            })
        Path(args.json).write_text(json.dumps(payload, indent=1) + '\n',
                                   encoding='utf-8')
        print('\nwrote %s' % args.json)

    if args.markdown:
        write_markdown(Path(args.markdown), left, rows, symbols, report)
        print('wrote %s' % args.markdown)
    return 0


def write_markdown(path: Path, left: list[dict], rows: list[dict],
                   symbols: dict[int, dict], report: dict) -> None:
    totals = report.get('totals') or {}
    lines = [
        '# Remaining retail ranges',
        '',
        'Generated by `decomp/tools/remaining.py list --write`.',
        '',
        '- identified ranges: %s' % totals.get('identified_functions',
                                               len(load_ranges())),
        '- verified (manifest + assembly): %d' % len(load_verified()),
        '- still open: %d' % len(left),
        '',
        '## Ranked worklist',
        '',
        '| # | address | size | unit | symbol | family | score | calls | blockers |',
        '|---|---------|------|------|--------|--------|-------|-------|----------|',
    ]
    for pos, item in enumerate(rows[:200], 1):
        entry = item['ranked'] or {}
        lines.append('| %d | 0x%08x | %d | %s | %s | %s | %.2f | %s | %s |' % (
            pos, item['address'], item['size'], item['unit'],
            symbol_for(item['address'], item['names'], symbols),
            entry.get('family') or '-', entry.get('score') or 0.0,
            entry.get('calls', '-'),
            ', '.join(entry.get('blockers') or []) or '-'))
    blocked = report.get('blocked') or []
    if blocked:
        lines += ['', '## Known blockers', '',
                  '| address | size | symbol | reason |',
                  '|---------|------|--------|--------|']
        for item in blocked[:60]:
            lines.append('| %s | %s | %s | %s |' % (
                item.get('address', ''), item.get('size', ''),
                item.get('symbol') or item.get('name') or '',
                item.get('reason') or item.get('blocker') or ''))
    units = report.get('units') or []
    if units:
        lines += ['', '## Units by opportunity', '',
                  '| unit | remaining | bytes |', '|------|-----------|-------|']
        for item in sorted(units, key=lambda u: -(u.get('rem_bytes') or 0))[:60]:
            lines.append('| %s | %s | %s |' % (
                item.get('unit', ''), item.get('remaining', ''),
                item.get('rem_bytes', '')))
    path.write_text('\n'.join(lines) + '\n', encoding='utf-8')


# ---------------------------------------------------------------- scaffold

def cmd_scaffold(args) -> int:
    ranges = load_ranges()
    symbols = load_symbols()
    item = find_range(args.target, ranges, symbols)
    if item is None:
        print('target not found: %s' % args.target, file=sys.stderr)
        return 1
    address = item['address']
    size = item['size']
    name = symbol_for(address, item['names'], symbols)
    out_dir = Path(args.out) if args.out else SCAFFOLD
    out_dir.mkdir(parents=True, exist_ok=True)
    stem = '%08x_%s' % (address, safe_name(name))

    disasm = run_objdump(address, size)
    dwarf = run_dwarf(address)
    callees = parse_callees(disasm, symbols)
    globals_found = parse_globals(disasm)
    layouts = load_json(LAYOUTS) if LAYOUTS.exists() else {}

    sub = {}
    params = []
    locals_ = []
    rows = []
    if dwarf and dwarf.get('functions'):
        function = dwarf['functions'][0]
        rows = [row for block in (function.get('source_lines') or [])
                for row in (block.get('rows') or [])]
        subs = function.get('subprograms') or []
        if subs:
            sub = subs[0]
            params = sub.get('formal_parameters') or []
            locals_ = sub.get('local_variables') or []

    mangled_types = demangle_param_types(name) or []
    signature_parts = []
    if len(mangled_types) > len(params):
        missing = len(mangled_types) - len(params)
        for index in range(missing):
            signature_parts.append('%s arg%d' % (mangled_types[index], index))
        for index, param in enumerate(params):
            signature_parts.append('%s %s' % (
                render_type(param.get('type')),
                param.get('name', 'arg%d' % (missing + index))))
    else:
        for param in params:
            signature_parts.append('%s %s' % (render_type(param.get('type')),
                                              param.get('name', 'arg')))
    signature = ', '.join(signature_parts) or 'void'
    return_type = render_type(sub.get('return_type'))

    # ---------------------------------------------------------------- markdown
    md = ['# %s  (0x%08x, %d bytes)' % (name, address, size), '']
    md.append('- unit: `%s`' % item['unit'])
    md.append('- linkage: `%s`' % name)
    if mangled_types:
        md.append('- mangled parameters: `%s`' % ', '.join(mangled_types))
    ledger = near_miss_ledger()
    ledger_best = ledger_words(name, ledger)
    if ledger_best is not None:
        md.append('- near-miss ledger: best %d differing word(s)' % ledger_best)
    if sub.get('name'):
        md.append('- DWARF name: `%s`' % sub['name'])
    md.append('')
    md.append('## Signature (DWARF)')
    md.append('')
    md.append('```cpp')
    md.append('%s %s(%s);' % (return_type, sub.get('name') or name,
                              signature))
    md.append('```')
    if params:
        md += ['', '| parameter | type | location |',
               '|-----------|------|----------|']
        for param in params:
            loc = param.get('location') or {}
            md.append('| `%s` | `%s` | %s %s |' % (
                param.get('name', ''), render_type(param.get('type')),
                loc.get('kind', ''), loc.get('register', '')))
    if locals_:
        md += ['', '| local | type | location |',
               '|-------|------|----------|']
        for local in locals_:
            loc = local.get('location') or {}
            md.append('| `%s` | `%s` | %s %s |' % (
                local.get('name', ''), render_type(local.get('type')),
                loc.get('kind', ''), loc.get('register', '')))
    if rows:
        md += ['', '## Line table', '', '| address | line |',
               '|---------|------|']
        for row in rows:
            md.append('| %s | %s |' % (row.get('address', ''),
                                       row.get('line', '')))
    md += ['', '## Disassembly', '', '```asm']
    for instr_addr, text in disasm:
        md.append('%08x  %s' % (instr_addr, text))
    md.append('```')
    if callees:
        md += ['', '## Callees', '', '| address | linkage | size |',
               '|---------|---------|------|']
        for callee in callees:
            md.append('| 0x%08x | `%s` | %d |' % (
                callee['address'], callee['linkage'], callee['size']))
    if globals_found:
        md += ['', '## Absolute references (best effort)', '',
               '| address | evidence |', '|---------|----------|']
        for g in globals_found[:40]:
            md.append('| 0x%08x | `%s` |' % (g['address'], g['via']))
    seen_types = set()
    for node in params + locals_:
        type_node = node.get('type') or {}
        ref = type_node.get('type_reference') or {}
        type_name = ref.get('name')
        if not type_name or type_name in seen_types:
            continue
        seen_types.add(type_name)
        layout = layout_for(type_name, layouts)
        if not layout:
            continue
        md += ['', '## Layout: %s' % type_name, '', '```']
        md += format_layout(layout)
        md.append('```')
    md += ['', '## Next steps', '', '```powershell',
           'python decomp/build/scaffold/%s_probe.py' % stem,
           '# after filling in the body, iterate automatically:',
           'python decomp/tools/auto_match.py --address 0x%x --source decomp/build/scaffold/%s.cpp' % (address, stem),
           '```', '']
    (out_dir / (stem + '.md')).write_text('\n'.join(md), encoding='utf-8')

    # ------------------------------------------------------------------- cpp
    cpp = ['// %s  0x%08x  (%d bytes)  from %s' % (
        sub.get('name') or name, address, size, item['unit']), '//',
        '// Scaffold generated by decomp/tools/remaining.py.  Fill in the body',
        '// from the disassembly in %s.md, then register only when the bytes' % stem,
        '// match exactly.']
    for callee in callees:
        if callee['linkage']:
            cpp.append('// callee 0x%08x  %s  (%d bytes)' % (
                callee['address'], callee['linkage'], callee['size']))
    for g in globals_found[:20]:
        cpp.append('// data   0x%08x  (DAT_%08x)' % (g['address'],
                                                    g['address']))
    cpp += ['', '// TODO: declare the classes/globals used by the body.', '',
            '%s %s(%s)' % (return_type, sub.get('name') or name, signature),
            '{', '    // TODO',
            '    return;' if return_type == 'void' else '    return 0;',
            '}', '']
    (out_dir / (stem + '.cpp')).write_text('\n'.join(cpp), encoding='utf-8')

    # ----------------------------------------------------------------- probe
    defsyms = []
    for callee in callees:
        if callee['linkage']:
            defsyms.append('%s=0x%x' % (callee['linkage'], callee['address']))
    for g in globals_found[:20]:
        defsyms.append('DAT_%08x=0x%x' % (g['address'], g['address']))
    probe = [
        'import sys',
        '',
        "sys.path.insert(0, 'decomp/build/tco-test')",
        "sys.path.insert(0, 'decomp/tools')",
        'from multi import run  # noqa: E402',
        'from pathlib import Path  # noqa: E402',
        '',
        "SRC = Path('decomp/build/scaffold/%s.cpp').read_text()" % stem,
        '',
        "if __name__ == '__main__':",
        "    run('%s', 0x%x, %d," % (stem, address, size),
        "        '%s', SRC," % name,
        '        (',
    ]
    for symbol in defsyms:
        probe.append("            '%s'," % symbol.replace("'", "\\'"))
    probe += ['        ), show=99)', '']
    (out_dir / (stem + '_probe.py')).write_text('\n'.join(probe),
                                                encoding='utf-8')

    # -------------------------------------------------------------- register
    register = [
        'python decomp/tools/register_function.py',
        '  --address 0x%x --size %d' % (address, size),
        '  --symbol %s' % name,
        '  --source src/%s/%s.cpp' % (safe_name(item['unit'].split('.')[0]),
                                        stem),
        '  --flag=-Cpp_exceptions=off --flag=-sdatathreshold=0',
        '  --flag=-opt --flag=full',
    ]
    for symbol in defsyms:
        register.append('  --defsym %s' % symbol)
    (out_dir / (stem + '_register.txt')).write_text('\n'.join(register) + '\n',
                                                    encoding='utf-8')

    print('scaffolded %s (0x%08x, %d bytes)' % (name, address, size))
    for suffix in ('.md', '.cpp', '_probe.py', '_register.txt'):
        print('  %s' % (out_dir / (stem + suffix)))
    print('  callees: %d, absolute refs: %d' % (len(callees),
                                                len(globals_found)))
    return 0


# ------------------------------------------------------------------ status

def cmd_match(args) -> int:
    """Delegate to auto_match.py (imported lazily to avoid a cycle)."""
    import auto_match

    argv = ['--address', args.target, '--source', str(args.source)]
    if args.size:
        argv += ['--size', str(args.size)]
    for value in args.defsym:
        argv += ['--defsym', value]
    for value in args.defsym_file:
        argv += ['--defsym-file', str(value)]
    for value in args.register_template:
        argv += ['--register-template', str(value)]
    argv += ['--jobs', str(args.jobs), '--beam', str(args.beam),
             '--budget', str(args.budget),
             '--max-generations', str(args.max_generations),
             '--patience', str(args.patience),
             '--toolchain', args.toolchain, '--opt=%s' % args.opt]
    if args.gp:
        argv += ['--gp', args.gp]
    if args.full_attempts:
        argv.append('--full-attempts')
    if args.out:
        argv += ['--out', args.out]
    return auto_match.main(argv)


def cmd_status(_args) -> int:
    ranges = load_ranges()
    verified = load_verified()
    manifest_addrs = {int(f['address'], 16)
                      for f in load_json(MANIFEST).get('functions', [])}
    asm_addrs = {int(f['address'], 16)
                 for f in load_json(ASM_MANIFEST).get('functions', [])}
    shared = manifest_addrs & asm_addrs
    left = [r for r in ranges if r['address'] not in verified]
    bytes_left = sum(r['size'] for r in left)
    bytes_total = sum(r['size'] for r in ranges)
    print('identified ranges : %d (%d bytes)' % (len(ranges), bytes_total))
    print('verified          : %d (%d manifest + %d assembly - %d shared)'
          % (len(verified), len(manifest_addrs), len(asm_addrs), len(shared)))
    print('verified bytes    : %d' % (bytes_total - bytes_left))
    print('remaining         : %d (%d bytes)' % (len(left), bytes_left))
    buckets = Counter()
    for item in left:
        size = item['size']
        buckets['<=64' if size <= 64 else '65-128' if size <= 128
                else '129-256' if size <= 256 else '257-512' if size <= 512
                else '>512'] += 1
    print('by size           : %s' % ', '.join(
        '%s=%d' % (key, buckets[key])
        for key in ('<=64', '65-128', '129-256', '257-512', '>512')))
    units = Counter(item['unit'] for item in left)
    print('top units         : %s' % ', '.join(
        '%s=%d' % (name, count) for name, count in units.most_common(8)))
    ledger = near_miss_ledger()
    if ledger:
        print('near-miss ledger  : %d entries, best %d word(s)' % (
            len(ledger), min(ledger.values())))
    return 0


# -------------------------------------------------------------------- main

def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description='Worklist and scaffold generator for remaining ranges.')
    sub = parser.add_subparsers(dest='command', required=True)

    listing = sub.add_parser('list', help='rank the remaining ranges')
    listing.add_argument('--limit', type=int, default=40,
                         help='rows to print (0 = all)')
    listing.add_argument('--max-size', type=int, default=0)
    listing.add_argument('--unit', default='')
    listing.add_argument('--sort', choices=('score', 'size', 'tractability'),
                         default='score')
    listing.add_argument('--json', default='')
    listing.add_argument('--markdown', default='')
    listing.add_argument('--write', action='store_true',
                         help='write decomp/build/REMAINING.md and .json')
    listing.set_defaults(func=cmd_list)

    scaffold = sub.add_parser('scaffold', help='write a target context bundle')
    scaffold.add_argument('target', help='address (0x...) or symbol substring')
    scaffold.add_argument('--out', default='')
    scaffold.set_defaults(func=cmd_scaffold)

    match = sub.add_parser('match',
                           help='iterative auto-match on a seed source')
    match.add_argument('target', help='address (0x...) or symbol substring')
    match.add_argument('--source', required=True,
                       help='seed C/C++ translation unit')
    match.add_argument('--size', type=int, default=0)
    match.add_argument('--defsym', action='append', default=[])
    match.add_argument('--defsym-file', action='append', default=[])
    match.add_argument('--register-template', action='append', default=[])
    match.add_argument('--jobs', type=int, default=8)
    match.add_argument('--beam', type=int, default=4)
    match.add_argument('--budget', type=int, default=400)
    match.add_argument('--max-generations', type=int, default=16)
    match.add_argument('--patience', type=int, default=5)
    match.add_argument('--gp', default=None)
    match.add_argument('--toolchain', default='3.0b38-030307')
    match.add_argument('--opt', default='-O3')
    match.add_argument('--full-attempts', action='store_true')
    match.add_argument('--out', default='')
    match.set_defaults(func=cmd_match)

    status = sub.add_parser('status', help='summary counts')
    status.set_defaults(func=cmd_status)

    args = parser.parse_args(argv)
    if args.command == 'list' and args.write:
        if not args.markdown:
            args.markdown = str(BUILD / 'REMAINING.md')
        if not args.json:
            args.json = str(BUILD / 'remaining.json')
    return args.func(args)


if __name__ == '__main__':
    sys.exit(main())
