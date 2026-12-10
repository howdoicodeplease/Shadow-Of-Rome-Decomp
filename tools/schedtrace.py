"""Why an instruction lands where it does: trace MWCC 3.0b50's scheduler.

Runs a draft's build.py with mwccps2.exe under tools/dbg32.py, with
breakpoints in the list scheduler (Scheduler.c). For every basic block of
every pass it records the ready list at each cycle with each candidate's
priority fields, and which one was picked. For the target function it then
lines the final pass up with our words and retail's, and for each word that
is out of order says which instruction retail has there, whether it was ready
at that cycle, and which rule made the scheduler prefer ours.

    python -B tools/schedtrace.py build/<group>/<addr>/build.py [--pass N] [--all]

How 3.0b50 schedules a block (verified against the traced choices):
  - each instruction is a DAG node; the ready list holds nodes whose
    predecessors are all placed, in SOURCE ORDER (first instruction first).
  - when registers are scarce (live >= limit in some class) it instead picks
    the ready node that lowers register pressure most (ties: source order).
  - otherwise every cycle it picks, among ready nodes whose earliest cycle has come:
      1. a node whose slack has run out (latest start <= cycle) beats one
         whose has not;
      2. else more successors that become ready once it is placed (successors
         with one remaining predecessor);
      3. else the longer critical path (longest latency path to block end);
      4. else (when the machine model asks for it) the lower unit class;
      5. else the EARLIER one in source order.
  - so equal instructions keep source order; a statement written earlier
    wins every tie.

Only works with the 3.0b50 compiler (build/toolchains/mwcps2-3.0b50-030527).
"""

import argparse
import difflib
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import regtrace  # noqa: E402

SCHED_DRIVER = 0x4c4300      # schedule all blocks of the function (one pass)
SCHED_BLOCK = 0x4c41b0       # scheduleblock(PCodeBlock*)
DAG_BUILT = 0x4c421c         # in scheduleblock, DAG complete, before priorities
ROOTS = 0x59c22a             # ready list head
SELECT = 0x4c4000            # selectinstruction(DAGNode* list, ushort cycle)
SELECTED = 0x4c427f          # in scheduleblock, just after select returns (eax)
COLORINSTRUCTIONS = regtrace.COLORINSTRUCTIONS
OPINFO = 0x5a7468            # opcode table, 0x2c bytes each, +0 name, +8 format
ALT_MODE = 0x5b3dec          # nonzero: register-pressure aware scheduling
DELTA_RET = 0x4c3681         # ret of the register-pressure delta function (eax)
LIVE = 0x59c1a8              # int[7]: live registers per class while scheduling
LIMIT = 0x59c18c             # int[7]: pressure limit per class

# PCode: +0 next, +4 prev, +8 block, +0xc flags, +0x20 source line, +0x28 op
# PCodeBlock: +0x14 first, +0x18 last, +0x2c count
# DAGNode (0x1c): +0 next, +4 prev, +8 successors {next, node}, +0xc PCode,
#   +0x10 latency, +0x12 unit class, +0x14 earliest cycle, +0x16 latest start,
#   +0x18 critical path, +0x1a unplaced predecessors


def ctypes_int(v):
    return v - (1 << 32) if v & 0x80000000 else v


