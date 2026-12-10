"""Declaration-order and use-local permuter for register-numbering misses.

MWCC's allocator (measured by the Fable thread, build/fable/PATTERNS.md,
"Shared values get registers shifted by one"):
  1. compiler CSE temps are coloured first, latest first occurrence first;
  2. user locals after them, in REVERSE declaration order (the last declared
     local gets the lowest free register, also among s-registers);
  3. a 64-bit OR result left to CSE is coloured last.
So a draft whose registers are "off by one" usually needs (a) its locals
declared in another order, or (b) a value the compiler keeps as a CSE temp
turned into a user local assigned INSIDE the expression at its first use
(`p->a = (k = 0x4c); ... p->b = k;`), declared in first-use order.

This tool tries both, deterministically, one build at a time:
  orders    the function-scope declarations sorted by first use, reverse
            first use, last use, reverse last use, every rotation and
            adjacent swap, and every permutation when there are <= 5;
  use_local each literal or member read that occurs 2+ times becomes
            `T _uN;` (declared last, so it gets the lowest register) with
            `(_uN = expr)` at the first occurrence and `_uN` after; for
            literals T is int, unsigned int and unsigned long (64-bit).
Greedy: each round builds every candidate on the current best and keeps the
best that lowers the score (diff, then fine score); up to --rounds rounds.
Output in build/declorder/<addr>/ (best.cpp, build.py, log.txt).

  python -B tools/declorder.py run <build.py|draft dir> [--rounds 4] [--no-use-local]
  python -B tools/declorder.py batch [--top 40]   register-only rows of build/rank/hints.json
  python -B tools/declorder.py batch --max-words 40   every unclaimed rank.json row <= 40 words
"""
import argparse
import itertools
import json
import re
import shutil
import sys
import time
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(DECOMP / 'tools'))
import shuffle  # noqa: E402
import workbench as wb  # noqa: E402

OUT = DECOMP / 'build' / 'declorder'
LITERAL = re.compile(r'(?<![\w.])(0[xX][0-9a-fA-F]+|[1-9]\d*)(?![\w.])')
INF = shuffle.INF
ONLY_DEAD = False      # --dead-init-only: just the dead `= 0` candidates (output build/deadinit)


def region_of(text, base):
    found = shuffle.regions(text, base, include_inlines=False)
    return found[0] if found else None


def top_decls(region):
    """Leading function-scope declaration lines (depth 1) with their names."""
    decls = []
    for line in region.lines:
        if line.kind == 'blank':
            continue
        if line.kind != 'decl' or line.depth != 1:
            if decls:
                break
            if line.kind in ('brace',):
                break
            continue
        found = shuffle.decl_name(line)
        if not found:
            break
        decls.append((found[0], line))
    return decls


def uses(region, name, after):
    masked = region.masked
    return [m.start() for m in re.finditer(r'\b%s\b' % re.escape(name), masked)
            if after <= m.start() < region.body_end]


def order_variants(text, region):
    decls = top_decls(region)
    if len(decls) < 2:
        return []
    start, end = decls[0][1].start, decls[-1][1].end
    # keep any blank lines inside the block attached to the following decl
    after = end
    first = {}
    last = {}
    for name, _ in decls:
        found = uses(region, name, after)
        first[name] = found[0] if found else INF
        last[name] = found[-1] if found else INF
    lines = {name: line.text for name, line in decls}
    names = [name for name, _ in decls]
    orders = {}
    orders['first use'] = sorted(names, key=lambda n: first[n])
    orders['reverse first use'] = sorted(names, key=lambda n: -first[n])
    orders['last use'] = sorted(names, key=lambda n: last[n])
    orders['reverse last use'] = sorted(names, key=lambda n: -last[n])
    orders['reversed'] = names[::-1]
    for k in range(1, len(names)):
        orders['rotate %d' % k] = names[k:] + names[:k]
    for k in range(len(names) - 1):
        swapped = list(names)
        swapped[k], swapped[k + 1] = swapped[k + 1], swapped[k]
        orders['swap %s/%s' % (names[k], names[k + 1])] = swapped
    if len(names) <= 5:
        for perm in itertools.permutations(names):
            orders.setdefault('perm ' + ','.join(perm), list(perm))
    result = []
    seen = {tuple(names)}
    block = text[start:end]
    for label, order in orders.items():
        if tuple(order) in seen:
            continue
        seen.add(tuple(order))
        new_block = ''.join(lines[n] for n in order)
        # blank lines between decls are dropped from the reordered block
        if block.strip() == '':
            continue
        result.append(('order ' + label, text[:start] + new_block + text[end:]))
    return result


