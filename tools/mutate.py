"""Parallel source-shape search for a near-miss function.

Every lever is a semantics-preserving (or deliberately polarity-flipped)
rewrite that has closed a real function in this corpus: ternary polarity,
operand commutativity, `|` versus `+`, signedness, section placement, switch
case order, declaration order, delay-slot store placement and the older
match_lab transforms.  Variants are compiled in parallel and ranked by exact
word diff.

    python decomp/tools/mutate.py --address 0x381b80 --source draft.cpp \
        --like 0x381b80 --depth 2 --jobs 8

    python decomp/tools/mutate.py --address 0x391370 --source walk.cpp \
        --like 0x391510 --compiler-sweep --apply --out walk.best.cpp

Nothing is registered.  `--apply` only writes the best source.
"""

from __future__ import annotations

import argparse
import collections
import concurrent.futures
import json
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402
import diffclass  # noqa: E402

try:
    import match_lab as lab
except Exception:  # noqa: BLE001
    lab = None

MUTATE_ROOT = wb.MUTATE
TERNARY = re.compile(
    r'(?P<cond>[A-Za-z_][^?;\n]*?)\s*\?\s*(?P<a>[^?:\n]+?)\s*:\s*(?P<b>[^?;,\n]+)')
ADD = re.compile(
    r'(?P<a>[A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)?)'
    r'\s*\+\s*'
    r'(?P<b>[A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)?)')
ARRAY = re.compile(r'(?P<base>[A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)?)'
                   r'\s*\[\s*(?P<index>[A-Za-z_]\w*|\d+)\s*\]')
DEREF = re.compile(r'\*\(\s*(?P<base>[A-Za-z_]\w*)\s*\+\s*'
                   r'(?P<index>[A-Za-z_]\w*|\d+)\s*\)')
STORE_AFTER_CALL = re.compile(
    r'^([ \t]*)([A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)?)'
    r'\s*=\s*([^;\n]+);[ \t]*$', re.MULTILINE)


def _swap_arms(match, negate='!'):
    condition = match.group('cond').strip()
    first = match.group('a').strip()
    second = match.group('b').strip()
    if negate == '!':
        condition = '!(%s)' % condition
    elif negate == 'eq0' and re.search(r'!=\s*0\s*$', condition):
        condition = re.sub(r'!=\s*0\s*$', '== 0', condition)
    elif negate == 'ne0' and re.search(r'==\s*0\s*$', condition):
        condition = re.sub(r'==\s*0\s*$', '!= 0', condition)
    return '(%s ? %s : %s)' % (condition, second, first)


def ternary_swap(source):
    return TERNARY.sub(lambda m: _swap_arms(m, '!'), source)


def ternary_eq0(source):
    return TERNARY.sub(lambda m: _swap_arms(m, 'eq0'), source)


def ternary_ne0(source):
    return TERNARY.sub(lambda m: _swap_arms(m, 'ne0'), source)


def compare_zero(source):
    if '== 0' in source:
        return source.replace('== 0', '!= 0')
    return source.replace('!= 0', '== 0')


def swap_add(source):
    def repl(match):
        return '%s + %s' % (match.group('b'), match.group('a'))
    return ADD.sub(repl, source)


def or_to_add(source):
    return re.sub(r'(?<![|=])\|(?![|=])', '+', source)


def add_to_or(source):
    return re.sub(r'(?<!\+)\+(?!\+)', '|', source)


def unsigned_to_signed(source):
    return re.sub(r'\bunsigned\b', 'signed', source)


def signed_to_unsigned(source):
    return re.sub(r'\bsigned\b', 'unsigned', source)


def uchar_to_int(source):
    return source.replace('unsigned char', 'unsigned int')


def int_to_uchar(source):
    return re.sub(r'\bunsigned int\b', 'unsigned char', source)


def section_sdata(source):
    return source.replace('section(".data")', 'section(".sdata")')


def section_data(source):
    return source.replace('section(".sdata")', 'section(".data")')


def array_to_pointer(source):
    return ARRAY.sub(lambda m: '*(%s + %s)' % (m.group('base'), m.group('index')),
                     source)


def pointer_to_array(source):
    return DEREF.sub(lambda m: '%s[%s]' % (m.group('base'), m.group('index')),
                     source)


def cast_int(source):
    return re.sub(r'\bunsigned int\b', 'int', source)


def cast_uint(source):
    return re.sub(r'(?<!unsigned )\bint\b', 'unsigned int', source)


