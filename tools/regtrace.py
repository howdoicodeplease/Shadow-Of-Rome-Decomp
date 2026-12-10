#!/usr/bin/env python3
"""Trace MWCC's register allocator for one draft and explain register swaps.

    python -B tools/regtrace.py build/<group>/<addr>/build.py [--all] [--class gpr|fpr]

Runs the draft's build.py exactly as usual, but the compiler runs under a
small debugger (tools/dbg32.py) with breakpoints in its graph-colouring
register allocator (Coloring.c, the same code as the doldecomp/mweppc
reconstruction). For the target function it records, per register class:

  * every virtual register (vreg), the variable it belongs to (its name when
    it is a named local or argument, else "tmp"), and its neighbours in the
    interference graph;
  * the colouring order (the reverse of the order simplify pushed the nodes);
  * the real register each vreg got.

Then it lines our build up with retail word by word. Where a word differs
only in register fields, the pair (our register, retail register) is a vote;
the votes give the register retail wanted for each of ours. The report lists
the vregs in colouring order and marks each one whose register is wrong.

How MWCC 3.0b50 colours (from the trace and the reconstruction):
  * vregs are numbered in the order the code generator creates them, which
    follows the order of first definition in the function body (arguments
    and named locals first, then temporaries as the IR is lowered);
  * simplify walks vregs in ascending number and pushes every node whose
    degree is below the number of available registers, repeating until none
    is left; colouring then pops the stack, so the LAST pushed is coloured
    FIRST. With a light graph that means: highest vreg first;
  * each node takes the lowest-numbered free volatile register (v0, v1,
    a0.., t0.., ...) that no coloured neighbour holds; when none is free
    (it lives across a call) it takes the next callee-saved one, s0, s1, ...
    in the order such nodes are coloured.
So "retail has pA in s0 and pB in s1, we have them swapped" means retail
coloured pA before pB: pA had the higher vreg (defined/created later), or
pB was pushed earlier because its degree dropped first. The report prints
both facts for each wrong pair, which tells you which way to move the
source (declaration order, first assignment order, splitting or merging a
temporary, an extra copy).
"""

import argparse
import re
import runpy
import struct
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))

import dbg32  # noqa: E402

# mwccps2.exe 3.0b50 (build/toolchains/mwcps2-3.0b50-030527) addresses.
COLORINSTRUCTIONS = 0x4c49c0     # colorinstructions(Object *proc)
COLORGRAPH = 0x4c46b0            # colorgraph(IGNode *stack)
REWRITEPCODE = 0x4c4830          # rewritepcode(void)
CLASS = 0x5b6f3d                 # char coloring_class
GRAPH = 0x5b53a4                 # IGNode *interferencegraph (30-byte nodes)
N_REAL = 0x5b5328                # int n_real_registers[7]
N_USED = 0x5b5860                # int used_virtual_registers[7]
NODE = 30
CLASS_NAMES = {0: 'gpr', 1: 'fpr'}

GPR = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2',
       't3', 't4', 't5', 't6', 't7', 's0', 's1', 's2', 's3', 's4', 's5',
       's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']


def regname(cls, n):
    if n is None or n < 0:
        return '-'
    if cls == 0 and n < 32:
        return GPR[n]
    if cls == 1:
        return 'f%d' % n
    return 'r%d' % n


# ---------------------------------------------------------------------------
# allocator trace


