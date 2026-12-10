"""Fix propagation: replay a matched draft's hand edits on its family siblings.

A family port (build/families/port/<addr>/) keeps the template clone as
`<name>.cpp.bak` once someone hand-fixes it.  When the fixed draft builds
exact, the edit from `.bak` to the fixed source is a recipe for every other
port of the same seed: they started from the same template and usually miss
the same things (wrong case values aside).

For each fixed donor and each unmatched recipient with the same seed:
  1. Token-align donor.bak with recipient source; equal-length replaced runs
     give a name map (om85 -> om3a, classOM85 -> classOM3A, ...).
  2. Translate donor.bak and the fixed donor through that map.
  3. Split the translated edit into hunks; apply each hunk whose old lines
     occur once in the recipient (whitespace-insensitive).
  4. Build all hunks together; if that does not lower the diff, add hunks
     greedily one at a time and keep each that helps.
Results go to build/propagate/<recipient>/ (never into the port dir) with
a build.py; exact ones print a ready line.  One build at a time.

  python -B tools/propagate.py list                 donors and their recipients
  python -B tools/propagate.py run [--donor 0xA] [--target 0xB]
  python -B tools/propagate.py pair DONOR_DIR RECIPIENT_DIR   any two drafts
  python -B tools/propagate.py reseed [--donor 0xA] [--target 0xB]
      re-port each recipient from the fixed donor itself (siblings.clone_one:
      calls/globals/immediates re-mapped from aligned retail, tables, pins,
      constants), so the hand fixes ride along without hunk anchoring.
"""
import argparse
import difflib
import json
import re
import sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(DECOMP / 'tools'))
import shuffle  # noqa: E402
import workbench as wb  # noqa: E402

PORT = DECOMP / 'build' / 'families' / 'port'
PORT_JSON = DECOMP / 'build' / 'families' / 'port.json'
CLAIMED = DECOMP / 'build' / 'families' / 'claimed.txt'
OUT = DECOMP / 'build' / 'propagate'
TOKEN = re.compile(r'[A-Za-z_]\w*|0[xX][0-9a-fA-F]+|\d+\.?\d*[fF]?|\S')


def claimed():
    if not CLAIMED.exists():
        return set()
    return {int(m, 16) for m in re.findall(r'0x[0-9a-fA-F]+', CLAIMED.read_text(encoding='utf-8'))}


def source_of(directory):
    """(source path, build.py path) of a draft dir."""
    build_py = Path(directory) / 'build.py'
    text = build_py.read_text(encoding='utf-8')
    match = re.search(r"SOURCE\s*=\s*HERE\s*/\s*'([^']+)'", text)
    if match:
        return Path(directory) / match.group(1), build_py
    cpps = [p for p in Path(directory).glob('*.cpp')]
    return (cpps[0] if cpps else None), build_py


def name_map(base, other):
    """Identifier map base -> other from equal-length replaced token runs."""
    a, b = TOKEN.findall(base), TOKEN.findall(other)
    mapping, votes = {}, {}
    matcher = difflib.SequenceMatcher(None, a, b, autojunk=False)
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag != 'replace' or i2 - i1 != j2 - j1:
            continue
        for x, y in zip(a[i1:i2], b[j1:j2]):
            if re.match(r'[A-Za-z_]', x) and re.match(r'[A-Za-z_]', y):
                votes.setdefault(x, {}).setdefault(y, 0)
                votes[x][y] += 1
    for x, ys in votes.items():
        y = max(ys, key=ys.get)
        mapping[x] = y
    return mapping


def translate(text, mapping):
    if not mapping:
        return text
    pattern = re.compile(r'\b(%s)\b' % '|'.join(re.escape(k) for k in sorted(mapping, key=len, reverse=True)))
    return pattern.sub(lambda m: mapping[m.group(1)], text)


def hunks(old, new):
    """Line hunks (old_lines, new_lines, context_before, context_after)."""
    a, b = old.splitlines(), new.splitlines()
    result = []
    matcher = difflib.SequenceMatcher(None, a, b, autojunk=False)
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == 'equal':
            continue
        before = a[max(0, i1 - 2):i1]
        after = a[i2:i2 + 2]
        result.append({'old': a[i1:i2], 'new': b[j1:j2], 'before': before, 'after': after})
    return result


def _norm(line):
    return re.sub(r'\s+', '', line)