def store_before_call(source):
    """Move a simple assignment above an immediately preceding call."""
    lines = source.split('\n')
    changed = False
    for index in range(1, len(lines)):
        call = lines[index - 1]
        assignment = lines[index]
        if ';' not in call or '=' not in assignment or '(' not in call:
            continue
        if any(token in call for token in ('return', 'if', 'for', 'while', 'switch')):
            continue
        match = STORE_AFTER_CALL.fullmatch(assignment)
        if not match:
            continue
        target = match.group(2).split('->')[-1].split('.')[-1].strip()
        if target and re.search(r'\b%s\b' % re.escape(target), call):
            continue
        indent = match.group(1)
        lines[index - 1], lines[index] = indent + '%s = %s;' % (
            match.group(2).strip(), match.group(3).strip()), call
        changed = True
    return '\n'.join(lines) if changed else source


def _matching_brace(text, start):
    depth = 0
    for index in range(start, len(text)):
        if text[index] == '{':
            depth += 1
        elif text[index] == '}':
            depth -= 1
            if depth == 0:
                return index
    return -1


def _case_groups(body):
    """Split a switch body into (label list, text) groups at brace depth 0."""
    groups = []
    depth = 0
    index = 0
    current_labels = []
    current_start = 0
    found = False
    while index < len(body):
        char = body[index]
        if char == '{':
            depth += 1
        elif char == '}':
            depth -= 1
        if depth == 0:
            match = re.match(r'case\s+([^:]+):', body[index:])
            if match:
                if found:
                    text = body[current_start:index]
                    if text.strip():
                        groups.append((current_labels, text))
                        current_labels = [match.group(1).strip()]
                    else:
                        current_labels.append(match.group(1).strip())
                else:
                    current_labels = [match.group(1).strip()]
                index += match.end()
                current_start = index
                found = True
                continue
            match = re.match(r'default\s*:', body[index:])
            if match:
                if found:
                    text = body[current_start:index]
                    if text.strip():
                        groups.append((current_labels, text))
                        current_labels = ['default']
                    else:
                        current_labels.append('default')
                else:
                    current_labels = ['default']
                index += match.end()
                current_start = index
                found = True
                continue
        index += 1
    if found:
        groups.append((current_labels, body[current_start:]))
    return groups


def _switch_orders(source, reverse=False, sort=False):
    match = re.search(r'\bswitch\s*\([^)]*\)\s*\{', source)
    if not match:
        return []
    open_brace = source.index('{', match.start())
    close_brace = _matching_brace(source, open_brace)
    if close_brace < 0:
        return []
    body = source[open_brace + 1:close_brace]
    groups = _case_groups(body)
    if len(groups) < 2:
        return []

    def key(group):
        label = group[0][0]
        try:
            return (0, int(label, 0))
        except ValueError:
            return (1, label)
    ordered = list(groups)
    if reverse:
        ordered = list(reversed(ordered))
    if sort:
        ordered = sorted(ordered, key=key)
    if ordered == groups:
        return []
    def render(group):
        labels, text = group
        prefix = ''.join(('default:\n' if label == 'default'
                          else 'case %s:\n' % label) for label in labels)
        return prefix + text
    rebuilt = ''.join(render(group) for group in ordered)
    return [source[:open_brace + 1] + rebuilt + source[close_brace:]]


def case_order_reverse(source):
    return _switch_orders(source, reverse=True)


def case_order_sorted(source):
    return _switch_orders(source, sort=True)


DECL = re.compile(r'^(?P<indent>[ \t]+)(?P<type>(?:(?:unsigned|signed)\s+)?'
                  r'(?:char|short|int|long|float|double|bool|void|[A-Za-z_]\w*)'
                  r'(?:\s*\*)?)\s+(?P<name>[A-Za-z_]\w*)\s*;\s*$', re.MULTILINE)


def _decl_runs(source):
    """Yield (start, end, [lines]) for contiguous top-level declaration runs."""
    lines = source.split('\n')
    runs = []
    index = 0
    while index < len(lines):
        match = DECL.fullmatch(lines[index])
        if not match:
            index += 1
            continue
        start = index
        declarations = []
        while index < len(lines):
            match = DECL.fullmatch(lines[index])
            if not match:
                break
            declarations.append(lines[index])
            index += 1
        if len(declarations) >= 2:
            runs.append((start, index, declarations))
    return lines, runs


def decl_order_reverse(source):
    lines, runs = _decl_runs(source)
    if not runs:
        return []
    for start, end, declarations in reversed(runs):
        lines[start:end] = list(reversed(declarations))
    return ['\n'.join(lines)]