class Trace:
    def __init__(self, override=None, target=None):
        self.procs = []         # [{'name', 'passes': {cls: [pass, ...]}}]
        self.override = override or {}    # {(cls, vreg): colour}
        self.target = target

    def _name(self, p, obj):
        if not obj:
            return None
        try:
            node = p.u32(obj + 8)
            if node:
                text = p.cstr(node + 10, 128)
                if text and all(32 <= ord(c) < 127 for c in text):
                    return text
        except OSError:
            pass
        return None

    def on_colorinstructions(self, p, ctx):
        obj = p.u32(ctx.Esp + 4)
        self.procs.append({'name': self._name(p, obj) or '?', 'passes': {}})

    def on_colorgraph(self, p, ctx):
        if not self.procs:
            return
        cls = p.s8(CLASS)
        graph = p.u32(GRAPH)
        n_real = p.s32(N_REAL + 4 * cls)
        n_used = p.s32(N_USED + 4 * cls)
        order = []
        node = p.u32(ctx.Esp + 4)
        while node and len(order) < 100000:
            order.append(p.s16(node + 0x10))
            node = p.u32(node)
        nodes = {}
        blob = p.read(graph, NODE * n_used)
        for i in range(n_used):
            raw = blob[NODE * i:NODE * (i + 1)]
            spill = struct.unpack_from('<I', raw, 4)[0]
            flags = struct.unpack_from('<H', raw, 0x14)[0]
            edge = struct.unpack_from('<I', raw, 0x1a)[0]
            neigh = []
            guard = 0
            while edge and guard < 10000:
                a = p.s16(edge + 0xc)
                b = p.s16(edge + 0xe)
                if i < b:
                    neigh.append(b)
                    edge = p.u32(edge + 4)
                else:
                    neigh.append(a)
                    edge = p.u32(edge + 8)
                guard += 1
            nodes[i] = {'name': self._name(p, spill) if i >= n_real else None,
                        'flags': flags, 'neigh': neigh,
                        'degree0': struct.unpack_from('<h', raw, 0x18)[0],
                        'cost': struct.unpack_from('<i', raw, 0x0c)[0]}
        self.procs[-1]['passes'].setdefault(cls, []).append(
            {'n_real': n_real, 'n_used': n_used, 'order': order, 'nodes': nodes})

    def on_rewrite(self, p, ctx):
        if not self.procs:
            return
        cls = p.s8(CLASS)
        passes = self.procs[-1]['passes'].get(cls)
        if not passes:
            return
        last = passes[-1]
        graph = p.u32(GRAPH)
        blob = p.read(graph, NODE * last['n_used'])
        for i, node in last['nodes'].items():
            node['color'] = struct.unpack_from('<h', blob, NODE * i + 0x12)[0]
        last['done'] = True
        if self.override and self.procs[-1]['name'] == self.target:
            for (c, v), colour in self.override.items():
                if c == cls and v < last['n_used']:
                    p.write(graph + NODE * v + 0x12, struct.pack('<h', colour))

    def breakpoints(self):
        return {COLORINSTRUCTIONS: self.on_colorinstructions,
                COLORGRAPH: self.on_colorgraph,
                REWRITEPCODE: self.on_rewrite}


# ---------------------------------------------------------------------------
# retail register votes


def _fields(word):
    """Return (mask_without_regs, [(class, value), ...]) for a MIPS word."""
    op = word >> 26
    rs = (word >> 21) & 31
    rt = (word >> 16) & 31
    rd = (word >> 11) & 31
    sa = (word >> 6) & 31
    if op == 0x11:                          # COP1
        if rs in (0, 2, 4, 6):              # mfc1 cfc1 mtc1 ctc1
            return word & ~(0x1f << 16 | 0x1f << 11), [(0, rt), (1, rd)]
        if rs == 8:
            return word, []
        return word & ~(0x1f << 16 | 0x1f << 11 | 0x1f << 6), [(1, rt), (1, rd), (1, sa)]
    if op in (0x31, 0x39):                  # lwc1 swc1
        return word & ~(0x1f << 21 | 0x1f << 16), [(0, rs), (1, rt)]
    if op in (0x12, 0x36, 0x3e):            # COP2, lqc2, sqc2
        if op == 0x12:
            return word, []
        return word & ~(0x1f << 21), [(0, rs)]
    if op in (0x00, 0x1c):                  # SPECIAL, MMI
        return word & ~(0x1f << 21 | 0x1f << 16 | 0x1f << 11), [(0, rs), (0, rt), (0, rd)]
    if op == 0x01:                          # REGIMM
        return word & ~(0x1f << 21), [(0, rs)]
    if op in (0x02, 0x03):
        return word, []
    return word & ~(0x1f << 21 | 0x1f << 16), [(0, rs), (0, rt)]


def register_votes(actual, expected):
    votes = {}
    regonly = 0
    for off in range(0, min(len(actual), len(expected)) & ~3, 4):
        a = int.from_bytes(actual[off:off + 4], 'little')
        e = int.from_bytes(expected[off:off + 4], 'little')
        ma, fa = _fields(a)
        me, fe = _fields(e)
        if ma != me or len(fa) != len(fe):
            continue
        if a != e:
            regonly += 1
        for (ca, va), (ce, ve) in zip(fa, fe):
            if ca == ce:
                votes.setdefault((ca, va), {}).setdefault(ve, 0)
                votes[(ca, va)][ve] += 1
    return votes, regonly


def wanted(votes, cls, reg):
    v = votes.get((cls, reg))
    if not v:
        return None, 0, 0
    best = max(v, key=v.get)
    return best, v[best], sum(v.values())


# ---------------------------------------------------------------------------


def _f32(x):
    return struct.unpack('<f', struct.pack('<f', x))[0]


