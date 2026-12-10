"""DWARF register check: does the draft have the original's variables, in the original's registers?

The retail ELF's DWARF lists every parameter and local of every function with
its location: a register (the register of the variable's first use) or a
stack slot (spilled).  A draft compiled with -g carries the same records for
its own variables.  Comparing the two by name shows, before any permuting:

  missing   a retail local the draft does not declare (a counter or pointer
            the original kept as a variable)
  extra     a draft local the original did not have (inline that expression,
            or it is a retail local under another name)
  moved     same name, other register
  swapped   draft A sits where retail keeps B and the other way round:
            the two roles are exchanged in the draft
  role      an extra draft local sits in the register of a missing retail
            local: probably the same variable under another name

Fable's trans 0x3ec7a0 went 75 -> 20 words by making the variable set and
first-use registers agree with DWARF, then shuffle.py closed it
(build/fable/PATTERNS.md, "Use the DWARF local list as the list of variables").

  python -B tools/dwarfregs.py <build.py|dir|0xADDR>     one draft (0xADDR: retail list only)
  python -B tools/dwarfregs.py batch [--labels regs] [--max-words 60]
        rows of build/rank/rank.json (with semdiff labels from hints.json)
        -> build/dwarfregs/REPORT.md
  python -B tools/dwarfregs.py parks [--all-shapes] [--rebuild]
        near-miss ledger rows (build/*/near*miss*.txt): build each draft, keep
        those whose diff is register-only (or register+slots), and flag drafts
        that declare more locals than DWARF lists -> build/dwarfregs/PARKS.md

More locals than DWARF (Fable, classCONFIG::main): when a draft needs locals
the retail list does not have, the original kept them inside an inlined
function (its locals are not in the caller's DWARF record).  Move the block
that uses the extra locals into an inline function; that fixes saved-register
swaps that no reordering of the caller's locals does.
"""
import argparse
import json
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(DECOMP / 'tools'))
import shuffle  # noqa: E402
import workbench as wb  # noqa: E402
from dwarf1 import attributes, subprogram  # noqa: E402
from match import Elf  # noqa: E402

OUT = DECOMP / 'build' / 'dwarfregs'
GPR = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
       's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']


def where(location):
    if not location:
        return '?'
    kind = location.get('kind')
    if kind == 'register':
        reg = location.get('register')
        if reg is None:
            return '?'
        return GPR[reg] if reg < 32 else 'f%d' % (reg - 32)
    if 'offset' in location:
        return 'stack %s' % location['offset']
    return kind or '?'


def variables(sp):
    result = {}
    for kind in ('formal_parameters', 'local_variables'):
        for item in (sp or {}).get(kind) or []:
            name = item.get('name')
            if not name:
                continue
            key = name
            n = 2
            while key in result:          # same name in two scopes
                key = '%s#%d' % (name, n)
                n += 1
            result[key] = {'where': where(item.get('location')), 'param': kind == 'formal_parameters'}
    return result


def retail_vars(address):
    return variables(wb.signature(address, include_locals=True))