def dead_init_variants(text, region, retail=None):
    """Fable's first-appearance rule (build/fable/PATTERNS.md, level_disp_trans):
    the allocator colours locals in the order they first APPEAR, so a dead
    `= 0` at the declaration of the right locals moves them up without code.
    Candidates: each scalar local alone, and the DWARF-guided subsets (locals
    whose retail saved register comes earlier, or later, than their draft
    first-use rank).  The greedy rounds of run() combine singles."""
    decls = top_decls(region)
    if not decls:
        return []
    after = decls[-1][1].end
    plain = []
    for name, line in decls:
        found = shuffle.decl_name(line)
        if not found or found[1] or '[' in line.masked:
            continue
        plain.append((name, line))
    result = []

    def with_init(names):
        parts = []
        for name, line in plain:
            if name in names:
                semi = line.start + line.masked.rindex(';')
                parts.append((semi, semi, ' = 0'))
        return shuffle.apply_edit(text, parts)

    for name, _ in plain:
        result.append(('dead_init %s' % name, with_init({name})))
    if retail and len(plain) >= 2:
        first = {}
        for name, _ in plain:
            found = uses(region, name, after)
            first[name] = found[0] if found else INF
        sreg = {n: int(retail[n]['where'][1:]) for n, _ in plain
                if n in retail and re.match(r's[0-7]$', retail[n]['where'] or '')}
        if len(sreg) >= 2:
            by_reg = sorted(sreg, key=lambda n: sreg[n])
            by_use = sorted(sreg, key=lambda n: first[n])
            early = {n for n in sreg if by_reg.index(n) < by_use.index(n)}
            late = {n for n in sreg if by_reg.index(n) > by_use.index(n)}
            for label, chosen in (('early', early), ('late', late)):
                if chosen:
                    result.append(('dead_init dwarf-%s %s' % (label, ','.join(sorted(chosen))),
                                   with_init(chosen)))
    return result


def use_local_variants(text, region, base_counter):
    decls = top_decls(region)
    insert_at = decls[-1][1].end if decls else (text.index('\n', region.body_start) + 1)
    indent = re.match(r'\s*', decls[-1][1].text).group(0) if decls else '    '
    body_from = insert_at
    masked = region.masked
    found = {}
    for match in shuffle.MEMBER.finditer(masked, body_from, region.body_end):
        expression = text[match.start():match.end()]
        if '(' in expression or shuffle.prev_token(masked, match.start()) in ('&', '++', '--', 'sizeof'):
            continue
        tail = masked[match.end():match.end() + 3]
        if re.match(r'\s*(=(?!=)|\+\+|--|[-+*/|&^%]=)', tail):
            continue           # written here, not read
        found.setdefault(('member', re.sub(r'\s+', '', expression)), []).append(
            (match.start(), match.end(), expression))
    for match in LITERAL.finditer(masked, body_from, region.body_end):
        line_start = masked.rfind('\n', 0, match.start()) + 1
        line = masked[line_start:masked.find('\n', match.start())]
        if re.match(r'\s*case\b', line) or masked[match.start() - 1:match.start()] == '[':
            continue
        found.setdefault(('literal', match.group(1).lower()), []).append(
            (match.start(), match.end(), match.group(1)))
    result = []
    counter = base_counter
    for (kind, key), spots in found.items():
        if len(spots) < 2:
            continue
        counter += 1
        name = '_u%d' % counter
        types = ['__typeof__(%s)' % spots[0][2]] if kind == 'member' else \
            ['int', 'unsigned int', 'unsigned long']
        subsets = [('all', spots)]
        if len(spots) > 2:
            subsets.append(('first two', spots[:2]))
        for type_text in types:
            for subset_label, chosen in subsets:
                parts = [(insert_at, insert_at, '%s%s %s;\n' % (indent, type_text, name))]
                parts.append((chosen[0][0], chosen[0][1], '(%s = %s)' % (name, chosen[0][2])))
                for start, end, _ in chosen[1:]:
                    parts.append((start, end, name))
                label = 'use_local %s %s x%d (%s)' % (kind, key[:24], len(chosen), type_text)
                if subset_label != 'all':
                    label += ' ' + subset_label
                result.append((label, shuffle.apply_edit(text, parts)))
    return result, counter