def apply_hunk(text, hunk):
    """Apply one hunk to text; None if its anchor is missing or ambiguous."""
    lines = text.splitlines()
    norm = [_norm(line) for line in lines]
    old = [_norm(line) for line in hunk['old']]
    if old:
        key = old
        offset = 0
    else:  # pure insertion: anchor on the context before (or after)
        key = [_norm(line) for line in hunk['before']] or [_norm(line) for line in hunk['after']]
        offset = len(key) if hunk['before'] else 0
        if not key:
            return None
    spots = [i for i in range(len(norm) - len(key) + 1) if norm[i:i + len(key)] == key]
    if len(spots) > 1 and old:  # disambiguate with context
        ctx = [_norm(line) for line in hunk['before']]
        spots = [i for i in spots if norm[max(0, i - len(ctx)):i] == ctx] or spots
    if len(spots) != 1:
        return None
    start = spots[0] + offset
    end = start + len(old)
    return '\n'.join(lines[:start] + hunk['new'] + lines[end:]) + '\n'


def score(target, text, work):
    source = work / target.source.name
    source.write_text(text, encoding='utf-8')
    result = wb.build_score(source, target.function, target.config, work=work / 'build')
    if result.get('error'):
        return None
    return result['diff']


def propagate(donor_dir, recipient_dir, out=None, quiet=False):
    donor_src, _ = source_of(donor_dir)
    bak = Path(str(donor_src) + '.bak')
    if not bak.exists():
        return {'error': 'donor has no .bak'}
    recipient_src, recipient_build = source_of(recipient_dir)
    base_text = bak.read_text(encoding='utf-8')
    fixed_text = donor_src.read_text(encoding='utf-8')
    recipient_text = recipient_src.read_text(encoding='utf-8')
    mapping = name_map(base_text, recipient_text)
    base_t, fixed_t = translate(base_text, mapping), translate(fixed_text, mapping)
    edits = [h for h in hunks(base_t, fixed_t)
             if not all(line.lstrip().startswith('//') for line in h['old'] + h['new'])]
    source, config, address = shuffle.load_build_py(recipient_build)
    target = shuffle.Target(source, config, address)
    address = wb.parse_int(address) if isinstance(address, str) else int(address)
    out = out or OUT / ('%x' % address) / ('from_' + Path(donor_dir).name)
    out.mkdir(parents=True, exist_ok=True)
    work = out / 'work'
    work.mkdir(exist_ok=True)
    before = score(target, recipient_text, work)
    usable = [h for h in edits if apply_hunk(recipient_text, h) is not None]
    report = {'donor': str(donor_dir), 'recipient': str(recipient_dir), 'address': hex(address),
              'before': before, 'hunks': len(edits), 'applicable': len(usable)}
    best_text, best = recipient_text, before
    if usable and before is not None:
        text = recipient_text
        for h in usable:
            text = apply_hunk(text, h) or text
        whole = score(target, text, work)
        report['all_hunks'] = whole
        if whole is not None and whole < best:
            best_text, best = text, whole
        if best > 0:  # greedy one hunk at a time from the best so far
            for h in usable:
                trial = apply_hunk(best_text, h)
                if trial is None:
                    continue
                value = score(target, trial, work)
                if value is not None and value < best:
                    best_text, best = trial, value
                    if best == 0:
                        break
    report['after'] = best
    if best is not None and before is not None and best < before:
        (out / target.source.name).write_text(best_text, encoding='utf-8')
        build_text = recipient_build.read_text(encoding='utf-8')
        build_text = re.sub(r'HERE\.parents\[\d+\]', 'HERE.parents[%d]' % (
            len(out.resolve().relative_to(DECOMP).parts) - 1), build_text)
        (out / 'build.py').write_text(build_text, encoding='utf-8')
        report['draft'] = str(out / 'build.py')
    (out / 'report.json').write_text(json.dumps(report, indent=1), encoding='utf-8')
    if not quiet:
        print('  %s <- %s: %s hunks (%s apply), %s -> %s%s' % (
            hex(address), Path(donor_dir).name, len(edits), len(usable), before, best,
            '  EXACT ' + report['draft'] if best == 0 else ''), flush=True)
    return report