def simulate(last):
    """Replay simplify for each K; return (K, {vreg: (pass, degree, how)})
    whose push order equals the recorded one, else (None, {}). how is
    'free' (degree < K) or 'spill' (picked as the cheapest spill candidate,
    cost / degree, and pushed optimistically)."""
    nodes, n_real, n_used = last['nodes'], last['n_real'], last['n_used']
    want = list(reversed(last['order']))
    for k in range(1, 64):
        deg = {i: nodes[i]['degree0'] for i in nodes}
        done = {i for i in range(n_real, n_used) if nodes[i]['flags'] & 4}
        pushed, info, npass = [], {}, 0

        def push(i, how):
            info[i] = (npass, deg[i], how)
            for j in nodes[i]['neigh']:
                deg[j] -= 1
            done.add(i)
            pushed.append(i)

        while True:
            stuck = []
            while True:
                npass += 1
                changed = False
                stuck = []
                for i in range(n_real, n_used):
                    if i in done:
                        continue
                    if deg[i] < k:
                        push(i, 'free')
                        changed = True
                    else:
                        stuck.insert(0, i)
                if not changed:
                    break
            if not stuck:
                break
            best, best_score = None, None
            for i in stuck:
                score = _f32(_f32(nodes[i]['cost']) / _f32(deg[i])) if deg[i] else float('inf')
                if best is None or score < best_score:
                    best, best_score = i, score
            push(best, 'spill')
        if pushed == want:
            return k, info
    return None, {}


def pick_proc(trace, symbol):
    base = symbol.split('__', 1)[0] if '__' in symbol[1:] else symbol
    hits = [p for p in trace.procs if p['name'] in (symbol, base)]
    if hits:
        return hits[-1]
    return max(trace.procs, key=lambda p: sum(
        q[-1]['n_used'] for q in p['passes'].values()), default=None)