def run(build_py, rounds=4, use_local=True, quiet=False, dead_init=True):
    build_py = Path(build_py)
    if build_py.is_dir():
        build_py = build_py / 'build.py'
    source, config, address = shuffle.load_build_py(build_py)
    target = shuffle.Target(source, config, address)
    base = target.function['name'].split('::')[-1]
    out = OUT / ('%x' % target.address)
    out.mkdir(parents=True, exist_ok=True)
    evaluate = shuffle.Evaluator(target, out / 'work', 1)
    text = target.text
    best = evaluate(text)
    start_score = best
    log = ['=== %s %s from %s' % (time.strftime('%Y-%m-%d %H:%M'), hex(target.address), build_py),
           'start %s' % (best,)]
    if not quiet:
        print('%s %s: start %s' % (hex(target.address), target.label, best[0]), flush=True)
    counter = 0
    trail = []
    retail = None
    if dead_init:
        try:
            import dwarfregs
            retail = dwarfregs.retail_vars(target.address)
        except Exception:  # noqa: BLE001
            retail = None
    for round_no in range(rounds):
        if best[0] == 0 or best[0] >= INF:
            break
        region = region_of(text, base)
        if region is None:
            log.append('function %s not found in source' % base)
            break
        candidates = [] if ONLY_DEAD else order_variants(text, region)
        if dead_init:
            candidates += dead_init_variants(text, region, retail)
        if use_local and not ONLY_DEAD:
            extra, counter = use_local_variants(text, region, counter)
            candidates += extra
        round_best = None
        for label, candidate in candidates:
            value = evaluate(candidate)
            if value < best and (round_best is None or value < round_best[0]):
                round_best = (value, label, candidate)
                if value[0] == 0:
                    break
        if round_best is None:
            log.append('round %d: %d candidates, no gain' % (round_no + 1, len(candidates)))
            break
        best, label, text = round_best
        trail.append(label)
        log.append('round %d: %d candidates, best %s by %s' % (round_no + 1, len(candidates), best, label))
        if not quiet:
            print('  round %d: %s  (%s)' % (round_no + 1, best[0], label), flush=True)
    report = {'address': hex(target.address), 'name': target.label, 'draft': str(build_py),
              'start': start_score[0], 'best': best[0], 'trail': trail, 'builds': evaluate.builds}
    if best < start_score:
        (out / target.source.name).write_text(text, encoding='utf-8')
        build_text = build_py.read_text(encoding='utf-8')
        build_text = re.sub(r"SOURCE\s*=\s*HERE\s*/\s*'[^']+'", "SOURCE = HERE / %r" % target.source.name,
                            build_text)
        build_text = re.sub(r'HERE\.parents\[\d+\]', 'HERE.parents[%d]' % (
            len(out.resolve().relative_to(DECOMP).parts) - 1), build_text)
        # a draft that imports headers from its own folder still needs them
        for header in build_py.parent.glob('*.h'):
            if not (out / header.name).exists():
                shutil.copy(header, out / header.name)
        (out / 'build.py').write_text(build_text, encoding='utf-8')
        report['out'] = str(out / 'build.py')
    with open(out / 'log.txt', 'a', encoding='utf-8') as handle:
        handle.write('\n'.join(log) + '\n')
    (out / 'result.json').write_text(json.dumps(report, indent=1), encoding='utf-8')
    if not quiet:
        print('  %s -> %s in %d builds%s' % (start_score[0], best[0], evaluate.builds,
                                             '  EXACT ' + report['out'] if best[0] == 0 and 'out' in report else ''), flush=True)
    return report