def decl_order_sorted(source):
    lines, runs = _decl_runs(source)
    if not runs:
        return []
    for start, end, declarations in reversed(runs):
        lines[start:end] = sorted(declarations, key=lambda line: line.split()[-1])
    return ['\n'.join(lines)]


LEVERS = collections.OrderedDict([
    ('ternary-swap', ternary_swap),
    ('ternary-eq0', ternary_eq0),
    ('ternary-ne0', ternary_ne0),
    ('compare-zero', compare_zero),
    ('swap-add', swap_add),
    ('or-to-add', or_to_add),
    ('add-to-or', add_to_or),
    ('unsigned-to-signed', unsigned_to_signed),
    ('signed-to-unsigned', signed_to_unsigned),
    ('uchar-to-int', uchar_to_int),
    ('int-to-uchar', int_to_uchar),
    ('section-sdata', section_sdata),
    ('section-data', section_data),
    ('array-to-pointer', array_to_pointer),
    ('pointer-to-array', pointer_to_array),
    ('cast-int', cast_int),
    ('cast-uint', cast_uint),
    ('store-before-call', store_before_call),
    ('case-order-reverse', case_order_reverse),
    ('case-order-sorted', case_order_sorted),
    ('decl-order-reverse', decl_order_reverse),
    ('decl-order-sorted', decl_order_sorted),
])

if lab is not None:
    for name in ('or-to-add', 'add-to-or', 'uchar-to-int', 'int-to-uchar',
                 'unsigned-to-signed', 'swap-add', 'const-or-merge',
                 'float-literals', 'stack-arrays', 'long-to-int',
                 'addr-symbols-gp'):
        function = dict(lab.TRANSFORMS).get(name)
        if function is not None and name not in LEVERS:
            LEVERS[name] = function
    if 'const-or-merge' not in LEVERS:
        LEVERS['const-or-merge'] = lab.transform_const_or_merge
    if 'float-literals' not in LEVERS:
        LEVERS['float-literals'] = lab.transform_float_suffix
    if 'stack-arrays' not in LEVERS:
        LEVERS['stack-arrays'] = lab.transform_stack_arrays
    if 'long-to-int' not in LEVERS:
        LEVERS['long-to-int'] = lab.transform_long_locals


def apply_lever(name, source):
    function = LEVERS[name]
    try:
        result = function(source)
    except Exception:  # noqa: BLE001 - malformed variant
        return []
    if result is None:
        return []
    if isinstance(result, tuple):
        result = result[0]
    if isinstance(result, str):
        result = [result]
    return [text for text in result if text != source]


def variants(source, *, depth=2, max_variants=160, levers=()):
    selected = [name for name in LEVERS if not levers or name in levers]
    seen = {wb.sha256_text(source): ('baseline', source)}
    frontier = [('baseline', source)]
    for _ in range(depth):
        next_frontier = []
        for label, text in frontier:
            for name in selected:
                for variant in apply_lever(name, text):
                    digest = wb.sha256_text(variant)
                    if digest in seen:
                        continue
                    new_label = name if label == 'baseline' else label + '+' + name
                    seen[digest] = (new_label, variant)
                    next_frontier.append((new_label, variant))
                    if len(seen) >= max_variants:
                        return list(seen.values())
        frontier = next_frontier
    return list(seen.values())


def json_row(row):
    result = {}
    for key, value in row.items():
        if key in ('text', 'actual', 'expected'):
            continue
        if key == 'mismatches':
            result[key] = value[:20]
        elif isinstance(value, Path):
            result[key] = str(value)
        else:
            result[key] = value
    return result