def report(proc, result, classes, show_all, vvotes=None):
    out = []
    vvotes = vvotes or {}
    votes, regonly = register_votes(result['actual'], result['expected'])
    out.append('function %s: %s; %d mismatching words, %d of them differ only in registers'
               % (proc['name'], 'size %d/%d' % (result['candidate_size'], result['expected_size']),
                  len(result['mismatches']), regonly))
    for cls, passes in sorted(proc['passes'].items()):
        if cls not in classes:
            continue
        last = passes[-1]
        if not last.get('done'):
            continue
        nodes = last['nodes']
        n_real = last['n_real']
        order = last['order']
        position = {v: i for i, v in enumerate(order)}
        k, pushinfo = simulate(last)
        rows = []
        wrong = []
        for idx, v in enumerate(order):
            node = nodes[v]
            col = node.get('color')
            if (cls, v) in vvotes:
                vv = vvotes[(cls, v)]
                if vv:
                    want = max(vv, key=vv.get)
                    n, tot = vv[want], sum(vv.values())
                else:
                    want, n, tot = None, 0, 0
            else:
                want, n, tot = wanted(votes, cls, col)
            bad = want is not None and want != col
            mixed = not bad and tot and n < tot
            if bad:
                wrong.append(v)
            rows.append((idx, v, node, col, want, n, tot, bad, mixed))
            node['want'] = want
        out.append('')
        out.append('class %s: %d vregs (%d..%d), %d spill pass(es); colouring order below '
                   '(first coloured first)' % (CLASS_NAMES.get(cls, cls), last['n_used'] - n_real,
                                                n_real, last['n_used'] - 1, len(passes)))
        out.append('  simplify replay: %s' % ('K=%d available registers; "pass" is the simplify pass '
                   'that pushed the node (later pass = coloured earlier; same pass: higher vreg '
                   'coloured earlier; * = chosen as the cheapest spill candidate, cost/degree)' % k if k else 'no K reproduces the order (spill choice '
                   'involved); pass column empty'))
        out.append('  #   vreg  name                 deg  pass ours   retail  votes')
        for idx, v, node, col, want, n, tot, bad, mixed in rows:
            saved = cls == 0 and col is not None and (16 <= col <= 23 or col == 30)
            if not show_all and not bad and not mixed and not saved and node['name'] is None:
                continue
            pi = pushinfo.get(v)
            out.append('  %-3d %-5d %-20s %-4d %-4s %-6s %-7s %s%s' % (
                idx, v, (node['name'] or 'tmp')[:20], len(node['neigh']),
                ('%d%s' % (pi[0], '*' if pi[2] == 'spill' else '')) if pi else '',
                regname(cls, col), regname(cls, want) if want is not None else '?',
                ' '.join('%s:%d' % (regname(cls, r), c) for r, c in sorted(
                    vvotes.get((cls, v), votes.get((cls, col), {})).items(),
                    key=lambda x: -x[1])) + (' (own)' if (cls, v) in vvotes else ''),
                '  <-- wrong' if bad else '  <-- mixed' if mixed else ''))
        if wrong:
            out.append('')
            out.append('  why (each wrong vreg against the interfering vreg that holds the register '
                       'retail gives it):')
            seen = set()
            for v in wrong:
                node = nodes[v]
                want = node.get('want')
                for u in node['neigh']:
                    if u < n_real or u not in position or nodes[u].get('color') != want:
                        continue
                    if (u, v) in seen:
                        continue
                    seen.add((v, u))
                    nv = node['name'] or 'vreg %d' % v
                    nu = nodes[u]['name'] or 'vreg %d' % u
                    # Registers go out lowest first (volatile first-fit, then s0, s1, ..),
                    # so the vreg that should end up lower must be coloured first.
                    first, second = (v, u) if want < node.get('color') else (u, v)
                    nf = nodes[first]['name'] or 'vreg %d' % first
                    ns = nodes[second]['name'] or 'vreg %d' % second
                    ok_now = position[first] < position[second]
                    for x in (v, u):
                        if (cls, x) in WHERE and not (nodes[x]['name'] or '@')[0].isalpha():
                            out.append('    vreg %d (%s) is used at %s' % (
                                x, nodes[x]['name'] or 'tmp',
                                ' '.join('%x' % a for a in WHERE[(cls, x)][:8])))
                        for ln in LINES.get((cls, x), [])[:4]:
                            out.append('      line %d: %s' % (ln, SOURCE_TEXT.get(ln, '').strip()[:110]))
                    out.append('    %s (vreg %d) is %s, retail %s; %s (vreg %d) is %s. Retail '
                               'colours %s before %s; we colour it %s (#%d vs #%d).'
                               % (nv, v, regname(cls, node.get('color')), regname(cls, want), nu, u,
                                  regname(cls, nodes[u].get('color')), nf, ns,
                                  'first too, so the register set differs: compare neighbours'
                                  if ok_now else 'second', position[first], position[second]))
                    pf, ps = pushinfo.get(first), pushinfo.get(second)
                    if ok_now or not pf or not ps:
                        continue
                    if pf[0] == ps[0]:
                        hint = ('Both are pushed in simplify pass %d, where the higher vreg is '
                                'coloured first. Fix: make %s get a higher vreg than %s (create '
                                'or first assign it later), or push %s a pass later / %s a pass '
                                'earlier (more / fewer interferences).'
                                % (pf[0], nf, ns, nf, ns))
                    else:
                        hint = ('%s is pushed in pass %d (degree %d), %s in pass %d (degree %d); '
                                'the later pass is coloured first. Fix: %s needs a later pass '
                                'than %s: more interferences for it or fewer for %s.'
                                % (nf, pf[0], pf[1], ns, ps[0], ps[1], nf, ns, ns))
                    out.append('      ' + hint)
    return '\n'.join(out)


PROBE = {0: 26, 1: 31}
WHERE = {}                  # (cls, vreg) -> addresses of our words that use it      # k0 / f31: a register the allocator never hands out


def run_build(build_py, override=None, target=None):
    """Run build.py with the compiler under the tracer; return (trace, result)."""
    import contextlib
    import io
    import build_function
    import workbench as wb

    trace = Trace(override, target)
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


def own_votes(build_py, base, proc, cls, vregs):
    """Attribute words to single vregs: recolour one vreg to the probe
    register, rebuild, and read retail's register at every field that moved."""
    probe = PROBE[cls]
    last = proc['passes'][cls][-1]
    result = {}
    for v in vregs:
        colour = last['nodes'][v].get('color')
        _, r = run_build(build_py, {(cls, v): probe}, proc['name'])
        if not r or r.get('error'):
            continue
        tally = {}
        where = set()
        b, q, e = base['actual'], r['actual'], base['expected']
        for off in range(0, min(len(b), len(q), len(e)) & ~3, 4):
            wb_ = int.from_bytes(b[off:off + 4], 'little')
            wq = int.from_bytes(q[off:off + 4], 'little')
            if wb_ == wq:
                continue
            we = int.from_bytes(e[off:off + 4], 'little')
            mb, fb = _fields(wb_)
            mq, fq = _fields(wq)
            me, fe = _fields(we)
            if mb != mq or len(fb) != len(fq):
                continue
            same_shape = me == mb and len(fe) == len(fb)
            for i, ((cb, vb), (cq, vq)) in enumerate(zip(fb, fq)):
                if cb == cls and vb == colour and vq == probe:
                    where.add(base['address'] + off)
                    if same_shape and fe[i][0] == cls:
                        tally[fe[i][1]] = tally.get(fe[i][1], 0) + 1
        result[(cls, v)] = tally
        WHERE[(cls, v)] = sorted(where)
    return result


