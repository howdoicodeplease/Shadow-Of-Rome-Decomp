"""Rewrite starter kit: everything needed to write one function clean from retail.

Rewriting a small function from the retail code, its DWARF variables and the
types of already-matched functions matched 7 functions in an hour (2026-12-06),
faster than permuting a Ghidra draft; most of the time went into collecting
context.  This collects it in one file next to a compilable scaffold:

  KIT.md
    1. signature, DWARF parameters/locals with their retail registers
    2. compiler setting of the registered functions of the same source file
    3. annotated disassembly: labels on branch targets, callee names, gp and
       %hi/%lo globals by name, member names for loads/stores through a
       typed parameter or local while its register still holds it (marked ?)
    4. matched code to copy from: registered C lines that call the same
       callees or touch the same globals, and registered files of the class
    5. drafts that already exist for the function, with their scores
  <name>.cpp, build.py, disassembly.txt   from tools/scaffold.py (b50 config)

  python -B tools/kit.py 0xADDR [--out DIR]
  python -B tools/kit.py top [--from 50 --count 20]   kits for rank rows (default rows 50+,
                                                      where sibling drafts are poor)
Output: build/kit/<addr>_<name>/.  Nothing is built; scaffold only writes files.
"""
import argparse
import collections
import json
import re
import subprocess
import sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(DECOMP / 'tools'))
import workbench as wb  # noqa: E402

OUT = DECOMP / 'build' / 'kit'
GPR = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
       's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']
STORE_OPS = {0x28, 0x29, 0x2b, 0x3f, 0x1f, 0x39, 0x3d}
LOAD_OPS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37, 0x1e, 0x31, 0x35}
_SOURCES = None


# ---------------------------------------------------------------------------
# registered sources


def registered_sources():
    """[(path, lines)] of every registered C/C++ source (read once)."""
    global _SOURCES
    if _SOURCES is None:
        seen, _SOURCES = set(), []
        for entry in wb.manifest_entries():
            source = ((entry.get('variants') or [{}])[0]).get('source') or ''
            if not source.endswith(('.c', '.cpp')) or source in seen:
                continue
            seen.add(source)
            path = (DECOMP / 'config' / source).resolve()
            try:
                _SOURCES.append((path, path.read_text(encoding='utf-8', errors='replace').splitlines()))
            except OSError:
                pass
    return _SOURCES


def rel(path):
    try:
        return Path(path).resolve().relative_to(DECOMP).as_posix()
    except ValueError:
        return str(path)


def uses(name, limit=3, near=''):
    """Registered source lines that use name as a whole word, skipping
    prototypes, externs and definitions; files of the same source file first."""
    if not name or len(name) < 4:
        return []
    pattern = re.compile(r'\b%s\b' % re.escape(name))
    decl = re.compile(r'^\s*(?:extern\b|//|#|[\w\s\*]+\b%s\s*\([^;{]*\)\s*(?:;|\{|$))' % re.escape(name))
    hits = []
    for path, lines in registered_sources():
        for number, line in enumerate(lines, 1):
            if pattern.search(line) and not decl.match(line):
                hits.append((near not in rel(path) if near else True,
                             '%s:%d: %s' % (rel(path), number, line.strip()[:110])))
                break
    hits.sort(key=lambda h: h[0])
    return [h for _, h in hits[:limit]]


# ---------------------------------------------------------------------------
# DWARF


def class_of(type_info):
    """Class name of a pointer-to-class DWARF type, or None."""
    if not type_info or 'pointer' not in (type_info.get('modifiers') or []):
        return None
    name = (type_info.get('type_reference') or {}).get('name')
    if not name or name in wb.FUNDAMENTAL_NAMES:
        return None
    return name


FLOAT_TYPES = ('float', 'double')


def variables(sp):
    """Parameters and locals; parameters also get their EABI entry register
    (integers and pointers a0-a3 then t0-t3, floats f12-f19)."""
    rows = []
    next_int, next_float = 4, 12
    for kind in ('formal_parameters', 'local_variables'):
        for item in (sp or {}).get(kind) or []:
            loc = item.get('location') or {}
            reg = loc.get('register') if loc.get('kind') == 'register' else None
            entry = None
            if kind == 'formal_parameters':
                spelled = wb.type_name(item.get('type'))
                if spelled in FLOAT_TYPES and next_float < 20:
                    entry, next_float = 'f%d' % next_float, next_float + 1
                elif next_int < 12:
                    entry, next_int = GPR[next_int], next_int + 1
            rows.append({'entry': entry, 'kind': 'param' if kind == 'formal_parameters' else 'local',
                         'name': item.get('name') or '?', 'type': wb.type_name(item.get('type')),
                         'class': class_of(item.get('type')), 'reg': reg,
                         'where': (GPR[reg] if reg is not None and reg < 32 else
                                   'f%d' % (reg - 32) if reg is not None else
                                   'stack %s' % loc.get('offset') if 'offset' in loc else '?')})
    return rows