def build_variant(job):
    label, text, function, config, work = job
    work.mkdir(parents=True, exist_ok=True)
    source = work / 'variant.cpp'
    source.write_text(text, encoding='utf-8')
    result = wb.build_score(source, function, config, work=work)
    return {'label': label, 'source': str(source), 'text': text, **result}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--address', required=True)
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--like', help='copy build config from this manifest address')
    parser.add_argument('--symbol')
    parser.add_argument('--size', type=lambda value: int(value, 0))
    parser.add_argument('--opt')
    parser.add_argument('--compiler', type=Path)
    parser.add_argument('--flag', action='append', default=[])
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--gp')
    parser.add_argument('--rodata')
    parser.add_argument('--sdata')
    parser.add_argument('--lever', action='append', default=[],
                        help='restrict to these levers (repeatable)')
    parser.add_argument('--depth', type=int, default=2)
    parser.add_argument('--max-variants', type=int, default=160)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--top', type=int, default=15)
    parser.add_argument('--compiler-sweep', action='store_true',
                        help='also try the other MWCC builds on the baseline source')
    parser.add_argument('--opt-sweep', action='store_true',
                        help='also try -O2 and -O4 on the baseline source')
    parser.add_argument('--apply', action='store_true')
    parser.add_argument('--in-place', action='store_true')
    parser.add_argument('--out', type=Path)
    parser.add_argument('--json', action='store_true')
    args = parser.parse_args(argv)

    address = int(args.address, 0)
    function = wb.resolve(address, quiet=True)
    if args.size:
        function['size'] = args.size
    if args.symbol:
        function['symbol'] = args.symbol

    config = wb.default_config(args.like) if args.like else wb.default_config()
    config['opt'] = args.opt or config.get('opt', '-O3')
    if args.compiler:
        config['compiler'] = args.compiler
    if args.flag:
        config['flags'] = list(args.flag)
    if args.defsym:
        config['defsyms'] = list(dict.fromkeys(
            list(config.get('defsyms') or ()) + list(args.defsym)))
    config['gp'] = args.gp or config.get('gp')
    config['rodata'] = args.rodata or config.get('rodata')
    config['sdata'] = args.sdata or config.get('sdata')

    if not args.source.exists():
        raise SystemExit('source missing: %s' % args.source)
    base = args.source.read_text(encoding='utf-8')
    selected = variants(base, depth=args.depth,
                        max_variants=args.max_variants, levers=args.lever)
    # config-only variants on the untouched source
    extra = []
    if args.compiler_sweep:
        for name, compiler in (('3.0', wb.BUILD / 'toolchains' / '3.0-011126' / 'mwccps2.exe'),
                               ('2.4', wb.BUILD / 'toolchains' / '2.4-001213' / 'mwccps2.exe'),
                               ('3.0.1b119', wb.BUILD / 'toolchains' / '3.0.1b119-040914' / 'mwccps2.exe')):
            changed = dict(config)
            changed['compiler'] = compiler
            extra.append(('compiler-' + name, base, changed, True))
    if args.opt_sweep:
        for opt in ('-O2', '-O4'):
            changed = dict(config)
            changed['opt'] = opt
            extra.append(('opt-' + opt, base, changed, True))

    root = MUTATE_ROOT / ('%x' % address)
    jobs = []
    for index, (label, text) in enumerate(selected):
        work = root / ('%03d_%s' % (index, wb.safe_name(label, 'v')))
        jobs.append((label, text, function, config, work))
    for label, text, changed, _ in extra:
        work = root / wb.safe_name(label, 'v')
        jobs.append((label, text, function, changed, work))

    results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        futures = [pool.submit(build_variant, job) for job in jobs]
        for future in concurrent.futures.as_completed(futures):
            results.append(future.result())
    def rank(row):
        candidate = row.get('candidate_size') or 0
        plausible = 0 if 0.5 * row['size'] <= candidate <= 2 * row['size'] else 1
        return (plausible, row['diff'], abs(candidate - row['size']))
    results.sort(key=rank)
    best = results[0] if results else None

    root.mkdir(parents=True, exist_ok=True)
    (root / 'results.json').write_text(
        json.dumps([json_row(row) for row in results], indent=1) + '\n', encoding='utf-8')
    if best:
        (root / 'best.cpp').write_text(best['text'], encoding='utf-8')
        (root / 'best.txt').write_text(
            '%s\n%s\n%s\n' % (wb.score_text(best), best['label'], best['source']),
            encoding='utf-8')

    if args.json:
        print(json.dumps([json_row(row) for row in results[:args.top]], indent=1))
    else:
        rows = []
        for index, row in enumerate(results[:args.top], 1):
            rows.append([index, row['diff'], row.get('candidate_size', '-'),
                         row['label']])
        print('variants %d / built %d / best diff %s' % (
            len(selected) + len(extra), len(results),
            best['diff'] if best else '-'))
        print(wb.table(['#', 'diff', 'size', 'levers'], rows))
        if best:
            print()
            print('best:', best['source'], '->', best['label'])
            if not best.get('error') and best['diff'] <= 40:
                summary = diffclass.compare_code(best['expected'], best['actual'],
                                                 address, limit=30)
                print(diffclass.format_summary(summary, max_rows=16))
    if args.apply and best and not best.get('error'):
        target = args.out
        if args.in_place:
            target = args.source
        if target:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(best['text'], encoding='utf-8')
            print('wrote', target)
    return 0 if best and best.get('ok') else 1


if __name__ == '__main__':
    raise SystemExit(main())
