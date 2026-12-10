"""Recover VU memory operands missing from Ghidra drafts.

Enumerates R5900 lqc2/sqc2 sites and emits a candidate only for a single
vf0 store with a verified absolute or argument-relative destination.
"""

import argparse
from collections import Counter
import json
from pathlib import Path
import re
import shutil
import struct

from match import Elf


def signed16(word):
    value = word & 0xffff
    return value - 0x10000 if value & 0x8000 else value


def memory_sites(code, address):
    words = [word for word, in struct.iter_unpack('<I', code)]
    barriers = set()
    call_returns = set()
    for index, word in enumerate(words):
        op = word >> 26
        if op in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (
                op in (16, 17, 18) and (word >> 21) & 31 == 8):
            barriers.update((index + 1 + signed16(word), index + 2))
        elif op in (2, 3, 29):
            target = ((address + index * 4 + 4) & 0xf0000000) | ((word & 0x3ffffff) << 2)
            barriers.add((target - address) // 4)
            (barriers if op == 2 else call_returns).add(index + 2)
        elif op == 0 and word & 63 in (8, 9):
            (call_returns if word & 63 == 9 and (word >> 11) & 31 == 31 else barriers).add(index + 2)

    known = {0: 0}
    origins = {reg: (reg - 4, (), 0) for reg in range(4, 12)}
    preserved = {0, *range(16, 24), 29, 30}
    sites = []
    for index, word in enumerate(words):
        if index in barriers:
            known = {0: 0}
            origins.clear()
        elif index in call_returns:
            known = {reg: value for reg, value in known.items() if reg in preserved}
            origins = {reg: value for reg, value in origins.items() if reg in preserved}
        op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
        origin = origins.get(rs)
        if origin is not None:
            arg, fields, adjustment = origin
            effective = adjustment + signed16(word)
        if op in (0x36, 0x3e):
            absolute = (known[rs] + signed16(word)) & 0xffffffff if rs in known else None
            sites.append(dict(pc=hex(address + index * 4), kind='lqc2' if op == 0x36 else 'sqc2',
                              vector=rt, base=rs, offset=signed16(word),
                              absolute=None if absolute is None else hex(absolute),
                              origin=None if origin is None else {
                                  'incoming_gpr_slot': arg, 'field_loads': list(fields),
                                  'offset': effective,
                              }))
        elif op == 0x0f:
            known[rt] = (word & 0xffff) << 16
            origins.pop(rt, None)
        elif op in (9, 13, 25):
            if rs not in known:
                known.pop(rt, None)
            elif op == 13:
                known[rt] = known[rs] | (word & 0xffff)
            else:
                known[rt] = (known[rs] + signed16(word)) & 0xffffffff
            if origin is not None and op in (9, 25):
                origins[rt] = (arg, fields, effective)
            else:
                origins.pop(rt, None)
        elif op == 0 and word & 63 in (0x21, 0x25, 0x2d) and 0 in (rs, rt):
            destination = (word >> 11) & 31
            source = rs or rt
            if source in known:
                known[destination] = known[source]
            else:
                known.pop(destination, None)
            if source in origins:
                origins[destination] = origins[source]
            else:
                origins.pop(destination, None)
        elif op == 0x23:
            known.pop(rt, None)
            if origin is not None:
                origins[rt] = (arg, (*fields, effective), 0)
            else:
                origins.pop(rt, None)
        elif op in (0, 8, 10, 11, 12, 14, 24, 26, 27, 28, 30, *range(32, 40), 48, 52, 55):
            destination = (word >> 11) & 31 if op in (0, 28) else rt
            known.pop(destination, None)
            origins.pop(destination, None)
        elif op in (16, 17, 18):
            if rs in (0, 1, 2, 3):
                known.pop(rt, None)
                origins.pop(rt, None)
        elif op in (3, 29):
            known.pop(31, None)
            origins.pop(31, None)
        elif op not in (1, 4, 5, 6, 7, 20, 21, 22, 23, 40, 41, 42, 43, 44, 45, 46, 49, 57, 61, 63):
            known = {0: 0}
            origins.clear()
        known[0] = 0
        origins.pop(0, None)
    return sites


def rewrite_vf0(text, store, symbol):
    if store['vector'] != 0 or len(re.findall(r'\b_sqc2\s*\(', text)) != 1:
        return None
    absolute = store['absolute']
    call = re.compile(r'^[ \t]*_sqc2\s*\(\s*in_vf0\s*\)\s*;', re.M)
    if absolute and int(absolute, 16) % 16 == 0 and call.search(text):
        operand = f'(void*){absolute}'
        return call.sub(lambda _: f'  asm("sqc2 $vf0,0(%0)" : : "r"({operand}) : "memory");',
                        text)

    origin = store['origin']
    if not origin or origin['incoming_gpr_slot'] != 0 or origin['field_loads']:
        return None
    assignment = re.compile(
        r'(?m)^[ \t]*(\w+)\s*=\s*_sqc2\s*\(\s*in_vf0\s*\)\s*;\s*'
        r'\*\(unsigned char\s*\(\*\)\s*\[16\]\s*\)'
        r'\(\(\(char\s*\*\)(\w+)\s*\+\s*(0x[\da-fA-F]+|\d+)\)\)'
        r'\s*=\s*\1\s*;')
    match = assignment.search(text)
    if not match or int(match[3], 0) != origin['offset']:
        return None
    if len(re.findall(r'\b' + re.escape(match[1]) + r'\b', text)) != 3:
        return None
    variable = match[2]
    receiver = re.search(r'\b' + re.escape(variable) + r'\s*=\s*\([^;]*\)this\s*;', text)
    first_parameter = re.search(r'\b' + re.escape(symbol.split('__', 1)[0])
                                + r'\(\s*([^,]+)', text)
    first_arg = ('__F' in symbol and first_parameter
                 and re.search(r'\b' + re.escape(variable) + r'\b', first_parameter[1]))
    if not (receiver or first_arg):
        return None
    # Keep the displacement on the instruction when retail uses the incoming
    # pointer directly. Otherwise let the compiler materialize the address.
    offset = store['offset']
    delta = origin['offset'] - offset
    operand = variable if delta == 0 else f'(char*){variable} + {delta}'
    replacement = f'  asm("sqc2 $vf0,{offset}(%0)" : : "r"({operand}) : "memory");'
    return text[:match.start()] + replacement + text[match.end():]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('backlog', type=Path)
    parser.add_argument('--retail', type=Path, default=Path('SLES_529.50'))
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    retail = Elf(args.retail)
    backlog = json.loads(args.backlog.read_text(encoding='utf-8'))
    if backlog['retail_sha256'] != retail.sha256:
        parser.error('backlog describes a different retail executable')
    drafts = args.output / 'drafts'
    drafts.mkdir(parents=True, exist_ok=True)
    rows = []
    for entry in backlog['functions']:
        if not entry['drafts'] or entry['status'] == 'exact':
            continue
        seed = Path(entry['drafts'][0])
        if not seed.is_file():
            continue
        text = seed.read_text(encoding='utf-8-sig')
        if not re.search(r'\b_(?:lqc2|sqc2|vadd|vsub)\s*\(', text):
            continue
        addr = int(entry['address'], 16)
        sites = memory_sites(retail.loaded_bytes(addr, entry['size']), addr)
        row = dict(address=entry['address'], symbol=entry['symbol'], size=entry['size'],
                   source=str(seed), sites=sites, status='needs_operand_recovery')
        stores = [site for site in sites if site['kind'] == 'sqc2']
        repaired = rewrite_vf0(text, stores[0], entry['symbol']) if len(stores) == 1 else None
        if repaired:
            source = drafts / (entry['address'] + '.cpp')
            source.write_text(repaired, encoding='utf-8')
            sidecar = seed.with_suffix('.defsyms')
            if sidecar.is_file():
                shutil.copyfile(sidecar, source.with_suffix('.defsyms'))
            row.update(status='candidate', repaired=str(source))
        rows.append(row)
    report = dict(functions=rows, status_counts=dict(Counter(row['status'] for row in rows)),
                  memory_sites=sum(len(row['sites']) for row in rows),
                  resolved_absolute=sum(site['absolute'] is not None
                                        for row in rows for site in row['sites']),
                  resolved_arguments=sum(site['origin'] is not None and not site['origin']['field_loads']
                                         for row in rows for site in row['sites']),
                  resolved_field_loads=sum(site['origin'] is not None and bool(site['origin']['field_loads'])
                                          for row in rows for site in row['sites']))
    path = args.output / 'report.json'
    path.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print({key: val for key, val in report.items() if key != 'functions'})
    print(path)


if __name__ == '__main__':
    main()