def member_name(cls, offset):
    try:
        members = wb.class_members(cls) or {}
    except Exception:  # noqa: BLE001
        return None
    item = members.get(offset)
    if item is None:
        for start in sorted(members):
            if start <= offset:
                item = (members[start], offset - start)
        if isinstance(item, tuple):
            m, extra = item
            name = m.get('name') if isinstance(m, dict) else str(m)
            return '%s+%d' % (name, extra) if extra else name
        return None
    return item.get('name') if isinstance(item, dict) else str(item)


_DEFSYM_NAMES = None


def known_name(address):
    """Name for a retail address: the symbol, or else the defsym name registered
    sources use most for it (FUN_00103000 -> sceVu0ApplyMatrix)."""
    global _DEFSYM_NAMES
    name = wb.symbol_at(address)
    if not re.match(r'(FUN|func|ext)_', name):
        return name
    if _DEFSYM_NAMES is None:
        counts = collections.defaultdict(collections.Counter)
        for entry in wb.manifest_entries():
            for item in wb.parse_command(((entry.get('variants') or [{}])[0]).get('command') or [])['defsyms']:
                if '=' in item:
                    n, v = item.split('=', 1)
                    value = wb.parse_int(v)
                    if value is not None and not re.match(r'(FUN|func|ext|DAT)_', n):
                        counts[value][n] += 1
        _DEFSYM_NAMES = {a: c.most_common(1)[0][0] for a, c in counts.items()}
    return _DEFSYM_NAMES.get(address, name)


# ---------------------------------------------------------------------------
# annotated listing


FPU_FN = {0x00: 'add', 0x01: 'sub', 0x02: 'mul', 0x03: 'div', 0x04: 'sqrt', 0x05: 'abs', 0x06: 'mov',
          0x07: 'neg', 0x16: 'rsqrt', 0x18: 'adda', 0x19: 'suba', 0x1a: 'mula', 0x1c: 'madd', 0x1d: 'msub',
          0x1e: 'madda', 0x1f: 'msuba', 0x24: 'cvt.w', 0x28: 'max', 0x29: 'min', 0x30: 'c.f', 0x32: 'c.eq',
          0x34: 'c.lt', 0x36: 'c.le'}


def fpu_text(word):
    """Text for the COP1, lwc1/swc1 and lq/sq words workbench's decoder leaves as opN."""
    op, rs, rt = (word >> 26) & 0x3f, (word >> 21) & 0x1f, (word >> 16) & 0x1f
    fs, fd, fn = (word >> 11) & 0x1f, (word >> 6) & 0x1f, word & 0x3f
    simm = (word & 0xffff) - 0x10000 if word & 0x8000 else word & 0xffff
    if op in (0x31, 0x39):
        return '%s f%d,%d(%s)' % ('lwc1' if op == 0x31 else 'swc1', rt, simm, GPR[rs])
    if op in (0x36, 0x3e):
        return '%s vf%d,%d(%s)' % ('lqc2' if op == 0x36 else 'sqc2', rt, simm, GPR[rs])
    if op in (0x1e, 0x1f):
        return '%s %s,%d(%s)' % ('lq' if op == 0x1e else 'sq', GPR[rt], simm, GPR[rs])
    if op != 0x11:
        return None
    if rs == 0x00:
        return 'mfc1 %s,f%d' % (GPR[rt], fs)
    if rs == 0x04:
        return 'mtc1 %s,f%d' % (GPR[rt], fs)
    if rs == 0x02:
        return 'cfc1 %s,f%d' % (GPR[rt], fs)
    if rs == 0x06:
        return 'ctc1 %s,f%d' % (GPR[rt], fs)
    if rs == 0x08:
        return '%s %+d' % (('bc1f', 'bc1t', 'bc1fl', 'bc1tl')[rt & 3], simm * 4)
    if rs == 0x14 and fn == 0x20:
        return 'cvt.s.w f%d,f%d' % (fd, fs)
    if rs == 0x10:
        name = FPU_FN.get(fn)
        if name is None:
            return None
        if name.startswith('c.'):
            return '%s.s f%d,f%d' % (name, fs, rt)
        if name in ('sqrt', 'abs', 'mov', 'neg', 'cvt.w'):
            return '%s.s f%d,f%d' % (name, fd, fs if name != 'sqrt' else rt)
        if name.endswith('a') and name in ('adda', 'suba', 'mula', 'madda', 'msuba'):
            return '%s.s f%d,f%d' % (name, fs, rt)
        return '%s.s f%d,f%d,f%d' % (name, fd, fs, rt)
    return None


