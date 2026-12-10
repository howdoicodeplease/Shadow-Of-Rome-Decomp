"""Search local declaration order (and loop-variable hoisting) for an exact match.

Many remaining near misses are pure register-allocation differences: retail
keeps the loop counter in a1 and the table base in a2, while the local build
swaps them.  The fix is usually a different declaration order, e.g.

    unsigned char i;
    int count = g_count;
    unsigned char* p = g_table;

This tool extracts the top-level local declarations from one function body,
tries every permutation of them, optionally hoists `for (TYPE i = ...)`
declarations to function scope, and reports the word diff for each variant.

It never edits the manifest.  With --apply it writes the winning source back to
--source (or --output-source) so it can be registered afterwards.

    python decomp/tools/decl_scan.py --address 0x201f50 \
        --source decomp/build/tco-test/batch51/idx_int_mask.cpp \
        --symbol Check_Round_Item_Num__Fv \
        --defsym g_count=0x4ff878 --defsym g_table=0x4ff610

    python decomp/tools/decl_scan.py ... --hoist-for --jobs 8 --apply
"""

import argparse
import concurrent.futures
import itertools
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

import match_lab as lab  # noqa: E402
import shape_lab as shapes  # noqa: E402

SHAPES = dict(shapes.TRANSFORMS)
SHAPE_NAMES = [name for name, _ in shapes.TRANSFORMS]

CONTROL = {
    'if', 'for', 'while', 'switch', 'return', 'do', 'else', 'goto', 'break',
    'continue', 'case', 'default', 'sizeof', 'delete', 'new', 'throw',
}

DECL_RE = re.compile(
    r'^\s*(?:(?:const|static|volatile|register|signed|unsigned)\s+)*'
    r'(?:(?:struct|class|union|enum)\s+\w+|[A-Za-z_]\w*(?:::\w+)*)'
    r'\s*(?:[*&]\s*)*[A-Za-z_]\w*\s*(?:\[[^\]]*\])?\s*(?:=|;|$)'
)

FOR_RE = re.compile(
    r'\bfor\s*\(\s*'
    r'((?:(?:unsigned|signed)\s+)?(?:int|char|short|long|float|double|bool))'
    r'\s+([A-Za-z_]\w*)\s*=\s*([^;]+);'
)

ADDR_CAST_RE = re.compile(
    r'\(\s*([A-Za-z_][A-Za-z0-9_\s:*]*?)\s*\*\s*\)\s*0x([0-9a-fA-F]+)\b'
)


def symbolize_source(text):
    """Replace `(TYPE *)0xADDR` with extern symbols and return the defsyms."""
    symbols = {}

    def replace(match):
        type_name = ' '.join(match.group(1).split())
        address = match.group(2).lower()
        name = 'g_addr_' + address
        symbols[address] = name
        return '(%s *)%s' % (type_name, name)

    updated = ADDR_CAST_RE.sub(replace, text)
    if not symbols:
        return text, ()
    declarations = ''.join(
        'extern unsigned char %s[];\n' % symbols[address]
        for address in sorted(symbols))
    updated = declarations + updated
    defsyms = tuple('%s=0x%s' % (symbols[address], address)
                    for address in sorted(symbols))
    return updated, defsyms


def brace_end(text, start):
    depth = 0
    for index in range(start, len(text)):
        if text[index] == '{':
            depth += 1
        elif text[index] == '}':
            depth -= 1
            if depth == 0:
                return index
    return None


def paren_end(text, start):
    depth = 0
    for index in range(start, len(text)):
        if text[index] == '(':
            depth += 1
        elif text[index] == ')':
            depth -= 1
            if depth == 0:
                return index
    return None


def function_name_from_symbol(symbol):
    return symbol.split('__', 1)[0]


def find_function_body(text, name):
    """(body_start, body_end) inside the function's outer braces."""
    best = None
    start = 0
    while True:
        index = text.find(name, start)
        if index < 0:
            break
        start = index + 1
        before = text[index - 1] if index else ''
        after_pos = index + len(name)
        after = text[after_pos] if after_pos < len(text) else ''
        if before.isalnum() or before in '_$' or after.isalnum() or after in '_$':
            continue
        paren = text.find('(', after_pos)
        if paren < 0:
            continue
        if ';' in text[after_pos:paren] or '{' in text[after_pos:paren]:
            continue
        close = paren_end(text, paren)
        if close is None:
            continue
        opening = text.find('{', close + 1)
        if opening < 0:
            continue
        closing = brace_end(text, opening)
        if closing is None:
            continue
        best = (opening + 1, closing)
    return best


def split_statements(body):
    """(start, end) for each top-level statement in the body."""
    statements = []
    start = 0
    depth = 0
    paren = 0
    bracket = 0
    index = 0
    quote = None
    escape = False
    while index < len(body):
        char = body[index]
        if quote is not None:
            if escape:
                escape = False
            elif char == '\\':
                escape = True
            elif char == quote:
                quote = None
            index += 1
            continue
        if char in '"\'':
            quote = char
        elif char == '{':
            depth += 1
        elif char == '}':
            depth = max(0, depth - 1)
        elif char == '(':
            paren += 1
        elif char == ')':
            paren = max(0, paren - 1)
        elif char == '[':
            bracket += 1
        elif char == ']':
            bracket = max(0, bracket - 1)
        elif char == ';' and depth == 0 and paren == 0 and bracket == 0:
            statements.append((start, index + 1))
            start = index + 1
        index += 1
    return statements