def reseed(donor_dir, recipient_dir, quiet=False):
    import siblings
    donor_src, donor_build = source_of(donor_dir)
    _, donor_config, donor_address = shuffle.load_build_py(donor_build)
    donor_address = wb.parse_int(donor_address) if isinstance(donor_address, str) else int(donor_address)
    _, _, address = shuffle.load_build_py(recipient_build := source_of(recipient_dir)[1])
    address = wb.parse_int(address) if isinstance(address, str) else int(address)
    target_fn = wb.resolve(hex(address), quiet=True)
    linkage = (wb.signature(donor_address) or {}).get('linkage_name') or wb.symbol_at(donor_address)
    seed_row = {'address': donor_address, 'symbol': linkage, 'source_path': str(donor_src),
                'config': donor_config}
    out = OUT / ('%x' % address) / ('reseed_' + Path(donor_dir).name)
    out.mkdir(parents=True, exist_ok=True)
    result = siblings.clone_one(target_fn, seed_row, out)
    source, config, _ = shuffle.load_build_py(recipient_build)
    before = score(shuffle.Target(source, config, address), source.read_text(encoding='utf-8'),
                   _work(out)) if source.exists() else None
    report = {'donor': str(donor_dir), 'recipient': str(recipient_dir), 'address': hex(address),
              'before': before, 'after': None if result.get('error') else result['diff'],
              'error': (result.get('error') or '')[:300] or None}
    if not result.get('error'):
        name = result['candidate'].name
        (out / name).write_text(result['text'], encoding='utf-8')
        cfg = result['config']
        build_text = siblings.BUILD_PY.format(
            name=target_fn['name'], seed_name=result['seed_name'], seed=result['seed'],
            source=name, compiler=siblings.rel_compiler(cfg['compiler']), opt=cfg.get('opt', '-O3'),
            flags=list(cfg.get('flags') or []), defsyms=list(cfg.get('defsyms') or []),
            gp=cfg.get('gp'), rodata=cfg.get('rodata'), sdata=cfg.get('sdata'),
            data=cfg.get('data'), address=hex(address))
        build_text = re.sub(r'HERE\.parents\[\d+\]', 'HERE.parents[%d]' % (
            len(out.resolve().relative_to(DECOMP).parts) - 1), build_text)
        (out / 'build.py').write_text(build_text, encoding='utf-8')
        report['draft'] = str(out / 'build.py')
    (out / 'report.json').write_text(json.dumps(report, indent=1), encoding='utf-8')
    if not quiet:
        print('  %s reseeded from %s: port %s -> %s%s' % (
            hex(address), Path(donor_dir).name, before,
            report['after'] if report['after'] is not None else 'error ' + (report['error'] or '')[:80],
            '  EXACT ' + report['draft'] if report['after'] == 0 else ''), flush=True)
    return report


def _work(out):
    work = out / 'work'
    work.mkdir(parents=True, exist_ok=True)
    return work


def donors_and_recipients(only_donor=None, only_target=None):
    rows = json.loads(PORT_JSON.read_text(encoding='utf-8'))
    by_seed = {}
    for row in rows:
        by_seed.setdefault(row['seed'], []).append(row)
    taken = claimed()
    ready = (DECOMP / 'build' / 'inline_miner' / 'READY.md')
    queued = set(int(m, 16) for m in re.findall(r'^## (0x[0-9a-f]+)', ready.read_text(encoding='utf-8'), re.M)) \
        if ready.exists() else set()
    manifest = wb.manifest_by_address()
    plan = []
    for seed, members in by_seed.items():
        donors = []
        for row in members:
            directory = PORT / row['target'][2:]
            src, _ = source_of(directory) if (directory / 'build.py').exists() else (None, None)
            if src and Path(str(src) + '.bak').exists():
                address = int(row['target'], 16)
                if address in queued or address in manifest:
                    donors.append(directory)
        for row in members:
            address = int(row['target'], 16)
            if address in manifest or address in queued or address in taken:
                continue
            if row.get('error') or not (PORT / row['target'][2:] / 'build.py').exists():
                continue
            if only_target and address != only_target:
                continue
            for donor in donors:
                if only_donor and int(donor.name, 16) != only_donor:
                    continue
                plan.append((donor, PORT / row['target'][2:], row))
    return plan


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='cmd', required=True)
    sub.add_parser('list')
    run = sub.add_parser('run')
    run.add_argument('--donor')
    run.add_argument('--target')
    again = sub.add_parser('reseed')
    again.add_argument('--donor')
    again.add_argument('--target')
    pair = sub.add_parser('pair')
    pair.add_argument('donor')
    pair.add_argument('recipient')
    args = parser.parse_args()
    if args.cmd == 'pair':
        print(json.dumps(propagate(Path(args.donor), Path(args.recipient)), indent=1))
        return
    plan = donors_and_recipients(wb.parse_int(args.donor) if getattr(args, 'donor', None) else None,
                                 wb.parse_int(args.target) if getattr(args, 'target', None) else None)
    if args.cmd == 'list':
        for donor, recipient, row in plan:
            print('%s %-28s <- donor 0x%s (seed %s, port diff %s)' % (
                row['target'], row['name'][:28], donor.name, row['seed'], row.get('diff')))
        print('%d pairs' % len(plan))
        return
    results = []
    step = reseed if args.cmd == 'reseed' else propagate
    for donor, recipient, row in plan:
        try:
            results.append(step(donor, recipient))
        except Exception as exc:  # noqa: BLE001
            print('  %s <- %s: error %s' % (row['target'], donor.name, str(exc)[:120]), flush=True)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / ('%s.json' % args.cmd)).write_text(json.dumps(results, indent=1), encoding='utf-8')
    better = [r for r in results if r.get('after') is not None and r.get('before') is not None
              and r['after'] < r['before']]
    print('%d pairs, %d improved, %d exact' % (len(results), len(better),
                                               sum(1 for r in better if r['after'] == 0)))


if __name__ == '__main__':
    main()