def written_reg(info):
    """GPR a MIPS instruction writes, or None (enough for tracking typed pointers)."""
    op = info['op']
    if op == 0:
        return info['rd'] if info['fn'] not in (0x08, 0x18, 0x19, 0x1a, 0x1b) else None
    if op == 3:
        return 31
    if op in (0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19) or op in LOAD_OPS or op == 0x1a:
        return info['rt']
    if op == 0x1c:
        return info['rd']
    return None


def lui_refs(insts):
    """{site: data address} for `lui r,HI` then a load/store `off(r)` or an
    `addiu r2,r,lo` address that
    the prebuilt absolute-reference table missed (MWCC's `lui at` form)."""
    hi, out = {}, {}
    clobber = 0
    for pc, info in insts:
        op = info['op']
        if clobber == 1:
            # the call returned: caller-saved registers no longer hold HI
            for r in list(hi):
                if r < 16 or r in (24, 25, 31):
                    hi.pop(r)
        clobber = max(0, clobber - 1)
        if op == 3 or (op == 0 and info['fn'] == 9):
            clobber = 2         # applies after the delay slot
        if (op in LOAD_OPS or op in STORE_OPS or op in (0x09, 0x31, 0x39)) and info['rs'] in hi:
            target = (hi[info['rs']] + info['simm']) & 0xffffffff
            if 0x400000 <= target < 0x2000000:
                out[pc] = target
        if op == 0x0f:
            hi[info['rt']] = info['imm'] << 16
            continue
        w = written_reg(info)
        if w is not None:
            hi.pop(w, None)
    return out


def annotate(fn, var_rows):
    address, size = fn['address'], fn['size']
    insts = wb.instructions(address, size)
    labels = {}
    for pc, info in insts:
        t = wb.branch_target(info, pc)
        if t is not None and info['op'] != 3 and address <= t < address + size:
            labels.setdefault(t, 'L_%x' % t)
    gp = {r['site']: r for r in wb.gp_references(address)}
    absolute = {}
    for r in wb.absolute_references(address):
        for site in (r['site'], r['lui_site']):
            if site is not None:
                absolute[site] = r
    for site, target in lui_refs(insts).items():
        if site not in absolute:
            names = [wb.variable_name(target)] if wb.variable_name(target) else []
            absolute[site] = {'target': target, 'variables': names}
    # typed pointer registers: params at entry, locals from their first write
    holds = {}
    for v in var_rows:
        if v['class'] and v['entry'] in GPR:
            holds[GPR.index(v['entry'])] = (v['name'], v['class'])
    local_regs = {v['reg']: (v['name'], v['class']) for v in var_rows
                  if v['class'] and v['reg'] is not None and v['reg'] < 32 and v['kind'] == 'local'}
    lines = []
    for pc, info in insts:
        if pc in labels:
            lines.append('%s:' % labels[pc])
        text = info['text']
        if text.startswith('op0x') or info['op'] in (0x1e, 0x1f, 0x31, 0x39, 0x3e, 0x36):
            text = fpu_text(info['word']) or text
        notes = []
        t = wb.branch_target(info, pc)
        if info['op'] == 3 and t is not None:
            notes.append('-> %s' % known_name(t))
        elif t is not None and t in labels:
            text = re.sub(r'[+-]\d+$', labels[t], text)
        if info['op'] == 0x0f and info['imm']:
            import struct
            value = struct.unpack('<f', struct.pack('<I', info['imm'] << 16))[0]
            if 1e-4 < abs(value) < 1e8:
                notes.append('%gf if used as a float' % value)
        if pc in gp:
            r = gp[pc]
            notes.append('gp: %s%s' % (wb.variable_name(r['target']),
                                       '' if not r.get('offset') else ''))
        if pc in absolute:
            r = absolute[pc]
            notes.append('&%s' % (r['variables'][0] if r['variables'] else 'DAT_%08x' % r['target']))
        op = info['op']
        if (op in LOAD_OPS or op in STORE_OPS) and info['rs'] in holds:
            name, cls = holds[info['rs']]
            member = member_name(cls, info['simm'])
            notes.append('%s->%s?' % (name, member or '+0x%x' % info['simm']))
        w = written_reg(info)
        if w is not None and w != 0:
            holds.pop(w, None)
            if w in local_regs:
                holds[w] = local_regs[w]
        lines.append('  %08x  %-30s%s' % (pc, text, ('  # ' + '; '.join(notes)) if notes else ''))
    return lines