def draft_vars(target):
    """Variables of the target function from a -g object compile of the draft."""
    config = target.config
    base = target.function['name'].split('::')[-1]
    linkage = target.function.get('symbol') or ''
    with tempfile.TemporaryDirectory(prefix='dwarfregs-') as folder:
        obj = Path(folder) / 'draft.o'
        command = [str(config['compiler']), '-c', config.get('opt', '-O3'), '-cwd', 'include',
                   '-I%s' % target.source.parent, '-I%s' % target.source.parent.parent,
                   '-I%s' % (DECOMP / 'src'), *(config.get('flags') or ()), '-g',
                   '-o', str(obj), str(target.source)]
        run = subprocess.run(command, timeout=120, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        if run.returncode or not obj.exists():
            raise RuntimeError('compile failed: %s' % (run.stdout + run.stderr).decode(errors='replace')[:300])
        elf = Elf(str(obj))
        # a -g object has one .debug section per function group: search all
        blobs = [elf.section_data(elf.sections[i]) for i, n in enumerate(elf.names) if n == '.debug']
    best = None
    for data in blobs:
        best = _find(data, base, linkage, best)
    if best is None:
        raise RuntimeError('function %s not found in the -g object' % base)
    return variables(best)


def _find(data, base, linkage, best):
    cursor = 0
    while cursor + 6 <= len(data):
        size, = struct.unpack_from('<I', data, cursor)
        if size < 4:
            break
        if size >= 6:
            tag, = struct.unpack_from('<H', data, cursor + 4)
            if tag in (0x06, 0x14):
                try:
                    values = attributes(data, cursor + 6, cursor + size)
                except (ValueError, struct.error):
                    values = {}
                names = {values.get(0x38), values.get(0x2000), values.get(0x2007)}
                if base in names or linkage in names:
                    sp = subprogram(data, cursor, codewarrior=True, include_locals=True)
                    if sp and (sp.get('linkage_name') == linkage or best is None):
                        best = sp
        cursor += size
    return best


def compare(retail, draft):
    notes = []
    common = [n for n in retail if n in draft]
    missing = [n for n in retail if n not in draft]
    extra = [n for n in draft if n not in retail]
    moved = [n for n in common if retail[n]['where'] != draft[n]['where']]
    by_retail_reg = {}
    for n in retail:
        by_retail_reg.setdefault(retail[n]['where'], []).append(n)
    swapped = set()
    for a in moved:
        for b in moved:
            if a < b and draft[a]['where'] == retail[b]['where'] and draft[b]['where'] == retail[a]['where']:
                notes.append(('swapped', '%s and %s: draft %s=%s %s=%s, retail the other way round' % (
                    a, b, a, draft[a]['where'], b, draft[b]['where'])))
                swapped.update((a, b))
    for n in moved:
        if n in swapped:
            continue
        holder = [m for m in by_retail_reg.get(draft[n]['where'], []) if m != n]
        notes.append(('moved', '%s: draft %s, retail %s%s' % (
            n, draft[n]['where'], retail[n]['where'],
            ' (retail keeps %s there)' % ', '.join(holder) if holder else '')))
    for n in missing:
        if retail[n]['param']:
            continue              # unused parameters have no record in the draft
        role = [m for m in extra if draft[m]['where'] == retail[n]['where']]
        notes.append(('missing', 'retail local %s (%s) is not declared in the draft%s' % (
            n, retail[n]['where'], '; draft %s sits in that register (same variable?)' % ', '.join(role)
            if role else '')))
    for n in extra:
        if any(retail[m]['where'] == draft[n]['where'] for m in missing):
            continue
        notes.append(('extra', 'draft local %s (%s) is not in the retail list: inline it or rename it' % (
            n, draft[n]['where'])))
    return notes


def check(spec, quiet=False):
    if isinstance(spec, str) and spec.startswith('0x'):
        address = wb.parse_int(spec)
        retail = retail_vars(address)
        if not quiet:
            for n, v in retail.items():
                print('  %-6s %-20s %s' % ('param' if v['param'] else 'local', n, v['where']))
        return {'address': hex(address), 'retail': retail}
    path = Path(spec)
    if path.is_dir():
        path = path / 'build.py'
    source, config, address = shuffle.load_build_py(path)
    target = shuffle.Target(source, config, address)
    retail = retail_vars(target.address)
    draft = draft_vars(target)
    notes = compare(retail, draft)
    report = {'address': hex(target.address), 'name': target.label, 'draft': str(path),
              'retail': retail, 'draft_vars': draft, 'notes': notes}
    if not quiet:
        print('# %s %s  (%s)' % (hex(target.address), target.label, path))
        print('  %-20s %-10s %s' % ('variable', 'retail', 'draft'))
        for n in list(retail) + [m for m in draft if m not in retail]:
            print('  %-20s %-10s %s' % (n, retail.get(n, {}).get('where', '-'), draft.get(n, {}).get('where', '-')))
        if not notes:
            print('  variables and registers agree with DWARF')
        for kind, text in notes:
            print('  %-8s %s' % (kind, text))
    return report


def batch(labels, max_words):
    rank = json.loads((DECOMP / 'build' / 'rank' / 'rank.json').read_text(encoding='utf-8'))
    hints_path = DECOMP / 'build' / 'rank' / 'hints.json'
    hints = json.loads(hints_path.read_text(encoding='utf-8')) if hints_path.exists() else {}
    rows = []
    for row in rank:
        best = row.get('best') or {}
        path = best.get('path') or ''
        if row.get('claimed') or not path.endswith('build.py') or not (DECOMP / path).exists():
            continue
        if best.get('diff') is None or best['diff'] > max_words:
            continue
        if labels and not set(labels) & set(hints.get(path, {}).get('labels') or []):
            continue
        try:
            report = check(str(DECOMP / path), quiet=True)
        except Exception as exc:  # noqa: BLE001
            report = {'address': row['address'], 'name': row['name'], 'draft': path,
                      'error': str(exc)[:200], 'notes': []}
        report['words'] = best['diff']
        rows.append(report)
        print('%s %-30s %3s words  %s' % (row['address'], row['name'][:30], best['diff'],
                                         report.get('error') or ', '.join(k for k, _ in report['notes']) or 'agree'),
              flush=True)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'batch.json').write_text(json.dumps(rows, indent=1), encoding='utf-8')
    lines = ['# DWARF variable check of near drafts (tools/dwarfregs.py)', '',
             '%d drafts; %d disagree with the retail variable list or registers.' % (
                 len(rows), sum(1 for r in rows if r.get('notes'))), '']
    for r in sorted(rows, key=lambda r: (not r.get('notes'), r['words'])):
        lines.append('## %s %s (%s words)' % (r['address'], r.get('name'), r['words']))
        lines.append('draft `%s`' % r['draft'])
        if r.get('error'):
            lines.append('- error: %s' % r['error'])
        for kind, text in r.get('notes') or []:
            lines.append('- **%s** %s' % (kind, text))
        if not r.get('notes') and not r.get('error'):
            lines.append('- agrees with DWARF')
        lines.append('')
    (OUT / 'REPORT.md').write_text('\n'.join(lines), encoding='utf-8')
    print('wrote build/dwarfregs/REPORT.md')