class SchedTrace:
    def __init__(self):
        self.passes = []        # [{'func': name or None, 'blocks': [...]}]
        self.funcs = []         # names in colorinstructions order
        self.names = {}
        self.block = None
        self.pending = None

    def opname(self, p, op):
        if op not in self.names:
            try:
                self.names[op] = p.cstr(p.u32(OPINFO + 0x2c * op), 16)
            except OSError:
                self.names[op] = '?%d' % op
        return self.names[op]

    def pcode(self, p, pc):
        raw = p.read(pc, 0x2c)
        op = struct.unpack_from('<H', raw, 0x28)[0]
        return {'pc': pc, 'op': self.opname(p, op),
                'line': struct.unpack_from('<H', raw, 0x20)[0]}

    def on_driver(self, p, ctx):
        self.passes.append({'after': len(self.funcs), 'blocks': []})

    def on_colorinstructions(self, p, ctx):
        obj = p.u32(ctx.Esp + 4)
        name = None
        try:
            node = p.u32(obj + 8)
            name = p.cstr(node + 10, 128) if node else None
        except OSError:
            pass
        self.funcs.append(name or '?')

    def on_block(self, p, ctx):
        if not self.passes:
            self.on_driver(p, ctx)
        blk = p.u32(ctx.Esp + 4)
        order = []
        pc = p.u32(blk + 0x14)
        while pc and len(order) < 5000:
            order.append(self.pcode(p, pc))
            pc = p.u32(pc)
        self.block = {'input': order, 'steps': []}
        self.passes[-1]['blocks'].append(self.block)

    def on_dag(self, p, ctx):
        if self.block is None:
            return
        seen = {}
        todo = []
        n = p.u32(ROOTS)
        while n and len(todo) < 5000:
            todo.append(n)
            n = p.u32(n)
        while todo:
            n = todo.pop()
            if n in seen:
                continue
            succ = []
            s = p.u32(n + 8)
            guard = 0
            while s and guard < 1000:
                child = p.u32(s + 4)
                succ.append(child)
                todo.append(child)
                s = p.u32(s)
                guard += 1
            seen[n] = {'pc': p.u32(n + 0xc), 'lat': p.u16(n + 0x10), 'succ': succ}
        self.block['dag'] = seen

    def node(self, p, n):
        raw = p.read(n, 0x1c)
        succ1 = 0
        nsucc = 0
        s = struct.unpack_from('<I', raw, 8)[0]
        guard = 0
        while s and guard < 1000:
            child = p.u32(s + 4)
            nsucc += 1
            if p.u16(child + 0x1a) == 1:
                succ1 += 1
            s = p.u32(s)
            guard += 1
        return {'node': n, 'pc': struct.unpack_from('<I', raw, 0xc)[0],
                'unit': struct.unpack_from('<H', raw, 0x12)[0],
                'earliest': struct.unpack_from('<H', raw, 0x14)[0],
                'latest': struct.unpack_from('<H', raw, 0x16)[0],
                'cp': struct.unpack_from('<H', raw, 0x18)[0],
                'preds': struct.unpack_from('<H', raw, 0x1a)[0],
                'succ1': succ1, 'nsucc': nsucc}

    def on_select(self, p, ctx):
        if self.block is None:
            return
        head = p.u32(ctx.Esp + 4)
        cycle = p.u16(ctx.Esp + 8)
        cands = []
        n = head
        while n and len(cands) < 2000:
            cands.append(self.node(p, n))
            n = p.u32(n)
        alt = p.u32(ALT_MODE)
        live = [p.s32(LIVE + 4 * c) for c in range(7)]
        limit = [p.s32(LIMIT + 4 * c) for c in range(7)]
        high = [c for c in range(7) if live[c] >= limit[c]] if alt else []
        self.pending = {'cycle': cycle, 'cands': cands, 'alt': alt,
                        'pressure': [(c, live[c], limit[c]) for c in high]}

    def on_delta(self, p, ctx):
        if self.pending is not None:
            self.pending.setdefault('delta', {})[p.u32(ctx.Esp + 4)] = ctypes_int(ctx.Eax)

    def on_selected(self, p, ctx):
        if self.pending is None or self.block is None:
            return
        self.pending['chosen'] = ctx.Eax
        self.block['steps'].append(self.pending)
        self.pending = None

    def breakpoints(self):
        return {SCHED_DRIVER: self.on_driver, SCHED_BLOCK: self.on_block, DAG_BUILT: self.on_dag,
                SELECT: self.on_select, SELECTED: self.on_selected, DELTA_RET: self.on_delta,
                COLORINSTRUCTIONS: self.on_colorinstructions}


def run_build(build_py):
    """Run build.py with the compiler under the scheduler tracer."""
    import contextlib
    import io
    import runpy
    import subprocess
    import build_function
    import dbg32
    import workbench as wb

    trace = SchedTrace()
    real_run = subprocess.run

    def traced_run(argv, *a, **kw):
        if argv and str(argv[0]).lower().endswith('mwccps2.exe'):
            code, text = dbg32.run(argv, trace.breakpoints(), cwd=kw.get('cwd'))
            if code != 0 and kw.get('check'):
                raise subprocess.CalledProcessError(code, argv, output=text, stderr=text)
            return subprocess.CompletedProcess(argv, code, text, '')
        return real_run(argv, *a, **kw)

    captured = {}
    real_score = wb.build_score

    def score(*a, **kw):
        captured['result'] = r = real_score(*a, **kw)
        return r

    build_function.subprocess.run = traced_run
    wb.build_score = score
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            runpy.run_path(str(Path(build_py).resolve()), run_name='__main__')
    except SystemExit:
        pass
    finally:
        build_function.subprocess.run = real_run
        wb.build_score = real_score
    return trace, captured.get('result')