# ---------------------------------------------------------------------------
# the kit


def unit_setting(fn):
    try:
        import unitflags
        by_unit = unitflags.collect()
        unit = unitflags.unit_of(fn['address'])
        p = unitflags.predict(unit, by_unit, fn['address'])
        if not p:
            return unit, 'no registered C in this file: use -O3 -opt full (the common setting)'
        counts = collections.Counter(s for _, s in by_unit[unit])
        return unit, '%s (%d of %d registered functions of %s; most build the same either way, so '\
            'if a draft is stuck on scheduling or a loop shape, try the other)' % (
                unitflags.label(p[0]), counts[p[0]], sum(counts.values()), unit) + \
            ('; others: ' + ', '.join('%s x%d' % (unitflags.label(s), n)
                                      for s, n in counts.most_common() if s != p[0]) if len(counts) > 1 else '')
    except Exception as exc:  # noqa: BLE001
        return None, 'unknown (%s)' % str(exc)[:80]


def claims(address):
    """Lines of build/families/claimed.txt that claim this address (first claim wins)."""
    path = DECOMP / 'build' / 'families' / 'claimed.txt'
    if not path.exists():
        return []
    rows = []
    for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
        m = re.match(r'\s*(0x[0-9a-fA-F]+)', line)
        if m and int(m.group(1), 16) == address:
            rows.append(line.strip())
    return rows


def existing_drafts(address):
    path = DECOMP / 'build' / 'rank' / 'rank.json'
    if not path.exists():
        return []
    for row in json.loads(path.read_text(encoding='utf-8')):
        if int(row['address'], 16) == address:
            return sorted(row.get('drafts') or [], key=lambda d: (d.get('diff') is None, d.get('diff') or 0))
    return []