def parks(all_shapes=False, rebuild=False):
    """Register-only parks whose draft declares more locals than DWARF lists."""
    import ipa_candidates  # noqa: PLC0415  (park_shape builds a ledger draft)
    paths = sorted(set((DECOMP / 'build').glob('*/near*miss*.txt')))
    rows = shuffle.ledger_rows(paths)
    cache_path = DECOMP / 'build' / 'ipa_parks' / 'shapes.json'
    cache = {}
    if cache_path.exists() and not rebuild:
        cache = json.loads(cache_path.read_text(encoding='utf-8'))
    registered = set(wb.manifest_by_address())
    shapes = ('register-only', 'register+slots') if all_shapes else ('register-only',)
    out = []
    for address, row in sorted(rows.items()):
        if address in registered:
            continue
        key = '%x' % address
        try:
            row.setdefault('name', wb.resolve(hex(address), quiet=True).get('name'))
        except SystemExit:
            pass
        if key not in cache:
            try:
                shape, words, note = ipa_candidates.park_shape(row)
            except Exception as exc:  # noqa: BLE001
                shape, words, note = None, None, 'error: %s' % str(exc)[:120]
            cache[key] = {'shape': shape, 'words': words, 'note': note}
            cache_path.parent.mkdir(parents=True, exist_ok=True)
            cache_path.write_text(json.dumps(cache, indent=1), encoding='utf-8')
        info = cache[key]
        if info['shape'] not in shapes:
            continue
        try:
            target, reason = shuffle.target_for_row(row)
            if target is None:
                raise RuntimeError(reason)
            retail = retail_vars(target.address)
            draft = draft_vars(target)
        except Exception as exc:  # noqa: BLE001
            out.append({'address': wb.hexaddr(address), 'name': row.get('name'), 'shape': info['shape'],
                        'words': info['words'], 'error': str(exc)[:200]})
            print('%s %-30s error %s' % (wb.hexaddr(address), row.get('name'), str(exc)[:80]), flush=True)
            continue
        r_locals = [n for n, v in retail.items() if not v['param']]
        d_locals = [n for n, v in draft.items() if not v['param']]
        extra = [n for n in d_locals if n not in retail]
        entry = {'address': wb.hexaddr(address), 'name': row.get('name'), 'shape': info['shape'],
                 'words': info['words'], 'source': row.get('source'),
                 'retail_locals': len(r_locals), 'draft_locals': len(d_locals), 'extra': extra,
                 'missing': [n for n in r_locals if n not in draft],
                 'flag': len(d_locals) > len(r_locals)}
        out.append(entry)
        print('%s %s %-30s %4s words %-14s locals draft %d / DWARF %d%s' % (
            '*' if entry['flag'] else ' ', entry['address'], (entry['name'] or '')[:30], entry['words'],
            entry['shape'], len(d_locals), len(r_locals),
            '  extra: ' + ', '.join(extra) if extra else ''), flush=True)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'parks.json').write_text(json.dumps(out, indent=1), encoding='utf-8')
    flagged = [e for e in out if e.get('flag')]
    lines = ['# Parks whose draft has more locals than DWARF (tools/dwarfregs.py parks)', '',
             '%d parks with a %s diff checked; %d declare more locals than the retail DWARF list.' % (
                 len(out), ' or '.join(shapes), len(flagged)),
             'Move the block that uses the extra locals into an inline function (Fable, classCONFIG::main).', '']
    for e in sorted(out, key=lambda e: (not e.get('flag'), e.get('words') or 0)):
        if e.get('error'):
            lines.append('- %s %s: error %s' % (e['address'], e['name'], e['error']))
            continue
        lines.append('- %s%s %s, %s words, %s: draft %d locals, DWARF %d%s%s. Source %s' % (
            '**flag** ' if e['flag'] else '', e['address'], e['name'], e['words'], e['shape'],
            e['draft_locals'], e['retail_locals'],
            '; extra ' + ', '.join(e['extra']) if e['extra'] else '',
            '; missing ' + ', '.join(e['missing']) if e['missing'] else '', e['source']))
    (OUT / 'PARKS.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('%d checked, %d flagged; wrote build/dwarfregs/PARKS.md' % (len(out), len(flagged)))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('target', help='build.py, draft dir, 0xADDR, or "batch"')
    parser.add_argument('--labels', nargs='*', default=None, help='batch: only these semdiff labels (e.g. regs)')
    parser.add_argument('--max-words', type=int, default=60)
    parser.add_argument('--all-shapes', action='store_true', help='parks: also register+slots diffs')
    parser.add_argument('--rebuild', action='store_true', help='parks: rebuild drafts instead of build/ipa_parks/shapes.json')
    args = parser.parse_args()
    if args.target == 'parks':
        parks(args.all_shapes, args.rebuild)
    elif args.target == 'batch':
        batch(args.labels, args.max_words)
    else:
        check(args.target)


if __name__ == '__main__':
    main()
