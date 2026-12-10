#!/usr/bin/env python3
"""semdiff.py - what a draft does differently from retail, in source terms.

A word diff tells you *where* the bytes differ; most near misses are fixed by
knowing *what* differs: a missing call, a wrong argument, a case value, a field
offset, a global, a float constant, the stack frame.  semdiff builds the draft
once, reads both instruction streams into facts, compares the facts and prints
notes such as

    calls   missing se_call(0x903090c, a1, a1+0x90, 0, 0, 0) after com_wep_ex_motion_set
    args    malloc: arg2 retail 16, draft -10560
    cases   retail compares 4 7 10 13, draft 1 13
    fields  +0x76c (lw) retail only; draft has +0x768 (lw): layout shifted by 4?
    floats  retail 1.4, draft 0.8

then matches what is left against the symptom list of TOOLS.md section 6
(`lint` rules at the bottom of this file) and prints the matching trick.

    python -B tools/semdiff.py build/families/port/34da40/build.py
    python -B tools/semdiff.py 0x34da40            # finds build/*/<addr>/build.py
    python -B tools/semdiff.py 0x34da40 --retail   # retail facts only (no draft)
    python -B tools/semdiff.py --batch build/families/near_miss.txt   # one line each

Exit code 0 always; this is a reading aid.  It never edits the draft.
"""
from __future__ import annotations

import argparse
import difflib
import re
import struct
import sys
from collections import Counter
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402

REG = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3',
       't4', 't5', 't6', 't7', 's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7',
       't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']
ARG_REGS = [4, 5, 6, 7, 8, 9, 10, 11]          # a0-a3, t0-t3 (EABI)
FARG_REGS = [12, 13, 14, 15, 16, 17, 18, 19]
LOADS = {0x20: 'lb', 0x24: 'lbu', 0x21: 'lh', 0x25: 'lhu', 0x23: 'lw', 0x27: 'lwu',
         0x37: 'ld', 0x31: 'lwc1', 0x1e: 'lq'}
STORES = {0x28: 'sb', 0x29: 'sh', 0x2b: 'sw', 0x3f: 'sd', 0x39: 'swc1', 0x1f: 'sq'}
WIDTH = {'lb': 1, 'lbu': 1, 'sb': 1, 'lh': 2, 'lhu': 2, 'sh': 2, 'lw': 4, 'lwu': 4,
         'sw': 4, 'lwc1': 4, 'swc1': 4, 'ld': 8, 'sd': 8, 'lq': 16, 'sq': 16}


def s16(value):
    return (value ^ 0x8000) - 0x8000


def as_float(bits):
    value = struct.unpack('<f', struct.pack('<I', bits & 0xffffffff))[0]
    text = ('%.6g' % value)
    return text


def name_of(address):
    if not address:
        return '0'
    symbol = wb.symbol_at(address) or ''
    if symbol.startswith('FUN_'):
        return hex(address)
    return symbol.split('__')[0] or hex(address)


# ---------------------------------------------------------------------------
# facts from one instruction stream