def parse_force(text, proc):
    """'pOm=s1,pMod=s2,45=a3' -> {(cls, vreg): colour}."""
    out = {}
    for item in filter(None, (x.strip() for x in text.split(','))):
        key, reg = item.split('=')
        if reg in GPR:
            cls, colour = 0, GPR.index(reg)
        elif reg.startswith('f') and reg[1:].isdigit():
            cls, colour = 1, int(reg[1:])
        else:
            raise SystemExit('unknown register %r' % reg)
        nodes = proc['passes'][cls][-1]['nodes']
        if key.isdigit():
            v = int(key)
        else:
            hits = [i for i, n in nodes.items() if n['name'] == key]
            if not hits:
                raise SystemExit('no vreg named %r in class %d' % (key, cls))
            v = hits[0]
        out[(cls, v)] = colour
    return out


LINES = {}                  # (cls, vreg) -> source lines that use it (from a -g compile)
SOURCE_TEXT = {}            # line number -> text of the draft


def map_lines(build_py, result):
    """Fill LINES from WHERE with the draft's -g line table (blame.py)."""
    import blame
    import shuffle
    LINES.clear()
    SOURCE_TEXT.clear()
    try:
        src, cfg, addr = shuffle.load_build_py(build_py)
        target = shuffle.Target(src, cfg, addr)
        table, _ = blame.line_map(target, result['symbol'])
    except Exception as exc:  # noqa: BLE001
        print('  [line map unavailable: %s]' % str(exc)[:120])
        return
    for i, text in enumerate(target.text.split('\n'), 1):
        SOURCE_TEXT[i] = text
    base = result['address']
    for key, addresses in WHERE.items():
        seen = []
        for a in addresses:
            ln = table.get(a - base)
            if ln and ln not in seen:
                seen.append(ln)
        LINES[key] = seen


def analyse(build_py, classes, probe=True):
    """Trace, probe and map lines; returns (result, proc, vvotes, report_text)."""
    WHERE.clear()
    trace, result = run_build(build_py)
    if not result or result.get('error'):
        return result, None, {}, 'build failed: %s' % (result or {}).get('error')
    proc = pick_proc(trace, result['symbol'])
    if proc is None:
        return result, None, {}, 'no allocator trace captured'
    vvotes = {}
    if probe:
        votes, _ = register_votes(result['actual'], result['expected'])
        for cls in classes:
            if cls not in proc['passes'] or not proc['passes'][cls][-1].get('done'):
                continue
            nodes = proc['passes'][cls][-1]['nodes']
            n_real = proc['passes'][cls][-1]['n_real']
            suspect = set()
            for r, tally in ((r, t) for (c, r), t in votes.items() if c == cls):
                best = max(tally, key=tally.get)
                if best != r or len(tally) > 1:
                    suspect.add(r)
            vregs = [v for v, n in nodes.items() if v >= n_real and n.get('color') in suspect]
            if len(vregs) > 60:
                vregs = [v for v in vregs if nodes[v]['name']][:60]
            vvotes.update(own_votes(build_py, result, proc, cls, vregs))
        map_lines(build_py, result)
    text = report(proc, result, classes, False, vvotes)
    return result, proc, vvotes, text


def focus_lines(proc, classes, spread=1):
    """Source lines of every wrong vreg and of the neighbour holding its register."""
    lines = set()
    for cls in classes:
        if cls not in proc['passes']:
            continue
        last = proc['passes'][cls][-1]
        nodes = last['nodes']
        for v, n in nodes.items():
            want = n.get('want')
            if want is None or n.get('color') is None or want == n['color']:
                continue
            group = [v] + [u for u in n['neigh'] if u >= last['n_real']
                           and nodes[u].get('color') == want]
            for x in group:
                for ln in LINES.get((cls, x), []):
                    lines.update(range(ln - spread, ln + spread + 1))
    return lines


