"""Per-source-file compiler settings: what did the other functions of this file use?

Functions compiled from one original source file (the DWARF compilation unit)
were built with one command line, so the opt level and -opt full of the
registered functions of a unit predict the settings of its unmatched ones.
set_base_color sat at 31 words with -opt full when its file is plain -O3.

  python -B tools/unitflags.py summary              units, their settings, how consistent
  python -B tools/unitflags.py show <0xADDR|name>   prediction for one function
  python -B tools/unitflags.py drafts [--max-words N] [--fix]
        ranked drafts (build/rank/rank.json) whose build.py disagrees with the
        prediction -> build/unitflags/REPORT.md; --fix writes a copy with the
        predicted settings next to each and scores it (one build at a time)
"""
import argparse
import collections
import json
import re
import sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(DECOMP / 'tools'))
import workbench as wb  # noqa: E402

OUT = DECOMP / 'build' / 'unitflags'
IGNORE = ('-Cpp_exceptions=off', '-sdatathreshold=0')


def setting(config):
    """(opt, extra flags) from a parsed command or draft config, normalised:
    -sdatathreshold, -I and repeated -O flags dropped, -opt full kept."""
    raw = list(config.get('flags') or [])
    opt = config.get('opt') or '-O3'
    flags, i = [], 0
    while i < len(raw):
        f = raw[i]
        if f in ('-sdatathreshold', '-opt', '-inline') and i + 1 < len(raw):
            if f != '-sdatathreshold':
                flags.append('%s %s' % (f, raw[i + 1]))
            i += 2
            continue
        if f in IGNORE or f.startswith(('-sdatathreshold', '-I')):
            pass
        elif re.match(r'-O[0-4s]$', f):
            opt = f
        else:
            flags.append(f)
        i += 1
    return opt, ' '.join(sorted(set(flags)))


def unit_of(address, index=None):
    item = (index or wb.inventory_index()).get(address) or {}
    for unit in item.get('compilation_units') or []:
        if unit.get('source'):
            return unit['source']
    return None


def collect():
    """{unit: Counter(setting)} and {unit: [(address, setting)]} over registered C functions."""
    index = wb.inventory_index()
    by_unit = collections.defaultdict(list)
    for entry in wb.manifest_entries():
        variant = (entry.get('variants') or [{}])[0]
        source = variant.get('source') or ''
        if not source.endswith(('.c', '.cpp')):
            continue
        address = int(entry['address'], 16)
        unit = unit_of(address, index)
        if unit:
            by_unit[unit].append((address, setting(wb.parse_command(variant.get('command') or []))))
    return by_unit


def predict(unit, by_unit, address=None):
    """(setting, share, count) for a unit, nearest registered neighbours breaking ties."""
    rows = by_unit.get(unit) or []
    if not rows:
        return None
    counts = collections.Counter(s for _, s in rows)
    top = counts.most_common()
    if len(top) > 1 and top[0][1] == top[1][1] and address is not None:
        nearest = min(rows, key=lambda r: abs(r[0] - address))
        best = nearest[1]
    else:
        best = top[0][0]
    return best, counts[best] / len(rows), len(rows)


def label(s):
    return '%s %s' % s if s[1] else s[0]


def summary():
    by_unit = collect()
    consistent = sum(1 for rows in by_unit.values() if len({s for _, s in rows}) == 1)
    print('%d units with registered C, %d with one setting' % (len(by_unit), consistent))
    total = collections.Counter(s for rows in by_unit.values() for _, s in rows)
    for s, n in total.most_common(12):
        print('  %5d  %s' % (n, label(s)))
    print('mixed units:')
    for unit, rows in sorted(by_unit.items(), key=lambda kv: -len(kv[1])):
        counts = collections.Counter(s for _, s in rows)
        if len(counts) > 1:
            print('  %-34s %s' % (unit, ', '.join('%s x%d' % (label(s), n) for s, n in counts.most_common())))


def show(token):
    fn = wb.resolve(token)
    by_unit = collect()
    unit = unit_of(fn['address'])
    p = predict(unit, by_unit, fn['address'])
    print('%s %s unit %s' % (wb.hexaddr(fn['address']), fn['name'], unit))
    if not p:
        print('  no registered C function in this unit')
        return
    print('  predicted: %s (%.0f%% of %d registered)' % (label(p[0]), 100 * p[1], p[2]))
    for a, s in sorted(by_unit[unit])[:40]:
        print('    %s %s' % (wb.hexaddr(a), label(s)))


def patch_build_py(text, s):
    """Rewrite OPT/flags of a draft build.py to setting s (returns None if not recognisable)."""
    opt, flags = s
    new = re.sub(r"(['\"])-O[0-4s]\1", repr(opt), text, count=1)
    full = '-opt' in flags.split()
    has_full = re.search(r"['\"]-opt['\"]\s*,\s*['\"]full['\"]", new)
    if has_full and not full:
        new = re.sub(r",?\s*['\"]-opt['\"]\s*,\s*['\"]full['\"]", '', new, count=1)
    elif full and not has_full:
        new, n = re.subn(r"(['\"]-sdatathreshold=0['\"])", r"\1, '-opt', 'full'", new, count=1)
        if not n:
            return None
    return new if new != text else None