def is_declaration(statement):
    text = statement.strip()
    if not text or '{' in text or '}' in text:
        return False
    first = re.match(r'[A-Za-z_]\w*', text)
    if not first or first.group(0) in CONTROL:
        return False
    if not DECL_RE.match(text):
        return False
    # `foo(bar);` has no second declarator name; the regex rejects it, but a
    # call through a function pointer could look like a declaration.
    if text.endswith(')'):
        return False
    return True


def hoist_for_declarations(body):
    """Return (new_body, synthetic declarations)."""
    synthetic = []
    seen = set()

    def replace(match):
        type_name, variable, initializer = match.groups()
        if variable in seen:
            return match.group(0)
        seen.add(variable)
        synthetic.append('%s %s;' % (type_name, variable))
        return 'for (%s = %s;' % (variable, initializer)

    return FOR_RE.sub(replace, body), synthetic


def permute(items, limit):
    produced = 0
    for order in itertools.permutations(range(len(items))):
        yield order
        produced += 1
        if produced >= limit:
            return


def declaration_variants(text, name, hoist_for, cap):
    """[(source, order_label)] with declarations reordered."""
    located = find_function_body(text, name)
    if located is None:
        return []
    body_start, body_end = located
    body = text[body_start:body_end]
    hoisted = []
    if hoist_for:
        body, hoisted = hoist_for_declarations(body)
    statements = split_statements(body)
    declarations = []
    ranges = []
    for start, end in statements:
        statement = body[start:end]
        if statement.strip().startswith('static '):
            continue
        if is_declaration(statement):
            declarations.append(statement.strip())
            ranges.append((start, end))
    declarations = hoisted + declarations
    if len(declarations) > 8:
        return []
    if not declarations:
        return [(text, '')]
    first = ranges[0][0] if ranges else len(body)
    last = ranges[-1][1] if ranges else len(body)
    middle = body[first:last]
    for start, end in reversed(ranges):
        middle = middle[:start - first] + middle[end - first:]
    prefix = body[:first]
    suffix = body[last:]
    indent_match = re.search(r'(?m)^([ \t]*)', body[first:last])
    indent = indent_match.group(1) if indent_match else '    '
    variants = [(text, '')]
    seen = {text}
    for order in permute(declarations, cap):
        decl_text = '\n'.join(indent + declarations[index] for index in order)
        new_body = prefix + decl_text + '\n' + middle + suffix
        candidate = text[:body_start] + new_body + text[body_end:]
        if candidate in seen:
            continue
        seen.add(candidate)
        variants.append((candidate, '+'.join(str(index) for index in order)))
    return variants


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--address', required=True)
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--symbol', required=True)
    parser.add_argument('--function', default=None,
                        help='function name to locate (default: symbol prefix)')
    parser.add_argument('--size', type=int, required=True)
    parser.add_argument('--compiler', default='3.0b38-030307')
    parser.add_argument('--opt', default='-O3')
    parser.add_argument('--flag', action='append', default=[])
    parser.add_argument('--defsym', action='append', default=[])
    parser.add_argument('--symbolize', action='store_true',
                        help='replace (TYPE *)0xADDR literals with extern symbols')
    parser.add_argument('--gp', default=None)
    parser.add_argument('--small-data', action='store_true')
    parser.add_argument('--hoist-for', action='store_true',
                        help='move for-loop declarations to function scope')
    parser.add_argument('--shape', action='append', default=[],
                        choices=SHAPE_NAMES,
                        help='apply a shape_lab transform before permutations')
    parser.add_argument('--try-shapes', action='store_true',
                        help='try every single shape_lab transform')
    parser.add_argument('--shape-depth', type=int, default=1, choices=(1, 2),
                        help='1 for single shape transforms, 2 to include pairs')
    parser.add_argument('--max-variants', type=int, default=120)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--out', type=Path,
                        default=Path('decomp/build/decl-scan'))
    parser.add_argument('--output-source', type=Path, default=None,
                        help='where --apply writes the winner (default: --source)')
    parser.add_argument('--apply', action='store_true',
                        help='write the best exact variant back to the source')
    parser.add_argument('--show', type=int, default=5)
    args = parser.parse_args(argv)

    address = int(args.address, 16)
    source_text = args.source.read_text(encoding='utf-8')
    name = args.function or function_name_from_symbol(args.symbol)
    extra_defsyms = list(args.defsym)
    if args.symbolize:
        source_text, generated = symbolize_source(source_text)
        extra_defsyms.extend(generated)

    shaped_sources = [('base', source_text)]
    if args.shape:
        shaped = source_text
        try:
            for shape_name in args.shape:
                shaped = SHAPES[shape_name](shaped)
        except (ValueError, IndexError, KeyError, TypeError):
            shaped = None
        if shaped and shaped != source_text:
            shaped_sources.append(('+'.join(args.shape), shaped))
    if args.try_shapes:
        try:
            shaped_variants = shapes.variant_sources(source_text, args.shape_depth)
        except (ValueError, IndexError, KeyError, TypeError):
            shaped_variants = []
        for shape_label, shaped in shaped_variants:
            if shaped and shaped != source_text:
                shaped_sources.append((shape_label, shaped))

    unique_sources = []
    seen_source = set()
    for label, text in shaped_sources:
        if text in seen_source:
            continue
        seen_source.add(text)
        unique_sources.append((label, text))

    # The base draft gets the full permutation budget; shaped variants share
    # whatever remains, so --try-shapes cannot starve the declaration search.
    base_sources = [item for item in unique_sources if item[0] == 'base']
    other_sources = [item for item in unique_sources if item[0] != 'base']
    ordered_sources = base_sources + other_sources
    variants = []
    seen_variant = set()
    found_declarations = False
    remaining = args.max_variants
    has_shapes = len(ordered_sources) > 1
    base_budget = args.max_variants if not has_shapes else max(
        1, args.max_variants // 2)
    for index, (label, text) in enumerate(ordered_sources):
        if remaining <= 0:
            break
        if index == 0:
            cap = min(remaining, base_budget)
        else:
            cap = max(1, remaining // max(1, len(ordered_sources) - index))
        generated = declaration_variants(text, name, args.hoist_for, cap)
        if not generated:
            continue
        found_declarations = True
        for candidate, order in generated:
            if candidate in seen_variant:
                continue
            seen_variant.add(candidate)
            full_label = label if not order else label + '|' + order
            variants.append((full_label, candidate))
            remaining -= 1
            if remaining <= 0:
                break
    if not found_declarations:
        print('could not locate function body for %r' % name)
        return 2

    flags = args.flag or ['-Cpp_exceptions=off', '-opt', 'full']
    compiler = DECOMP / 'build' / 'toolchains' / args.compiler / 'mwccps2.exe'
    outdir = (args.out / ('%x' % address)).resolve()
    outdir.mkdir(parents=True, exist_ok=True)
    entry = {'address': '0x%x' % address, 'size': args.size,
             'symbol': args.symbol, 'unit': 'tmp.cpp'}

    def build(item):
        index, label, text = item
        variant_dir = outdir / ('v%04d' % index)
        variant_dir.mkdir(parents=True, exist_ok=True)
        source = variant_dir / 'candidate.cpp'
        source.write_text(text, encoding='utf-8')
        result = lab.compare(source, entry, variant_dir, compiler, args.opt,
                             tuple(extra_defsyms),
                             extra_flags=tuple(flags), gp=args.gp,
                             small_data=args.small_data)
        return index, label, text, result

    best = None
    exact = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = [pool.submit(build, (index, label, text))
                   for index, (label, text) in enumerate(variants)]
        for future in concurrent.futures.as_completed(futures):
            index, label, text, result = future.result()
            diff = result.get('diff', 10 ** 9)
            if result.get('error'):
                continue
            if result.get('ok'):
                exact.append((label, text, index))
            if best is None or diff < best[2].get('diff', 10 ** 9):
                best = (label, text, result)

    print('variants built: %d' % len(variants))
    if exact:
        label, text, index = exact[0]
        print('MATCH: variant %s (%d exact variant%s)' % (
            label, len(exact), '' if len(exact) == 1 else 's'))
        print('winner source:', outdir / ('v%04d' % index) / 'candidate.cpp')
        if args.apply:
            target = args.output_source or args.source
            target.write_text(text, encoding='utf-8')
            print('wrote', target)
            print('register with:')
            try:
                display = target.resolve().relative_to(DECOMP.resolve()).as_posix()
            except ValueError:
                display = str(target)
            command = ('python decomp/tools/register_function.py '
                       '--address 0x%x --size %d --symbol %s --source %s '
                       '--compiler %s --opt %s' % (
                           address, args.size, args.symbol, display,
                           args.compiler, args.opt))
            for flag in flags:
                command += ' --flag=' + flag
            for definition in extra_defsyms:
                command += ' --defsym ' + definition
            if args.gp:
                command += ' --gp ' + args.gp
            print('  ' + command)
        return 0
    if best is None:
        print('no variant compiled')
        return 1
    label, text, result = best
    print('best: order %s  diff=%s' % (label, result.get('diff')))
    actual = result.get('actual')
    expected = result.get('expected')
    if actual and expected:
        shown = 0
        for index in range(0, min(len(actual), len(expected)), 4):
            if actual[index:index + 4] == expected[index:index + 4]:
                continue
            aw = int.from_bytes(actual[index:index + 4], 'little')
            ew = int.from_bytes(expected[index:index + 4], 'little')
            print('  %#x retail %08x build %08x' % (address + index, ew, aw))
            shown += 1
            if shown >= args.show:
                break
    return 1


if __name__ == '__main__':
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, TypeError, IndexError) as error:
        print('error:', error, file=sys.stderr)
        sys.exit(2)