class Facts:
    def __init__(self, code, address, gp=0x4b8a70):
        self.address = address
        self.words = [int.from_bytes(code[i:i + 4], 'little') for i in range(0, len(code) - 3, 4)]
        self.gp = gp
        self.calls = []          # (index, label, args)
        self.compares = Counter()  # immediates compared against
        self.immediates = Counter()
        self.fields = Counter()  # (op, offset) on non-sp/gp bases
        self.globals = Counter()  # absolute and gp-relative addresses
        self.floats = Counter()
        self.frame = 0
        self.saved = set()
        self.ops = Counter()     # mnemonic-ish counts for lint rules
        self.sequences = []      # small decoded strings for lint rules
        self.sreg_use = {}       # s-register -> Counter of (op, offset) it is the base of
        self.analyse()

    def analyse(self):
        regs = {}                # reg -> symbolic value (int constant or text)
        fregs = {}
        words = self.words
        hi = {}
        for index, word in enumerate(words):
            op, rs, rt, rd = word >> 26, (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
            imm, fn = word & 0xffff, word & 0x3f
            text = ''
            if op == 0x0f:                                     # lui
                regs[rt] = (imm << 16) & 0xffffffff
                hi[rt] = regs[rt]
                text = 'lui'
            elif op in (0x09, 0x19):                           # addiu / daddiu
                if rs == 0:
                    regs[rt] = s16(imm)
                    self.immediates[s16(imm)] += 1
                elif rs in hi and isinstance(regs.get(rs), int):
                    value = (regs[rs] + s16(imm)) & 0xffffffff
                    regs[rt] = value
                    if value > 0x400000:
                        self.globals[value] += 1
                elif rs == 29:
                    if rt == 29 and s16(imm) < 0:
                        self.frame = -s16(imm)
                    regs[rt] = 'sp+%d' % s16(imm)
                elif rs in regs and isinstance(regs[rs], str):
                    regs[rt] = '%s+0x%x' % (regs[rs], s16(imm)) if s16(imm) >= 0 else '%s-0x%x' % (regs[rs], -s16(imm))
                else:
                    regs[rt] = '%s+0x%x' % (REG[rs], s16(imm)) if s16(imm) >= 0 else '%s-0x%x' % (REG[rs], -s16(imm))
                text = 'addiu'
            elif op == 0x0d:                                   # ori
                base = regs.get(rs, 0) if rs else 0
                regs[rt] = (base | imm) if isinstance(base, int) else '%s|0x%x' % (base, imm)
                if rs == 0:
                    self.immediates[imm] += 1
                text = 'ori'
                if index and words[index - 1] >> 26 == 0x0c:  # andi then ori
                    self.sequences.append('andi+ori')
            elif op == 0x0c:
                text = 'andi'
                self.immediates[imm] += 1
                self.ops['andi_%x' % imm] += 1
                regs.pop(rt, None)
            elif op in (0x0a, 0x0b):                           # slti / sltiu
                self.compares[s16(imm) if op == 0x0a else imm] += 1
                regs.pop(rt, None)
                text = 'slti'
            elif op in (0x04, 0x05):                           # beq / bne
                for r in (rs, rt):
                    if r and isinstance(regs.get(r), int) and abs(regs[r]) < 0x10000:
                        self.compares[regs[r]] += 1
            elif op == 0x03:                                   # jal
                target = ((self.address + index * 4 + 4) & 0xf0000000) | ((word & 0x3ffffff) << 2)
                self.calls.append((index, name_of(target), self.args(index, regs, fregs)))
                text = 'jal'
            elif op == 0 and fn == 0x09:                       # jalr
                label = 'jalr'
                for back in range(max(0, index - 4), index):
                    prev = words[back]
                    if prev >> 26 == 0x23 and (prev >> 16) & 31 == rs:
                        label = 'vcall+0x%x' % s16(prev & 0xffff)
                self.calls.append((index, label, self.args(index, regs, fregs)))
            elif op == 0 and fn in (0x2d, 0x25, 0x21) and rt == 0:  # move
                regs[rd] = regs.get(rs, REG[rs]) if rs else 0
            elif op == 0x11 and rs == 4:                       # mtc1
                if isinstance(regs.get(rt), int):
                    fregs[rd] = as_float(regs[rt])
                    self.floats[fregs[rd]] += 1
            elif op == 0x11 and rs == 0x10 and fn == 0x06:     # mov.s
                fregs[(word >> 6) & 31] = fregs.get(rd, 'f%d' % rd)
            elif op in LOADS or op in STORES:
                kind = LOADS.get(op) or STORES.get(op)
                base = rs
                if base == 28:
                    self.globals[(self.gp + s16(imm)) & 0xffffffff] += 1
                elif base in hi and isinstance(regs.get(base), int) and regs[base] > 0x400000:
                    self.globals[(regs[base] + s16(imm)) & 0xffffffff] += 1
                elif base != 29:
                    self.fields[(kind, s16(imm))] += 1
                    if 16 <= base <= 23:
                        self.sreg_use.setdefault(base, Counter())[(kind, s16(imm))] += 1
                elif kind in ('sd', 'sq') and rt >= 16:
                    self.saved.add(rt)
                if op in LOADS and op not in (0x31,):
                    regs[rt] = '[%s+0x%x]' % (REG[base], s16(imm)) if base != 29 else 'stack'
                if op == 0x31:
                    fregs[rt] = '[%s+0x%x]' % (REG[base], s16(imm))
                text = kind
            elif op == 0 and fn in (0x3c, 0x3f) and (word >> 6) & 31 == 16:
                self.ops['dsll32/dsra32 16'] += 1
            if text:
                self.ops[text] += 1
            # a register written by an instruction we do not model is unknown
            if op == 0 and fn not in (0x08, 0x09) and rd and not (fn in (0x2d, 0x25, 0x21) and rt == 0):
                regs.pop(rd, None)
            elif op in (0x1c, 0x0e, 0x18, 0x0a, 0x0b) and rt:
                regs.pop(rt, None)                            # mmi, xori, daddi, slt*
            elif op == 0x11 and rs == 0:                       # mfc1
                regs.pop(rt, None)
            elif op == 0x11 and rs == 0x10 and fn not in (0x06,) and fn < 0x30:
                fregs.pop((word >> 6) & 31, None)             # float arithmetic result
            # caller-saved registers do not survive a call (after its delay slot)
            if index and (words[index - 1] >> 26 == 0x03 or
                          (words[index - 1] >> 26 == 0 and words[index - 1] & 0x3f == 0x09)):
                for r in list(range(2, 16)) + [24, 25]:
                    regs.pop(r, None)
                for r in range(0, 20):
                    fregs.pop(r, None)
                regs[2] = 'ret'

    def args(self, index, regs, fregs):
        """Argument registers at a call (the delay slot runs before the call)."""
        regs = dict(regs)
        if index + 1 < len(self.words):
            delay = self.words[index + 1]
            op, rs, rt = delay >> 26, (delay >> 21) & 31, (delay >> 16) & 31
            if op in (0x09, 0x19):
                if rs == 0:
                    regs[rt] = s16(delay & 0xffff)
                elif rs == 29:
                    regs[rt] = 'sp+%d' % s16(delay & 0xffff)
                elif isinstance(regs.get(rs), int):
                    regs[rt] = (regs[rs] + s16(delay & 0xffff)) & 0xffffffff
                else:
                    regs[rt] = '%s+0x%x' % (regs.get(rs, REG[rs]), delay & 0xffff)
            elif op == 0x0d:
                base = regs.get(rs, 0) if rs else 0
                regs[rt] = (base | (delay & 0xffff)) if isinstance(base, int) else '?'
            elif op == 0 and (delay & 0x3f) in (0x2d, 0x25) and rt == 0:
                rd = (delay >> 11) & 31
                regs[rd] = regs.get(rs, REG[rs]) if rs else 0
            elif op == 0:
                regs.pop((delay >> 11) & 31, None)
            elif op not in (0x28, 0x29, 0x2b, 0x3f, 0x39, 0x1f, 0x04, 0x05):
                if op == 0x31:
                    fregs = dict(fregs)
                    fregs[rt] = '[%s+0x%x]' % (REG[rs], delay & 0xffff)
                elif op == 0x11 and rs == 4:
                    fregs = dict(fregs)
                    fregs[(delay >> 11) & 31] = as_float(regs[rt]) if isinstance(regs.get(rt), int) else '?'
                else:
                    regs.pop(rt, None)
        out = []
        for r in ARG_REGS:
            value = regs.get(r)
            out.append(fmt(value) if value is not None else '?')
        while out and out[-1] == '?':
            out.pop()
        floats = [str(fregs[r]) for r in FARG_REGS if r in fregs]
        return out, floats


def fmt(value):
    if isinstance(value, int):
        if value > 0x400000:
            return name_of(value) if not name_of(value).startswith('0x') else hex(value)
        return str(value) if -1024 < value < 1024 else hex(value & 0xffffffff)
    return str(value)


def call_text(call):
    _, label, (args, floats) = call
    shown = ', '.join(args)
    if floats:
        shown += (' | f: ' + ', '.join(floats))
    return '%s(%s)' % (label, shown)


# ---------------------------------------------------------------------------
# comparison


def compare(retail, draft):
    notes = []
    # frame
    if retail.frame != draft.frame or len(retail.saved) != len(draft.saved):
        notes.append(('frame', 'stack %d vs draft %d, saved regs %d vs %d%s' % (
            retail.frame, draft.frame, len(retail.saved), len(draft.saved),
            ' (draft keeps a value alive the original recomputes, or a local is missing)'
            if len(draft.saved) != len(retail.saved) else '')))
    # calls, aligned by name
    a = [c[1] for c in retail.calls]
    b = [c[1] for c in draft.calls]
    matcher = difflib.SequenceMatcher(None, a, b, autojunk=False)
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == 'equal':
            for i, j in zip(range(i1, i2), range(j1, j2)):
                ra, rf = retail.calls[i][2]
                da, df = draft.calls[j][2]
                diffs = []
                for k in range(max(len(ra), len(da))):
                    x = ra[k] if k < len(ra) else '-'
                    y = da[k] if k < len(da) else '-'
                    if x != y and '?' not in (x, y) and '-' not in (x, y) and not (x.startswith(('[', 's', 'a', 'v', 't')) and
                                                             y.startswith(('[', 's', 'a', 'v', 't'))):
                        diffs.append('arg%d retail %s, draft %s' % (k, x, y))
                if rf != df and rf and df:
                    diffs.append('floats retail %s, draft %s' % (', '.join(rf), ', '.join(df)))
                if diffs:
                    notes.append(('args', '%s: %s' % (a[i], '; '.join(diffs))))
            continue
        before = a[i1 - 1] if i1 else 'start'
        if tag in ('delete', 'replace'):
            for i in range(i1, i2):
                notes.append(('calls', 'missing %s (after %s)' % (call_text(retail.calls[i]), before)))
        if tag in ('insert', 'replace'):
            for j in range(j1, j2):
                notes.append(('calls', 'extra %s (retail has no such call here)' % call_text(draft.calls[j])))
    # compares (switch cases, limits)
    rc, dc = set(retail.compares), set(draft.compares)
    if rc != dc:
        notes.append(('cases', 'retail compares %s; draft %s' % (
            ' '.join(str(v) for v in sorted(rc)) or '-', ' '.join(str(v) for v in sorted(dc)) or '-')))
    # globals
    rg, dg = set(retail.globals), set(draft.globals)
    for address in sorted(rg - dg):
        notes.append(('globals', 'retail uses %s (0x%x), draft does not' % (name_of(address), address)))
    for address in sorted(dg - rg):
        notes.append(('globals', 'draft uses %s (0x%x), retail does not' % (name_of(address), address)))
    # fields
    rf, df = set(retail.fields), set(draft.fields)
    only_r, only_d = sorted(rf - df, key=lambda x: x[1]), sorted(df - rf, key=lambda x: x[1])
    deltas = Counter()
    for kind, off in only_r:
        for kind2, off2 in only_d:
            if WIDTH.get(kind) == WIDTH.get(kind2):
                deltas[off - off2] += 1
    for kind, off in only_r:
        notes.append(('fields', 'retail %s +0x%x, draft never touches it' % (kind, off)))
    for kind, off in only_d:
        notes.append(('fields', 'draft %s +0x%x, retail never touches it' % (kind, off)))
    if deltas:
        delta, count = deltas.most_common(1)[0]
        if count >= 2 and delta:
            notes.append(('fields', 'several fields are off by %+d (0x%x): a pad or the base offset of a '
                                    'class/sub-object is wrong' % (delta, abs(delta))))
    # floats
    rfl, dfl = set(retail.floats), set(draft.floats)
    if rfl != dfl:
        notes.append(('floats', 'retail %s; draft %s' % (', '.join(sorted(rfl)) or '-', ', '.join(sorted(dfl)) or '-')))
    # immediates
    ri, di = set(retail.immediates), set(draft.immediates)
    gone = sorted(ri - di)
    extra = sorted(di - ri)
    if gone or extra:
        notes.append(('consts', 'retail only %s; draft only %s' % (
            ' '.join(str(v) for v in gone[:12]) or '-', ' '.join(str(v) for v in extra[:12]) or '-')))
    return notes


# ---------------------------------------------------------------------------
# lint: symptoms from TOOLS.md section 6


def lint(retail, draft, result):
    hints = []
    if draft.ops['dsll32/dsra32 16'] > retail.ops['dsll32/dsra32 16']:
        hints.append('extra dsll32/dsra32 16 (sign-extension): a `short` local or return; use `int` '
                     'and cast at the use [Pos_set, Dir_get]')
    if retail.ops['dsll32/dsra32 16'] > draft.ops['dsll32/dsra32 16']:
        hints.append('retail re-sign-extends a short: declare the callee as returning int and cast '
                     'with (short) at the use')
    if 'andi+ori' in retail.sequences and 'andi+ori' not in draft.sequences:
        hints.append('retail has andi then ori before a branch: `x & A | B` precedence slip; '
                     'write it literally [Set_stick_blood]')
    if retail.ops['andi_ff'] > draft.ops['andi_ff']:
        hints.append('retail masks with andi 0xff more often: a value is unsigned char in the '
                     'original (parameter, local or inline helper argument)')
    if draft.ops['andi_ff'] > retail.ops['andi_ff']:
        hints.append('draft masks with andi 0xff more often: a char local/parameter should be int')
    if retail.frame == draft.frame and len(retail.saved) == len(draft.saved) and \
            [c[1] for c in retail.calls] == [c[1] for c in draft.calls] and \
            set(retail.fields) == set(draft.fields) and set(retail.compares) == set(draft.compares) and \
            set(retail.immediates) == set(draft.immediates) and result.get('diff', 0) > 0:
        hints.append('same calls, fields and frame: likely register allocation or order only; try '
                     '`shuffle.py run` (dup_local, inline_operand, --preset regalloc for decl_move), reverse the '
                     'function-scope declaration order (last declared gets the lowest sN) and the '
                     'section-6 register tricks')
    if retail.frame > draft.frame and len(retail.saved) > len(draft.saved):
        hints.append('retail saves one more register: it keeps a pointer the draft recomputes '
                     '(e.g. a second pointer to the same sub-object [om3a_explode]) or a value read '
                     'before a call into an int local [Pos_set]')
    if draft.frame > retail.frame and len(draft.saved) > len(retail.saved):
        hints.append('draft saves one more register: a macro or expression gets CSE\'d into a saved '
                     'register; use a real member, or read it again at each use [om21_stage_explode]')
    perm = sreg_permutation(retail, draft)
    if perm:
        hints.append('saved registers are permuted (%s). MWCC gives the LAST declared function-scope '
                     'local the lowest s-register: declare the locals uninitialised at the top in '
                     'reverse order of retail ownership (owner of the highest sN first), assign them '
                     'later in code order [fable PATTERNS.md part 3, shadowmap_draw]; '
                     '`shuffle.py --preset regalloc` (decl_move) searches the same space'
                     % ', '.join('retail %s = draft %s' % (REG[a], REG[b]) for a, b in perm))
    rj = sum(1 for c in retail.calls if c[1].startswith('vcall'))
    dj = sum(1 for c in draft.calls if c[1].startswith('vcall'))
    if rj != dj:
        hints.append('virtual call count differs (%d vs %d): vtable slot n is at +8+4n' % (rj, dj))
    size_delta = result.get('candidate_size', 0) - result.get('expected_size', 0)
    if size_delta and abs(size_delta) <= 8 and not [n for n in hints if 'register' in n]:
        hints.append('size off by %d bytes: a return in a different place (one shared `return 0` vs '
                     'early returns [Pl_walk_ck, entry]), or a break/fall-through in a switch' % size_delta)
    return hints


def sreg_permutation(retail, draft):
    """Pairs (retail sN, draft sM), N != M, whose base-register use is the same."""
    pairs = []
    used = set()
    for reg, use in sorted(retail.sreg_use.items()):
        best, score = None, 0
        for other, use2 in draft.sreg_use.items():
            if other in used:
                continue
            common = sum((use & use2).values())
            if common > score:
                best, score = other, common
        if best is not None and score >= 2 and score * 2 >= sum(use.values()):
            used.add(best)
            if best != reg:
                pairs.append((reg, best))
    return pairs


# ---------------------------------------------------------------------------
# driver


def load(target):
    import shuffle
    path = Path(target)
    if not path.exists():
        found = shuffle.find_build_dir(target)
        if not found:
            raise SystemExit('no build.py for %s' % target)
        path = found
    source, config, addr = shuffle.load_build_py(path)
    return path, shuffle.Target(source, config, addr)


def run(target_arg, quiet=False):
    path, target = load(target_arg)
    result = wb.build_score(target.source, target.function, target.config)
    if result.get('error'):
        return path, target, result, None, None
    gp = wb.parse_int(target.config.get('gp') or '0x4b8a70')
    retail = Facts(wb.retail_code(target.address, int(target.function['size'])), target.address, gp)
    draft = Facts(result['actual'], target.address, gp)
    return path, target, result, retail, draft


def report(target_arg):
    path, target, result, retail, draft = run(target_arg)
    print('# %s 0x%x  (%s)' % (target.label, target.address, path))
    if retail is None:
        print('BUILD FAIL: %s' % (result.get('error') or '')[:400])
        return
    print('size %d (retail %d), diff %d words' % (
        result['candidate_size'], result['expected_size'], result['diff']))
    if result['diff'] == 0:
        print('exact')
        return
    notes = compare(retail, draft)
    for kind, text in notes:
        print('  %-7s %s' % (kind, text))
    hints = lint(retail, draft, result)
    if hints:
        print('  hints:')
        for hint in hints:
            print('    - ' + hint)
    print('  retail calls: ' + ' -> '.join(call_text(c) for c in retail.calls))


def retail_only(address):
    function = wb.resolve(address, quiet=True)
    start, size = int(function['address']), int(function['size'])
    facts = Facts(wb.retail_code(start, size), start)
    print('# %s 0x%x, %d bytes, frame %d' % (function.get('name'), start, size, facts.frame))
    for call in facts.calls:
        print('  call    ' + call_text(call))
    print('  cases   ' + ' '.join(str(v) for v in sorted(facts.compares)))
    print('  globals ' + ' '.join('%s' % name_of(a) for a in sorted(facts.globals)))
    print('  fields  ' + ' '.join('%s+0x%x' % (k, o) for k, o in sorted(facts.fields, key=lambda x: x[1])))
    print('  floats  ' + ' '.join(sorted(facts.floats)))


def batch(ledger):
    for line in Path(ledger).read_text(encoding='utf-8', errors='replace').splitlines():
        match = re.search(r'Source\s+(\S+)', line)
        if not match:
            continue
        build_py = Path(match.group(1))
        build_py = build_py.parent / 'build.py' if build_py.suffix != '.py' else build_py
        if not build_py.exists():
            continue
        try:
            path, target, result, retail, draft = run(str(build_py))
        except SystemExit as exc:
            print('%s: %s' % (build_py, exc))
            continue
        if retail is None:
            print('0x%x %s BUILD FAIL' % (target.address, target.label))
            continue
        notes = compare(retail, draft)
        kinds = Counter(kind for kind, _ in notes)
        print('0x%x %-32s diff %3d  %s' % (target.address, target.label[:32], result['diff'],
                                            ' '.join('%s:%d' % kv for kv in sorted(kinds.items()))))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    parser.add_argument('target', nargs='?', help='build.py path or 0xADDR')
    parser.add_argument('--retail', action='store_true', help='print retail facts only')
    parser.add_argument('--batch', help='a near-miss ledger: one summary line per draft')
    args = parser.parse_args(argv)
    if args.batch:
        batch(args.batch)
    elif args.retail:
        retail_only(args.target)
    elif args.target:
        report(args.target)
    else:
        parser.print_help()


if __name__ == '__main__':
    main()