def drafts(max_words, fix):
    import shuffle
    rank = json.loads((DECOMP / 'build' / 'rank' / 'rank.json').read_text(encoding='utf-8'))
    by_unit = collect()
    index = wb.inventory_index()
    rows = []
    for row in rank:
        best = row.get('best') or {}
        path = best.get('path') or ''
        if row.get('claimed') or not path.endswith('build.py') or best.get('diff') is None:
            continue
        if best['diff'] > max_words or not (DECOMP / path).exists():
            continue
        address = int(row['address'], 16)
        unit = unit_of(address, index)
        p = predict(unit, by_unit, address)
        try:
            _, config, _ = shuffle.load_build_py(DECOMP / path)
        except Exception:  # noqa: BLE001
            continue
        have = setting(config)
        if fix:
            # most registered functions build the same either way (verify), so
            # the file majority is only a hint: try the other -opt setting
            rest = [f for f in have[1].split(' -') if f and f != '-opt full' and f != 'opt full']
            if '-opt full' in have[1]:
                other = (have[0], ' '.join(('-' + f.lstrip('-')) for f in rest))
            else:
                other = (have[0], ' '.join(sorted(set(['-opt full'] + ['-' + f.lstrip('-') for f in rest]))))
            p = (other, p[1] if p and p[0] == other else 0.0, p[2] if p else 0)
        elif not p or p[1] < 0.75 or have == p[0]:
            continue
        item = {'address': row['address'], 'name': row['name'], 'words': best['diff'], 'draft': path,
                'unit': unit, 'have': label(have), 'predicted': label(p[0]),
                'share': round(p[1], 2), 'registered': p[2]}
        if fix:
            item.update(try_fix(DECOMP / path, p[0], best['diff']))
        rows.append(item)
        print('%s %-28s %3s words  %s -> %s%s' % (
            row['address'], row['name'][:28], best['diff'], item['have'], item['predicted'],
            '  now %s' % item.get('after') if 'after' in item else ''), flush=True)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'drafts.json').write_text(json.dumps(rows, indent=1), encoding='utf-8')
    lines = ['# Drafts whose compiler settings disagree with their source file (tools/unitflags.py)', '',
             'Prediction = setting of the registered C functions of the same compilation unit (75%+ agree).', '',
             '| address | name | words | unit | draft has | file uses | after fix |', '|---|---|---:|---|---|---|---:|']
    for r in sorted(rows, key=lambda r: (r.get('after', r['words']) - r['words'], r['words'])):
        lines.append('| %s | %s | %s | %s | %s | %s (%d%% of %d) | %s |' % (
            r['address'], r['name'], r['words'], r['unit'], r['have'], r['predicted'],
            100 * r['share'], r['registered'], r.get('after', '')))
    (OUT / 'REPORT.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('wrote build/unitflags/REPORT.md (%d drafts)' % len(rows))


def try_fix(build_py, s, words):
    import shuffle
    text = build_py.read_text(encoding='utf-8')
    new = patch_build_py(text, s)
    if new is None:
        return {'after': None, 'note': 'build.py not patchable'}
    out = build_py.parent / 'build_unitflags.py'
    out.write_text(new, encoding='utf-8')
    try:
        source, config, address = shuffle.load_build_py(out)
        target = shuffle.Target(source, config, address)
        value = shuffle.Evaluator(target, OUT / 'work', 1)(target.text)
        after = value[0] if value[0] < shuffle.INF else 'error'
        if after == 'error' or after >= words:
            out.unlink()                      # only keep a copy that is closer
            return {'after': after}
        return {'after': after, 'fixed': str(out)}
    except Exception as exc:  # noqa: BLE001
        return {'after': 'error', 'note': str(exc)[:120]}


def other_config(command, want_full):
    config = wb.parse_command(command)
    flags = [f for f in config['flags']]
    if want_full and '-opt' not in flags:
        flags += ['-opt', 'full']
    if not want_full:
        out, i = [], 0
        while i < len(flags):
            if flags[i] == '-opt' and i + 1 < len(flags):
                i += 2
                continue
            out.append(flags[i])
            i += 1
        flags = out
    config['flags'] = flags
    return config


def verify(sample):
    """Rebuild registered functions of mixed units with the unit's other setting:
    if they still match, the opt level never mattered for them."""
    by_unit = collect()
    entries = {int(e['address'], 16): e for e in wb.manifest_entries()}
    picks = []
    for unit, rows in by_unit.items():
        counts = collections.Counter(s for _, s in rows)
        if len(counts) < 2:
            continue
        major = counts.most_common(1)[0][0]
        picks += [(unit, a, s, major) for a, s in rows if s != major and s[0] == major[0]]
    picks.sort(key=lambda r: r[1])
    step = max(1, len(picks) // sample)
    same = 0
    rows = []
    for unit, a, s, major in picks[::step][:sample]:
        entry = entries[a]
        variant = entry['variants'][0]
        config = other_config(variant['command'], '-opt full' in major[1])
        fn = wb.describe(wb.inventory_index()[a])
        fn['symbol'] = entry.get('symbol') or fn['symbol']
        source = (DECOMP / 'config' / variant['source']).resolve()
        result = wb.build_score(source, fn, config, work=OUT / 'verify')
        ok = result.get('ok')
        same += bool(ok)
        rows.append((wb.hexaddr(a), unit, label(s), label(major), 'error' if result.get('error') else result['diff']))
        print('%s %-24s %s -> %s: %s' % rows[-1], flush=True)
    print('%d of %d still match with the unit majority setting' % (same, len(rows)))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='cmd', required=True)
    sub.add_parser('summary')
    v = sub.add_parser('verify')
    v.add_argument('--sample', type=int, default=30)
    s = sub.add_parser('show')
    s.add_argument('token')
    d = sub.add_parser('drafts')
    d.add_argument('--max-words', type=int, default=80)
    d.add_argument('--fix', action='store_true')
    args = parser.parse_args()
    if args.cmd == 'summary':
        summary()
    elif args.cmd == 'verify':
        verify(args.sample)
    elif args.cmd == 'show':
        show(args.token)
    else:
        drafts(args.max_words, args.fix)


if __name__ == '__main__':
    main()
