"""List functions that need a same-file build with the function they call.

CodeWarrior allocates registers across a call to a function whose body it has
already seen in the same translation unit: when the callee does not touch a
caller-saved register (a0-a3, v1, t0-t9), the caller may keep a value there
across the call. A one-function build cannot reproduce that, because the
compiler then has to assume the callee clobbers every caller-saved register.

The signature in retail code is a caller-saved register that is read after a
jal before anything writes it. This tool reports each such call whose target is
in the same DWARF compilation unit, so the caller can be built with
tu_build_function.py together with the callee.

    python decomp/tools/ipa_candidates.py             # functions not yet in C
    python decomp/tools/ipa_candidates.py --all       # every function
    python decomp/tools/ipa_candidates.py 0x1b4560    # one function

To register such a function, put the static callee's source in the same file
and pass `--callee MANGLED=0xADDRESS` to register_function.py, which then
records a tu_build_function.py command (example: em2e_battle_mode_ck).

The same-file effect also shows when nothing is kept across the call: the
caller's temp registers (v0 against v1) and its delay-slot filling before a
direct call to a lower-address callee of the same file change (area206_prog
0x40c170, Em2e_damage_com_damage 0x370c60, build/fable/PATTERNS.md). No
register is read after the jal, so the scan above misses it. --parks builds
every near miss in the ledgers and flags the ones whose diff is register
names and nops only and that call a registered function lower in the same
file; try those with build/fable/tub.py (or tu_build_function.py --callee).

    python -B tools/ipa_candidates.py --parks            # every ledger
    python -B tools/ipa_candidates.py --parks --no-build # callee check only
    python -B tools/ipa_candidates.py --parks --ledger build/small/near_misses.txt
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402

CALLER_SAVED = {'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4',
                't5', 't6', 't7', 't8', 't9'}
REGISTER = re.compile(r'\b(zero|at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01]|gp|sp|fp|ra)\b')
NO_DESTINATION = re.compile(
    r'^(s[bhwdq]|sw[lr]|sd[lr]|swc1|sdc1|sqc2|b\w*|j|jr|mt\w*|ctc\w*|'
    r'teq|tne|syscall|break|sync|cache|nop|mult\w*|div\w*|madd\w*)$')
STOP = re.compile(r'^(jal|jalr|jr|j|eret)$')


def reads_writes(text):
    """(registers read, registers written) for one decoded instruction."""
    parts = text.split(None, 1)
    mnemonic = parts[0]
    operands = parts[1] if len(parts) > 1 else ''
    registers = REGISTER.findall(operands)
    if mnemonic == 'jalr':
        return set(registers), {'ra'}
    if NO_DESTINATION.match(mnemonic) or not registers:
        return set(registers), set()
    first = operands.split(',', 1)[0].strip()
    if not REGISTER.fullmatch(first):  # e.g. a float or COP2 destination
        return set(registers), set()
    return set(registers[1:]), {registers[0]}


def branch_targets(instructions):
    targets = set()
    for pc, info in instructions:
        target = wb.branch_target(info, pc)
        if target is not None and info['op'] != 3:
            targets.add(target)
    return targets


def coprocessor_reads_writes(info):
    """GPR use of the COP1/COP2 forms the workbench decoder leaves as op0x.."""
    from diffclass import reg
    op, rs, rt = info['op'], info['rs'], info['rt']
    if op in (0x31, 0x35, 0x39, 0x3d, 0x36, 0x3e):  # lwc1 ldc1 swc1 sdc1 lqc2 sqc2
        return {reg(rs)}, set()
    if op in (0x11, 0x12):
        if rs in (0, 1, 2):        # mfc1 dmfc1 cfc1 / qmfc2 cfc2
            return set(), {reg(rt)}
        if rs in (4, 5, 6):        # mtc1 dmtc1 ctc1 / qmtc2 ctc2
            return {reg(rt)}, set()
        return set(), set()
    return None


def live_across(instructions, index, targets=frozenset(), limit=48):
    """Caller-saved registers read after the call at `index` before a write.

    The scan stays inside the call's basic block: it stops at a label (where
    another path may have set the register) and after a branch.
    """
    found = []
    written = set()
    branch_seen = False
    for pc, info in instructions[index + 2:index + 2 + limit]:
        if pc in targets or branch_seen:
            break
        text = info['text']
        if wb.branch_target(info, pc) is not None:
            branch_seen = True  # its delay slot is still scanned
        mnemonic = text.split(None, 1)[0]
        reads, writes = coprocessor_reads_writes(info) or reads_writes(text)
        for register in sorted(reads & CALLER_SAVED - written):
            if register not in found:
                found.append(register)
        written |= writes
        if STOP.match(mnemonic):
            break
    return found


def unit_of(address):
    item = wb.inventory_index().get(int(address)) or {}
    units = item.get('compilation_units') or []
    return units[0].get('source') if units else None


def candidates(function):
    instructions = wb.instructions(function['address'], function['size'])
    unit = unit_of(function['address'])
    rows = []
    if unit is None:
        return rows
    targets = branch_targets(instructions)
    for index, (pc, info) in enumerate(instructions):
        if info['op'] != 3:
            continue
        target = ((pc + 4) & 0xf0000000) | (info['target'] << 2)
        if unit_of(target) != unit:
            continue
        registers = live_across(instructions, index, targets)
        if registers:
            rows.append({'site': pc, 'callee': target,
                         'callee_name': wb.symbol_at(target),
                         'registers': registers})
    return rows


# ---------------------------------------------------------------------------
# register-only parks with a lower same-file callee

BRANCH_MNEMONIC = re.compile(r'^(b\w*|j|jal)$')


def lower_callees(function):
    """Registered same-unit callees at a lower address, nearest first."""
    unit = unit_of(function['address'])
    matched = wb.manifest_by_address()
    rows = {}
    if unit is None:
        return []
    for pc, info in wb.instructions(function['address'], function['size']):
        if info['op'] != 3:
            continue
        target = ((pc + 4) & 0xf0000000) | (info['target'] << 2)
        if target >= int(function['address']) or target in rows:
            continue
        if target in matched and unit_of(target) == unit:
            rows[target] = {'callee': target, 'callee_name': wb.symbol_at(target),
                            'distance': int(function['address']) - target}
    return sorted(rows.values(), key=lambda row: row['distance'])


def shape_key(text):
    """An instruction with its register names and branch offsets removed."""
    mnemonic = text.split(None, 1)[0]
    if BRANCH_MNEMONIC.match(mnemonic):
        return REGISTER.sub('r', text.rsplit(',', 1)[0]) if ',' in text else mnemonic
    return REGISTER.sub('r', text)


def diff_shape(expected, actual):
    """(shape, extra): 'register-only', 'register+slots' or 'other'.

    register+slots: the same instructions once nops are dropped and register
    names ignored, in any order (a filled delay slot moves an instruction up).
    extra counts the instructions left over on either side for 'other'.
    """
    from collections import Counter  # noqa: PLC0415

    def texts(code):
        out = []
        for i in range(0, len(code) & ~3, 4):
            word = int.from_bytes(code[i:i + 4], 'little')
            text = wb.instruction_text(word)
            if text.startswith('op0x'):  # raw COP1/COP2 form: hide its GPR field
                op, rs = word >> 26, (word >> 21) & 31
                if op in (0x31, 0x35, 0x39, 0x3d, 0x36, 0x3e, 0x1e, 0x1f):
                    word &= ~(31 << 21)
                elif op in (0x11, 0x12) and rs in (0, 1, 2, 4, 5, 6):
                    word &= ~(31 << 16)
                text = 'op%08x' % word
            out.append(text)
        return out
    left, right = texts(expected), texts(actual)
    if [shape_key(t) for t in left] == [shape_key(t) for t in right]:
        return 'register-only', 0
    a = Counter(shape_key(t) for t in left if t != 'nop')
    b = Counter(shape_key(t) for t in right if t != 'nop')
    extra = sum(((a - b) + (b - a)).values())
    return ('register+slots' if extra == 0 else 'other'), extra


def park_shape(row):
    """Build a ledger row's draft; (shape, words, note)."""
    import shuffle  # noqa: PLC0415  (ledger parsing and draft loading)
    target, reason = shuffle.target_for_row(row)
    if target is None:
        return None, None, reason
    work = TOOLS.parent / 'build' / 'ipa_parks' / ('%x' % row['address'])
    result = wb.build_score(target.source, target.function, target.config, work=work)
    if result.get('error'):
        return None, None, 'build error: ' + result['error'][:120]
    image = wb.Elf(str(work / 'candidate.elf'))
    symbol = target.function['symbol']
    try:
        got, got_size = image.function(symbol)
    except Exception:  # noqa: BLE001
        got = image.functions_at(int(target.function['address']))
        got, got_size = image.function(got[0])
    actual = image.code(got, got_size & ~3)
    expected = wb.retail_code(int(target.function['address']), int(target.function['size']))
    if result['ok']:
        return 'matched', 0, ''
    shape, extra = diff_shape(expected, actual)
    return shape, result['diff'], ('%d instructions differ beyond registers/nops' % extra
                                   if extra else '')