def _split_args(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    out.append(cur)
    return out


def _close_paren(text, i):
    depth = 0
    for j in range(i, len(text)):
        if text[j] == '(':
            depth += 1
        elif text[j] == ')':
            depth -= 1
            if depth == 0:
                return j
    return -1


def param_orders(text, names):
    """Whole-text candidates: each static inline in `names` with its
    parameters reordered (every swap of two; every order up to 4 params), and
    every call site's arguments reordered to match. An inline's parameters get
    vregs in parameter order, so this moves their colouring order (0x223ac0)."""
    import itertools
    out = []
    for name in names:
        m = re.search(r'(static\s+)?inline\s+[^;{()]*?\b%s\s*\(' % re.escape(name), text)
        if not m:
            continue
        open_i = m.end() - 1
        close_i = _close_paren(text, open_i)
        if close_i < 0:
            continue
        params = _split_args(text[open_i + 1:close_i])
        n = len(params)
        if n < 2 or n > 6:
            continue
        orders = set()
        for i in range(n):
            for j in range(i + 1, n):
                o = list(range(n))
                o[i], o[j] = o[j], o[i]
                orders.add(tuple(o))
        for i in range(n):          # move one parameter to another slot
            for k in range(n):
                o = list(range(n))
                o.insert(k, o.pop(i))
                orders.add(tuple(o))
        if n <= 4:
            orders.update(itertools.permutations(range(n)))
        orders.discard(tuple(range(n)))
        for order in sorted(orders):
            new = text[:open_i + 1] + ', '.join(params[k].strip() for k in order) + text[close_i:]
            def_pos = m.start() + m.group(0).rfind(name)
            # rewrite call sites (not the definition) from the end backwards
            calls = [c for c in re.finditer(r'\b%s\s*\(' % re.escape(name), new)
                     if c.start() != def_pos]
            ok = True
            for c in reversed(calls):
                o_i = c.end() - 1
                c_i = _close_paren(new, o_i)
                if c_i < 0:
                    ok = False
                    break
                args = _split_args(new[o_i + 1:c_i])
                if len(args) != n:
                    ok = False
                    break
                new = new[:o_i + 1] + ', '.join(args[k].strip() for k in order) + new[c_i:]
            if ok:
                out.append(('param_order', '%s(%s)' % (name, ','.join(map(str, order))), new))
    return out


def locals_to_params(text, names):
    """Whole-text candidates: a local of a static inline that is set from a
    constant before anything else (`T x; ... x = K;` or `T x = K;`) becomes the
    inline's FIRST parameter and every call passes K. Its vreg is then created
    with the parameters, before the body (0x223ac0: light_hit_check's j)."""
    out = []
    for name in names:
        m = re.search(r'(static\s+)?inline\s+[^;{()]*?\b%s\s*\(' % re.escape(name), text)
        if not m:
            continue
        open_i = m.end() - 1
        close_i = _close_paren(text, open_i)
        brace = text.find('{', close_i)
        if close_i < 0 or brace < 0:
            continue
        body = text[brace + 1:brace + 1 + 1500]
        for d in re.finditer(r'\n(\s*)((?:unsigned\s+|signed\s+)?(?:int|char|short|long|float|u?int\d+_t|\w+\s*\*)\s*)(\w+)\s*(=\s*([^;]+))?;', body):
            var, init = d.group(3), d.group(5)
            decl_start, decl_end = brace + 1 + d.start(), brace + 1 + d.end()
            new_body = text[decl_start:decl_end]
            value = init.strip() if init else None
            rest = text[decl_end:]
            if value is None:
                a = re.search(r'\n\s*%s\s*=\s*([^;=]+);' % re.escape(var), rest[:600])
                if not a or not re.fullmatch(r'-?\w+', a.group(1).strip()):
                    continue
                value = a.group(1).strip()
                rest = rest[:a.start()] + rest[a.end():]
            if not re.fullmatch(r'-?(0x[0-9a-fA-F]+|\d+)[uUlL]*|\w+', value):
                continue
            new = text[:decl_start] + rest
            new = new[:open_i + 1] + '%s%s, ' % (d.group(2), var) + new[open_i + 1:]
            def_pos = m.start() + m.group(0).rfind(name)
            calls = [c for c in re.finditer(r'\b%s\s*\(' % re.escape(name), new) if c.start() != def_pos]
            for c in reversed(calls):
                new = new[:c.end()] + '%s, ' % value + new[c.end():]
            out.append(('local_to_param', '%s: %s=%s' % (name, var, value), new))
            break     # only the first such local
    return out


def fix(build_py, classes, minutes, jobs, out):
    """Focused search: try every shuffle.py rewrite that touches the lines of
    the wrong vregs (and their rivals), keep the best, re-trace, repeat."""
    import time
    import shuffle
    import workbench as wb

    build_py = Path(build_py).resolve()
    src, cfg, addr = shuffle.load_build_py(build_py)
    target = shuffle.Target(src, cfg, addr)
    base_name = target.function['name'].split('::')[-1]
    kinds = list(shuffle.GENERATORS)
    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    evaluate = shuffle.Evaluator(target, out / 'work', jobs)
    deadline = time.time() + minutes * 60
    # A traced copy of the draft lives next to it (same relative includes).
    draft = target.source.with_name(target.source.stem + '.regfix' + target.source.suffix)
    bp_text = build_py.read_text(encoding='utf-8')
    bp_text = re.sub(r'^SOURCE\s*=.*$', lambda _m: 'SOURCE = Path(r%r)' % str(draft), bp_text,
                     count=1, flags=re.M)
    traced_bp = out / 'build.py'
    traced_bp.write_text(bp_text.replace('Path(__file__).resolve().parent',
                                         'Path(r%r)' % str(build_py.parent)), encoding='utf-8')
    text = target.text
    best = evaluate(text)
    trail = []
    log = open(out / 'log.txt', 'a', encoding='utf-8')

    def say(msg):
        print(msg)
        log.write(msg + '\n')
        log.flush()

    say('start %s: %d words' % (target.label, best[0]))
    rounds = 0
    while time.time() < deadline and best[0] > 0:
        rounds += 1
        draft.write_text(text, encoding='utf-8')
        result, proc, _, _ = analyse(traced_bp, classes)
        if proc is None:
            say('trace failed; stopping')
            break
        lines = focus_lines(proc, classes)
        if not lines:
            say('no wrong vreg left with a source line; stopping')
            break
        starts = [0]
        for line in text.split('\n'):
            starts.append(starts[-1] + len(line) + 1)

        def line_of(pos):
            import bisect
            return bisect.bisect_right(starts, pos)

        # Inlined code carries the caller's line: widen the focus to the
        # bodies (and parameter lists) of inlines called on focus lines.
        src_lines = text.split('\n')
        called = set()
        for ln in lines:
            if 1 <= ln <= len(src_lines):
                called.update(re.findall(r'([A-Za-z_]\w*)\s*\(', src_lines[ln - 1]))
        inlines = []
        for region in shuffle.regions(text, base_name, True):
            short = region.name.split('::')[-1]
            if short in called and short != base_name:
                inlines.append(short)
                head = text.rfind('\n', 0, text.rfind(short, 0, region.body_start)) + 1
                lines.update(range(line_of(head), line_of(region.body_end) + 1))

        edits = []
        for kind, label, parts in shuffle.all_edits(text, base_name, kinds):
            if any(line_of(s) in lines or line_of(max(s, e - 1)) in lines for s, e, _ in parts):
                edits.append((kind, label, parts))
        say('round %d: %d words, %d focus lines, %d focused rewrites'
            % (rounds, best[0], len(lines), len(edits)))
        scored = []
        whole = param_orders(text, inlines)
        for kind, label, moved in locals_to_params(text, inlines):
            whole.append((kind, label, moved))
            for k2, l2, t2 in param_orders(moved, inlines):
                whole.append((kind + '+' + k2, label + ' ' + l2, t2))
        if whole:
            say('  + %d parameter orders of %s' % (len(whole), ', '.join(inlines)))
        for kind, label, parts in edits + [(k, l, None) for k, l, _ in whole]:
            if time.time() > deadline:
                break
            cand = shuffle.apply_edit(text, parts) if parts is not None else                 next(t for k, l, t in whole if l == label)
            score = evaluate(cand)
            scored.append((score, kind, label, parts or [], cand))
        scored.sort(key=lambda x: x[0])
        if scored and scored[0][0] < best:
            best, text = scored[0][0], scored[0][4]
            trail.append('%s %s' % (scored[0][1], scored[0][2]))
            say('  accepted %s %s -> %d words' % (scored[0][1], scored[0][2], best[0]))
            continue
        # no single rewrite helps: try pairs among the equal-score ones
        flat = [x for x in scored if x[0][0] <= best[0]][:12]
        improved = False
        for i in range(len(flat)):
            for j in range(i + 1, len(flat)):
                if time.time() > deadline:
                    break
                try:
                    cand = shuffle.apply_edit(text, flat[i][3] + flat[j][3])
                except Exception:  # noqa: BLE001
                    continue
                score = evaluate(cand)
                if score < best:
                    best, text = score, cand
                    trail.append('%s %s + %s %s' % (flat[i][1], flat[i][2], flat[j][1], flat[j][2]))
                    say('  accepted pair -> %d words' % best[0])
                    improved = True
                    break
            if improved:
                break
        if not improved:
            say('  no focused rewrite helps; stopping')
            break
    best_path = target.source.with_name(target.source.stem + '.regbest' + target.source.suffix)
    best_path.write_text(text, encoding='utf-8')
    if draft.exists():
        draft.unlink()
    say('best %d words -> %s' % (best[0], best_path))
    for t in trail:
        say('  ' + t)
    log.close()
    return best[0], best_path


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'fix':
        ap = argparse.ArgumentParser(prog='regtrace.py fix', description=fix.__doc__)
        ap.add_argument('build_py', type=Path)
        ap.add_argument('--minutes', type=float, default=10)
        ap.add_argument('--jobs', type=int, default=2)
        ap.add_argument('--class', dest='cls', choices=['gpr', 'fpr', 'both'], default='both')
        args = ap.parse_args(sys.argv[2:])
        classes = {'gpr': {0}, 'fpr': {1}, 'both': {0, 1}}[args.cls]
        out = Path(__file__).resolve().parent.parent / 'build' / 'regtrace' / 'fix' / \
            args.build_py.resolve().parent.name
        words, path = fix(args.build_py, classes, args.minutes, args.jobs, out)
        return 0 if words == 0 else 1
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('build_py', type=Path)
    ap.add_argument('--all', action='store_true', help='list every vreg, not just named or wrong ones')
    ap.add_argument('--class', dest='cls', choices=['gpr', 'fpr', 'both'], default='both')
    ap.add_argument('--no-probe', action='store_true',
                    help='skip the per-vreg probe rebuilds (physical-register votes only)')
    ap.add_argument('--force', metavar='NAME=REG,...',
                    help='what-if: recolour these vregs (by name or number) inside the '
                         'compiler and report the resulting diff; 0 words means the '
                         'function is pure allocation away from matching. "retail" '
                         'recolours every vreg to the register retail gives it')
    args = ap.parse_args()
    classes = {'gpr': {0}, 'fpr': {1}, 'both': {0, 1}}[args.cls]

    trace, result = run_build(args.build_py)
    if not result or result.get('error'):
        print('build failed: %s' % (result or {}).get('error'))
        return 2
    proc = pick_proc(trace, result['symbol'])
    if proc is None:
        print('no allocator trace captured')
        return 2

    if args.force and args.force != 'retail':
        override = parse_force(args.force, proc)
        _, forced = run_build(args.build_py, override, proc['name'])
        print('baseline: %s' % __import__('workbench').score_text(result))
        print('forced %s: %s' % (args.force, __import__('workbench').score_text(forced)))
        return 0

    vvotes = {}
    if not args.no_probe:
        votes, _ = register_votes(result['actual'], result['expected'])
        for cls in classes:
            if cls not in proc['passes'] or not proc['passes'][cls][-1].get('done'):
                continue
            nodes = proc['passes'][cls][-1]['nodes']
            n_real = proc['passes'][cls][-1]['n_real']
            suspect = set()
            for r, tally in ((r, t) for (c, r), t in votes.items() if c == cls):
                best = max(tally, key=tally.get)
                if best != r or len(tally) > 1:
                    suspect.add(r)
            vregs = [v for v, n in nodes.items() if v >= n_real and n.get('color') in suspect]
            if len(vregs) > 60:
                vregs = [v for v in vregs if nodes[v]['name']] [:60]
            vvotes.update(own_votes(args.build_py, result, proc, cls, vregs))
        map_lines(args.build_py, result)
    text = report(proc, result, classes, args.all, vvotes)
    if args.force == 'retail':
        override = {}
        for cls in classes:
            if cls not in proc['passes']:
                continue
            for v, n in proc['passes'][cls][-1]['nodes'].items():
                if n.get('want') is not None and n.get('color') is not None and n['want'] != n['color']:
                    override[(cls, v)] = n['want']
        _, forced = run_build(args.build_py, override, proc['name'])
        wbm = __import__('workbench')
        print('baseline: %s' % wbm.score_text(result))
        print('forced every vreg to its retail register (%d recoloured): %s'
              % (len(override), wbm.score_text(forced)))
        for row in (forced or {}).get('mismatches', [])[:20]:
            print('  %08x retail %08x %-32s build %08x %s' % (
                row['address'], row['expected'], wbm.instruction_text(row['expected']),
                row['actual'], wbm.instruction_text(row['actual'])))
        return 0
    print(text)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