# ---------------------------------------------------------------------------
# analysis

PSEUDO = {'la': ['lui', 'addiu']}
ALIAS = {'dmove': 'move', 'beqz': 'beq', 'bnez': 'bne', 'beqzl': 'beql', 'bnezl': 'bnel', 'negu': 'subu',
         'neg': 'sub', 'not': 'nor', 'dnegu': 'dsubu'}
OBJDUMP = HERE.parent / 'build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-objdump.exe'


def disasm(code):
    """[(mnemonic, text)] for raw little-endian R5900 code, via binutils."""
    import subprocess
    import tempfile
    with tempfile.NamedTemporaryFile(suffix='.bin', delete=False) as f:
        f.write(code)
        name = f.name
    try:
        out = subprocess.run([str(OBJDUMP), '-D', '-b', 'binary', '-m', 'mips:5900', '-EL', name],
                             capture_output=True, text=True).stdout
    finally:
        Path(name).unlink()
    rows = {}
    for line in out.splitlines():
        parts = line.split('	')
        if len(parts) >= 3 and parts[0].strip().endswith(':'):
            try:
                off = int(parts[0].strip()[:-1], 16)
            except ValueError:
                continue
            m = parts[2].strip()
            rows[off // 4] = (ALIAS.get(m, m), (m + ' ' + (parts[3].strip() if len(parts) > 3 else '')).strip())
    return [rows.get(i, ('?', '?')) for i in range(len(code) // 4)]


def shape(word):
    """The word with its register fields masked (opcode, funct, shamt, immediate)."""
    op = word >> 26
    if op == 0:
        return word & 0xfc0007ff
    if op in (2, 3):
        return word
    return word & 0xfc00ffff


def placed(block):
    """Scheduled order of a block: [(pcode, step index)]."""
    by_pc = {x['pc']: x for x in block['input']}
    out = []
    for i, st in enumerate(block['steps']):
        if not st.get('chosen'):
            continue
        chosen = [c for c in st['cands'] if c['node'] == st['chosen']]
        if chosen and chosen[0]['pc'] in by_pc:
            out.append((by_pc[chosen[0]['pc']], i))
    return out


def function_passes(trace, symbol):
    """Passes that belong to the function named `symbol` (or the last one)."""
    names = trace.funcs
    idx = None
    for i, n in enumerate(names):
        if n == symbol or (symbol and n and symbol.startswith(n + '__')):
            idx = i
    if idx is None:
        idx = len(names) - 1
    # pass k with 'after' == idx is the one before colouring of function idx;
    # 'after' == idx + 1 directly following is the post-allocation pass
    result = []
    for k, ps in enumerate(trace.passes):
        if ps['after'] == idx and ps['blocks']:
            result.append(ps)
    after = [ps for ps in trace.passes if ps['after'] == idx + 1 and ps['blocks']]
    if after:
        result.append(after[0])
    return names[idx] if names else '?', result


def why(st, ours, theirs):
    """Explain why `ours` was picked over `theirs` at step st."""
    cyc = st['cycle']
    if theirs is None:
        return 'retail\'s instruction was not in the ready list yet (a predecessor was still unplaced)'
    if theirs['preds']:
        return 'not ready: %d predecessor(s) still unplaced' % theirs['preds']
    if theirs['earliest'] > cyc:
        return 'not ready: earliest cycle %d > %d (latency of an input)' % (theirs['earliest'], cyc)
    if st.get('pressure'):
        d = st.get('delta', {})
        do, dt = d.get(ours['pc']), d.get(theirs['pc'])
        cls = ', '.join('class %d live %d >= limit %d' % x for x in st['pressure'])
        if do is not None and dt is not None and do != dt:
            return ("register pressure high (%s): ours changes live registers by %+d, "
                    "retail's by %+d; the lower one wins" % (cls, do, dt))
        return 'register pressure high (%s): equal pressure change, ours comes first in source order' % cls
    if rule_prefers(theirs, ours, cyc, st['alt']):
        return ("retail's ranks higher but could not issue in this slot (the R5900 pairs two "
                "instructions per cycle and this unit was taken), so it waited")
    ou = ours['latest'] <= cyc
    tu = theirs['latest'] <= cyc
    if ou and not tu:
        return "ours was urgent (latest start %d <= cycle %d), retail's was not (%d)" % (ours['latest'], cyc, theirs['latest'])
    if ours['succ1'] != theirs['succ1']:
        return 'ours frees more successors (%d vs %d)' % (ours['succ1'], theirs['succ1'])
    if ours['cp'] != theirs['cp']:
        return 'ours has the longer critical path (%d vs %d)' % (ours['cp'], theirs['cp'])
    if st['alt'] and ours['unit'] != theirs['unit']:
        return 'unit class tie-break (%d vs %d)' % (ours['unit'], theirs['unit'])
    return 'full tie: ours comes first in source order'


def rule_prefers(a, b, cyc, alt):
    """True when the priority rules rank node a above node b."""
    au, bu = a['latest'] <= cyc, b['latest'] <= cyc
    if au != bu:
        return au
    if a['succ1'] != b['succ1']:
        return a['succ1'] > b['succ1']
    if a['cp'] != b['cp']:
        return a['cp'] > b['cp']
    if alt and a['unit'] != b['unit']:
        return a['unit'] < b['unit']
    return False


def category(text):
    if text.startswith('full tie') or 'equal pressure change' in text:
        return 'source order (movable by reordering statements)'
    if text.startswith('not ready') or 'not in the ready list' in text:
        return 'dependency/latency (an input is computed later than in retail)'
    if text.startswith('register pressure'):
        return 'register pressure'
    if 'could not issue' in text:
        return 'issue slot'
    return 'priority (critical path / successors / urgency)'


def report(trace, result, show_all=False, pass_no=None):
    symbol = result.get('symbol', '') if result else ''
    name, passes = function_passes(trace, symbol)
    lines = ['function %s: %d scheduling pass(es) traced' % (name, len(passes))]
    if not passes:
        return '\n'.join(lines + ['no scheduler activity found'])
    ps = passes[pass_no if pass_no is not None else -1]
    seq = []                    # [(pcode, block index, step index)]
    for b, blk in enumerate(ps['blocks']):
        for pcode, i in placed(blk):
            seq.append((pcode, b, i))
    exp_mn = []
    if result and not result.get('error'):
        actual = result['actual']
        expected = result['expected']
        words = [int.from_bytes(actual[i:i + 4], 'little') for i in range(0, len(actual), 4)]
        rwords = [int.from_bytes(expected[i:i + 4], 'little') for i in range(0, len(expected), 4)]
    else:
        words, rwords = [], []
    # align scheduled pcodes to our words by mnemonic
    flat = []
    for k, (pc, b, i) in enumerate(seq):
        for m in PSEUDO.get(pc['op'], [ALIAS.get(pc['op'], pc['op'])]):
            flat.append((m, k))
    ours_dis = disasm(result['actual']) if words else []
    retail_dis = disasm(result['expected']) if rwords else []
    ours_mn = [m for m, _ in ours_dis]
    sm = difflib.SequenceMatcher(None, [m for m, _ in flat], ours_mn, autojunk=False)
    word_of = {}                # word index -> seq index
    for a, bb, size in sm.get_matching_blocks():
        for j in range(size):
            word_of.setdefault(bb + j, flat[a + j][1])
    seq_words = {}
    for w, k in word_of.items():
        seq_words.setdefault(k, []).append(w)
    base = result['address'] if result else 0
    bad = [w for w in range(min(len(words), len(rwords))) if words[w] != rwords[w]]
    lines.append('%d words differ; %d of %d scheduled instructions mapped to words' % (
        len(bad), len(seq_words), len(seq)))
    src_lines = []
    try:
        src_lines = Path(result['source']).read_text(errors='replace').splitlines()
    except (OSError, KeyError):
        pass

    def src(n):
        if n == 0xffff:
            return '(compiler: prologue/epilogue or argument copy)'
        return src_lines[n - 1].strip()[:70] if 0 < n <= len(src_lines) else ''

    counts = {}
    done_steps = set()
    for w in bad:
        k = word_of.get(w)
        txt = '  %08x ours %-26s retail %-26s' % (base + 4 * w, ours_dis[w][1], retail_dis[w][1])
        if k is None:
            lines.append(txt + ' (no scheduled instruction: delay slot or later pass)')
            continue
        pc, b, i = seq[k]
        st = ps['blocks'][b]['steps'][i]
        # retail's instruction: one of ours, elsewhere in this block, whose word is retail's
        want = None
        for exact in (True, False):
            best = None
            for k2, ws in seq_words.items():
                if seq[k2][1] != b or k2 == k:
                    continue
                if any((words[x] == rwords[w]) if exact else (shape(words[x]) == shape(rwords[w]))
                       for x in ws):
                    if best is None or abs(k2 - k) < abs(best - k):
                        best = k2
            if best is not None:
                want = best
                break
        if words[w] != rwords[w] and shape(words[w]) == shape(rwords[w]):
            lines.append(txt + ' line %d (same instruction, registers differ: see regtrace.py)' % pc['line'])
            continue
        lines.append(txt + ' line %d' % pc['line'])
        if (b, i) in done_steps and not show_all:
            continue
        done_steps.add((b, i))
        ours = [c for c in st['cands'] if c['node'] == st['chosen']][0]
        theirs = None
        if want is not None:
            tpc = seq[want][0]['pc']
            cs = [c for c in st['cands'] if c['pc'] == tpc]
            theirs = cs[0] if cs else None
            reason = why(st, ours, theirs)
            counts[category(reason)] = counts.get(category(reason), 0) + 1
            tl = seq[want][0]['line']
            lines.append('      ours:   line %d  %s' % (pc['line'], src(pc['line'])))
            lines.append('      retail: line %d  %s  (%s)' % (tl, src(tl), seq[want][0]['op']))
            lines.append('      cycle %d: %s' % (st['cycle'], reason))
            if category(reason).startswith('dependency'):
                blk = ps['blocks'][b]
                dag = blk.get('dag', {})
                node_of = {v['pc']: n for n, v in dag.items()}
                placed_at = {}
                for stp in blk['steps']:
                    if stp.get('chosen'):
                        placed_at[stp['chosen']] = stp['cycle']
                tn = node_of.get(tpc)
                inp = {x['pc']: x for x in blk['input']}
                for n, v in dag.items():
                    if tn in v['succ']:
                        q = inp.get(v['pc'], {'op': '?', 'line': 0})
                        when = placed_at.get(n)
                        lines.append('      waits on: line %d %s (%s), placed at cycle %s, latency %d' % (
                            q['line'], q['op'], src(q['line'])[:40],
                            when if when is not None and when <= 10 ** 6 else '?', v['lat']))
            if category(reason).startswith('source order') and tl != pc['line']:
                lines.append('      try: put line %d before line %d' % (tl, pc['line']))
        else:
            lines.append('      retail\'s word is not one of ours in this block (register or code shape)')
        if show_all or want is not None:
            lines.append('      ready: ' + ', '.join(
                '%s@%d[l%d s%d cp%d%s]' % (
                    next((x['op'] for x in ps['blocks'][b]['input'] if x['pc'] == c['pc']), '?'),
                    next((x['line'] for x in ps['blocks'][b]['input'] if x['pc'] == c['pc']), 0),
                    c['latest'], c['succ1'], c['cp'], '*' if c['node'] == st['chosen'] else '')
                for c in st['cands'] if not c['preds'] and c['earliest'] <= st['cycle']))
    if counts:
        lines.insert(2, 'why, by cause: ' + '; '.join('%s %d' % kv for kv in sorted(counts.items(), key=lambda kv: -kv[1])))
    lines.append('')
    lines.append('ready: op@line[l=latest start s=successors freed cp=critical path], * = picked.')
    lines.append('A tie goes to the instruction earlier in the source: moving the statement that')
    lines.append('retail places first above the other one flips it; a critical-path or')
    lines.append('successor difference needs a different expression shape.')
    return '\n'.join(lines)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('build_py')
    ap.add_argument('--pass', dest='pass_no', type=int, default=None,
                    help='which scheduling pass of the function (0 = before allocation; default last)')
    ap.add_argument('--all', action='store_true', help='print the ready list at every differing word')
    args = ap.parse_args()
    trace, result = run_build(args.build_py)
    if result is None:
        print('build.py did not call workbench.build_score')
        return 2
    if result.get('error'):
        print('build failed:', result['error'])
        return 2
    print(report(trace, result, args.all, args.pass_no))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