def make(token, out=None, scaffold=True):
    fn = wb.resolve(token)
    sp = wb.signature(fn['address'], include_locals=True)
    var_rows = variables(sp)
    safe = wb.safe_name(fn['name'], 'func')
    out = Path(out) if out else OUT / ('%x_%s' % (fn['address'], safe))
    out.mkdir(parents=True, exist_ok=True)
    md = ['# Starter kit: %s %s (%d bytes, %d words)' % (wb.hexaddr(fn['address']), fn['name'],
                                                          fn['size'], fn['size'] // 4), '']
    taken = claims(fn['address'])
    if taken:
        md += ['**Claimed already** (build/families/claimed.txt): %s. Pick another function.' % '; '.join(taken), '']
        print('warning: %s is claimed: %s' % (wb.hexaddr(fn['address']), taken[0]), file=sys.stderr)
    if fn.get('entry'):
        md += ['**Already registered** (%s).' % fn['entry']['variants'][0].get('source'), '']
    md += ['## 1. Signature and variables', '', '```', wb.signature_text(sp) or '(no DWARF signature)', '```', '',
           'Retail register = the register of the first use (DWARF). Declare every local listed here; '
           'the first-use order decides the saved-register order (tools/dwarfregs.py checks a draft).', '',
           '| kind | name | type | entry | retail register |', '|---|---|---|---|---|']
    for v in var_rows:
        md.append('| %s | %s | `%s` | %s | %s |' % (v['kind'], v['name'], v['type'], v['entry'] or '',
                                                   v['where']))
    unit, setting = unit_setting(fn)
    stem = Path(unit).stem if unit else "~"
    md += ['', '## 2. Compiler setting', '', 'Source file `%s`: %s.' % (unit, setting), '']
    md += ['## 3. Annotated disassembly', '',
           '`x->member?` = a load/store through a register that still holds typed variable x '
           '(from DWARF first-use registers; check by hand).', '', '```']
    md += annotate(fn, var_rows)
    md += ['```', '', '## 4. Matched code to copy from', '']
    names = []
    for call in wb.direct_calls(fn['address'], fn['size']):
        sym = known_name(call['target'])
        base = sym.split('__')[0] if not sym.startswith('__') else sym
        if base not in names:
            names.append(base)
    globals_ = []
    for r in wb.gp_references(fn['address']):
        n = wb.variable_name(r['target'])
        if n not in globals_:
            globals_.append(n)
    for r in wb.absolute_references(fn['address']):
        n = r['variables'][0] if r['variables'] else None
        if n and n not in globals_:
            globals_.append(n)
    for target in sorted(set(lui_refs(wb.instructions(fn['address'], fn['size'])).values())):
        n = wb.variable_name(target)
        if n and n not in globals_:
            globals_.append(n)
    if names:
        md += ['Calls (how matched code calls them):', '']
        for n in names:
            hits = uses(n, near=stem)
            md.append('- `%s`' % n + ('' if hits else ' (no registered caller)'))
            md += ['  - `%s`' % h for h in hits]
        md.append('')
    if globals_:
        md += ['Globals (how matched code declares and uses them; declare gp ones '
               '`extern T X __attribute__((section(".sdata")));`):', '']
        for n in globals_:
            hits = uses(n, near=stem)
            md.append('- `%s`' % n + ('' if hits else ' (no registered user)'))
            md += ['  - `%s`' % h for h in hits]
        md.append('')
    classes = sorted({v['class'] for v in var_rows if v['class']})
    for cls in classes:
        files = sorted((rel(p) for p, lines in registered_sources()
                        if any(re.search(r'\b%s\b' % re.escape(cls), line) for line in lines[:200])),
                       key=lambda f: (stem not in f, f))[:6]
        md.append('Registered files that use `%s` (types, member names, inline helpers): %s' % (
            cls, ', '.join('`%s`' % f for f in files) if files else 'none'))
    md += ['', '## 5. Existing drafts', '']
    drafts = existing_drafts(fn['address'])
    if drafts:
        md += ['| words | draft |', '|---:|---|']
        md += ['| %s | `%s` |' % (d.get('diff', '?'), d['path'].replace('\\', '/')) for d in drafts[:8]]
    else:
        md.append('none ranked')
    md += ['', 'Build and score the scaffold here: `python -B %s/build.py` '
           '(then shuffle/dwarfregs/pragma_sweep accept the same build.py).' % rel(out)]
    (out / 'KIT.md').write_text('\n'.join(md) + '\n', encoding='utf-8')
    if scaffold and not (out / 'build.py').exists():
        subprocess.run([sys.executable, '-B', str(DECOMP / 'tools' / 'scaffold.py'), wb.hexaddr(fn['address']),
                        '--out', str(out)], cwd=str(DECOMP), stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                       timeout=300)
    add_mangled_defsyms(out / 'build.py', fn)  # idempotent; also refreshes older kits
    return out


def add_mangled_defsyms(build_py, fn):
    """scaffold.py writes `name=addr` for callees; a C++ method call links
    against the mangled symbol, so add `mangled=addr` next to each."""
    if not build_py.exists():
        return
    text = build_py.read_text(encoding='utf-8')
    extra = []
    for call in wb.direct_calls(fn['address'], fn['size']):
        mangled = known_name(call['target'])
        item = '%s=0x%x' % (mangled, call['target'])
        if (('__' in mangled or mangled != wb.symbol_at(call['target']))
                and item not in text and item not in extra):
            extra.append(item)
    for target in sorted(set(lui_refs(wb.instructions(fn['address'], fn['size'])).values())):
        name = wb.variable_name(target) or 'DAT_%08x' % target
        if re.fullmatch(r'[A-Za-z_]\w*', name) and "'%s=" % name not in text:
            item = '%s=0x%x' % (name, target)
            if item not in extra:
                extra.append(item)
    if extra:
        text = re.sub(r'("defsyms":\s*\[)', lambda m: m.group(1) + ''.join("'%s', " % e for e in extra), text, count=1)
        build_py.write_text(text, encoding='utf-8')


def top(start, count):
    rank = json.loads((DECOMP / 'build' / 'rank' / 'rank.json').read_text(encoding='utf-8'))
    made = 0
    for row in rank[start:]:
        if made >= count:
            break
        if row.get('claimed') or claims(int(row['address'], 16)) or int(row['address'], 16) in wb.manifest_by_address():
            continue
        try:
            out = make(row['address'])
            print('%s %-30s -> %s' % (row['address'], row['name'][:30], rel(out)), flush=True)
            made += 1
        except Exception as exc:  # noqa: BLE001
            print('%s error %s' % (row['address'], str(exc)[:120]), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('target', help='0xADDR / name, or "top"')
    parser.add_argument('--out')
    parser.add_argument('--no-scaffold', action='store_true')
    parser.add_argument('--from', dest='start', type=int, default=50)
    parser.add_argument('--count', type=int, default=20)
    args = parser.parse_args()
    if args.target == 'top':
        top(args.start, args.count)
    else:
        print(rel(make(args.target, args.out, not args.no_scaffold)))


if __name__ == '__main__':
    main()