def batch(top):
    hints = DECOMP / 'build' / 'rank' / 'hints.json'
    rank = DECOMP / 'build' / 'rank' / 'rank.json'
    if not hints.exists():
        sys.exit('run tools/rank.py hints first')
    cache = json.loads(hints.read_text(encoding='utf-8'))
    rows = json.loads(rank.read_text(encoding='utf-8')) if rank.exists() else []
    order = {}
    for i, row in enumerate(rows):
        best = row.get('best') or {}
        if best.get('path'):
            order[best['path']] = (i, row)
    todo = [(order.get(path, (10 ** 6, None))[0], path, info) for path, info in cache.items()
            if info.get('labels') == ['regs'] and info.get('diff')]
    todo.sort()
    results = []
    for _, path, info in todo[:top]:
        row = order.get(path, (0, {}))[1] or {}
        if row.get('claimed'):
            continue
        try:
            results.append(run(DECOMP / path, quiet=False))
        except Exception as exc:  # noqa: BLE001
            print('  %s: error %s' % (path, str(exc)[:120]), flush=True)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'batch.json').write_text(json.dumps(results, indent=1), encoding='utf-8')
    better = [r for r in results if r['best'] < r['start']]
    print('%d drafts, %d closer, %d exact' % (len(results), len(better),
                                             sum(1 for r in better if r['best'] == 0)))


def batch_words(max_words, fresh_hours=2.0):
    """Every unclaimed rank.json row at or under max_words, one build at a time."""
    rows = json.loads((DECOMP / 'build' / 'rank' / 'rank.json').read_text(encoding='utf-8'))
    results = []
    for row in rows:
        best = row.get('best') or {}
        path = best.get('path') or ''
        if row.get('claimed') or best.get('diff') is None or best['diff'] > max_words:
            continue
        if not path.endswith('build.py') or not (DECOMP / path).exists():
            continue
        folder = (DECOMP / path).parent
        newest = max((f.stat().st_mtime for f in folder.iterdir()
                      if f.is_file() and f.suffix in ('.cpp', '.c', '.h', '.log')), default=0)
        if time.time() - newest < fresh_hours * 3600:
            print('  skip %s (edited in the last %.0f h)' % (path, fresh_hours), flush=True)
            continue
        done = OUT / row['address'][2:] / 'result.json'
        if done.exists():
            try:
                if Path(json.loads(done.read_text(encoding='utf-8'))['draft']) == DECOMP / path:
                    continue
            except (ValueError, KeyError):
                pass
        try:
            results.append(run(DECOMP / path))
        except Exception as exc:  # noqa: BLE001
            print('  %s: error %s' % (path, str(exc)[:120]), flush=True)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'batch_words.json').write_text(json.dumps(results, indent=1), encoding='utf-8')
    better = [r for r in results if r['best'] < r['start']]
    print('%d drafts, %d closer, %d exact' % (len(results), len(better),
                                             sum(1 for r in better if r['best'] == 0)))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('draft')
    r.add_argument('--rounds', type=int, default=4)
    r.add_argument('--no-use-local', action='store_true')
    r.add_argument('--dead-init-only', action='store_true')
    b = sub.add_parser('batch')
    b.add_argument('--top', type=int, default=40)
    b.add_argument('--dead-init-only', action='store_true',
                   help='only dead `= 0` initialisers (Fable first-appearance rule); output build/deadinit')
    b.add_argument('--max-words', type=int,
                   help='instead: every unclaimed build/rank/rank.json row at or under N words')
    args = parser.parse_args()
    if getattr(args, 'dead_init_only', False):
        global ONLY_DEAD, OUT
        ONLY_DEAD = True
        OUT = DECOMP / 'build' / 'deadinit'
    if args.cmd == 'run':
        run(args.draft, args.rounds, not args.no_use_local)
    elif args.max_words is not None:
        batch_words(args.max_words)
    else:
        batch(args.top)


if __name__ == '__main__':
    main()