def parks(ledgers, build=True):
    import shuffle  # noqa: PLC0415
    paths = ledgers or sorted(set((TOOLS.parent / 'build').glob('*/near*miss*.txt')))
    rows = shuffle.ledger_rows(paths)
    report = []
    for address, row in sorted(rows.items()):
        try:
            function = wb.resolve(hex(address), quiet=True)
        except SystemExit:
            continue
        callees = lower_callees(function)
        entry = {'address': wb.hexaddr(address), 'name': function.get('name'),
                 'words': row.get('words'), 'ledger': row['ledger'],
                 'source': row.get('source'), 'callees': callees,
                 'kept': [dict(r, callee=wb.hexaddr(r['callee'])) for r in candidates(function)]}
        if callees and build:
            entry['shape'], entry['built_words'], entry['note'] = park_shape(row)
        report.append(entry)
    flagged = 0
    for entry in report:
        if not entry['callees']:
            continue
        shape = entry.get('shape')
        note = entry.get('note') or ''
        near = note.startswith(('1 ', '2 ')) and 'beyond' in note
        hit = shape in ('register-only', 'register+slots') or near or bool(entry['kept'])
        flagged += hit
        callee = entry['callees'][0]
        print('%s %s %-34s %5s words  %-15s nearest %s (0x%x, %d bytes lower)%s' % (
            '*' if hit else ' ', entry['address'], entry['name'],
            entry.get('built_words', entry['words']), shape or '-',
            callee['callee_name'], callee['callee'], callee['distance'],
            '  ' + entry['note'] if entry.get('note') else ''))
    print('%d parks; %d call a registered lower same-file function; %d flagged (*)'
          % (len(report), sum(1 for e in report if e['callees']), flagged))
    return report


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('functions', nargs='*', help='addresses or names')
    parser.add_argument('--all', action='store_true', help='scan every DWARF function')
    parser.add_argument('--json', type=Path, help='write the report here')
    parser.add_argument('--parks', action='store_true',
                        help='near misses whose diff is registers/nops only and that '
                             'call a registered lower same-file function')
    parser.add_argument('--ledger', type=Path, action='append',
                        help='near-miss ledger for --parks (default: build/*/near*miss*.txt)')
    parser.add_argument('--no-build', action='store_true',
                        help='--parks without building the drafts')
    args = parser.parse_args(argv)

    if args.parks:
        report = parks(args.ledger, build=not args.no_build)
        if args.json:
            args.json.write_text(json.dumps(report, indent=1, default=str), encoding='utf-8')
        return 0

    if args.functions:
        functions = [wb.resolve(name) for name in args.functions]
    else:
        matched = set(wb.manifest_by_address())
        functions = []
        for address, item in sorted(wb.inventory_index().items()):
            if not args.all and address in matched:
                continue
            functions.append({'address': address, 'size': item['size'],
                              'name': (item.get('names') or ['?'])[0]})

    report = []
    for function in functions:
        rows = candidates(function)
        if rows:
            report.append({'address': wb.hexaddr(function['address']),
                           'name': function.get('name'), 'size': function['size'],
                           'calls': [dict(row, site=wb.hexaddr(row['site']),
                                          callee=wb.hexaddr(row['callee']),
                                          callee_in_c=row['callee'] in wb.manifest_by_address())
                                     for row in rows]})
    for entry in report:
        calls = '; '.join('%s via %s' % (call['callee_name'], ','.join(call['registers']))
                          for call in entry['calls'])
        print('%s %-36s %6d  %s' % (entry['address'], entry['name'], entry['size'], calls))
    print('%d of %d functions keep a caller-saved register across a same-unit call'
          % (len(report), len(functions)))
    if args.json:
        args.json.write_text(json.dumps(report, indent=1), encoding='utf-8')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
