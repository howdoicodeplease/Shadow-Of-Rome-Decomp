"""Turn a Ghidra decompilation of a call-containing function into a compilable TU.

The existing draft stage deliberately rejects functions that call other
functions, because the callee bodies are not part of the translation unit.  The
retail linker resolved every `jal` to an absolute address, so `--defsym` against
the DWARF symbol table reproduces those encodings exactly; the only missing
piece is a declaration at each call site.

This tool:

  1. reads a `BatchDecompile.java` dump (`@@ADDR ... @@C ...`),
  2. builds the source with the same sanitising pipeline the leaf drafts use,
  3. replaces every `FUN_xxxxxxxx(...)` call with a declared extern whose name
     is the retail linkage name (or `ext_<addr>` when unnamed),
  4. infers each prototype from the callee's DWARF signature, falling back to
     arity-based `int` parameters,
  5. writes the draft plus a `.defsyms` file for `build_function.py`.

    python decomp/tools/call_draft.py --decompiled decomp/build/call-pipeline/drafts.txt
    python decomp/tools/call_draft.py --decompiled ... --try --jobs 8

`--try` compiles every draft across the local toolchain matrix and reports the
word diff, so the output is immediately ranked rather than merely compilable.
"""

import argparse
import concurrent.futures
import json
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

import ghidra_pipeline as g  # noqa: E402
import match_lab as lab  # noqa: E402

SYMBOLS = DECOMP / 'build' / 'retail-symbols.json'
CALL_RE = re.compile(r'\bFUN_([0-9a-fA-F]{8})\b')
UNSUPPORTED = ('&gp0x', 'switch', 'caseD_', '(code *)')
KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'do', 'case',
            'else', 'break', 'continue', 'goto'}


def load_symbols():
    payload = json.loads(SYMBOLS.read_text(encoding='utf-8'))
    by_address = {int(k, 16): v for k, v in payload['by_address'].items()}
    return by_address


NULL_ARG = re.compile(r'^\(\s*(?:void\s*\*|int)\s*\)\s*(?:0x0+|0)$')


def is_null_constant(text):
    return bool(NULL_ARG.match(text.strip()))


def split_args(text, start):
    """Split the argument list of a call whose '(' is just before `start`."""
    depth = 0
    args = []
    current = []
    for i in range(start, len(text)):
        ch = text[i]
        if ch in '([':
            depth += 1
        elif ch in ')]':
            if depth == 0:
                break
            depth -= 1
        elif ch == ',' and depth == 0:
            args.append(''.join(current).strip())
            current = []
            continue
        current.append(ch)
    tail = ''.join(current).strip()
    if tail or args:
        args.append(tail)
    return args, i


def call_sites(body):
    """Yield (address, args) for each FUN_ call in the body."""
    for match in CALL_RE.finditer(body):
        open_index = body.find('(', match.end())
        if open_index < 0:
            continue
        args, _ = split_args(body, open_index + 1)
        yield int(match.group(1), 16), args


def _param_type(spelling):
    spelling = spelling.strip()
    if '[' in spelling or '*' in spelling:
        return 'void*'      # pointer or array parameter
    if 'float' in spelling:
        return 'float'
    if 'double' in spelling:
        return 'double'
    return 'int'


def callee_prototype(address, functions, data, arity, hints=None):
    entry = functions.get(address)
    if entry is not None:
        try:
            sig = g.signature(entry, data)
        except Exception:  # noqa: BLE001
            sig = None
        if sig:
            types = []
            if sig['class']:
                types.append('void*')
            types.extend(_param_type(p.rsplit(' ', 1)[0]) for p in sig['params'])
            if len(types) == arity:
                if hints:
                    for index in range(min(len(types), len(hints))):
                        if hints[index]:
                            types[index] = 'void*'
                ret = sig['return']
                if 'float' in ret:
                    ret = 'float'
                elif 'double' in ret:
                    ret = 'double'
                elif '*' in ret:
                    ret = 'void*'
                elif ret == 'void' or ret.strip() == 'void':
                    ret = 'void'
                else:
                    ret = 'int'
                return ret, types
    return 'int', ['int'] * arity


KNOWN_WORDS = {
    'void', 'char', 'short', 'int', 'long', 'float', 'double', 'unsigned',
    'signed', 'bool', 'const', 'class', 'struct', 'extern', 'return',
}


def declare_unknown_types(source):
    """Forward-declare aggregate names used in the signature that Ghidra left
    undeclared (for example `PAD_DATA*`)."""
    match = re.search(r'^[^\n#]*\b\w+\s*\([^;]*\)\s*$', source, re.M)
    if not match:
        return source
    declared = set(re.findall(r'\b(?:class|struct)\s+([A-Za-z_]\w*)', source))
    declared |= set(re.findall(r'typedef\s+[^;]*?\b([A-Za-z_]\w*)\s*;', source))
    names = set()
    for token in re.findall(r'([A-Za-z_]\w*)\s*\*', source):
        if token in KNOWN_WORDS or token in declared:
            continue
        if token.isupper() or '_' in token or token[0].isupper():
            names.add(token)
    if not names:
        return source
    lines = ['typedef struct %s %s;' % (name, name) for name in sorted(names)]
    head = source.split('\n')
    index = 0
    forward = re.compile(r'^(?:class|struct)\s+[A-Za-z_]\w*\s*;$')
    for i, line in enumerate(head):
        stripped = line.strip()
        if stripped.startswith(('#', 'extern ')) or forward.match(stripped):
            index = i + 1
        else:
            break
    return '\n'.join(head[:index] + lines + head[index:])


def matching_paren(text, open_index):
    depth = 0
    for index in range(open_index, len(text)):
        if text[index] == '(':
            depth += 1
        elif text[index] == ')':
            depth -= 1
            if depth == 0:
                return index
    return -1


def pointer_call_type(arguments, pointer_names=()):
    kinds = []
    for argument in arguments:
        stripped = argument.strip()
        if stripped.strip('()') in pointer_names:
            kinds.append('void*')
        elif re.search(r'\bdouble\b', argument):
            kinds.append('double')
        elif re.search(r'\bfloat\b', argument) or re.search(r'\d\.\d', argument):
            kinds.append('float')
        elif (re.search(r'\(\s*(?:void|int|char|short|long|unsigned)\s*\*+\s*\)', argument)
              or argument.strip().startswith('&')):
            kinds.append('void*')
        else:
            kinds.append('int')
    return 'int (*)(%s)' % (', '.join(kinds) if kinds else 'void')


INDIRECT_PATTERNS = (
    re.compile(r'\(\*\*\s*\(\s*(?:void|int)\s*\*\*\s*\)\s*\('),
    re.compile(r'\(\*\s*\(\s*(?:void|int)\s*\*\s*\)\s*\('),
    re.compile(r'\(\*\s*([A-Za-z_]\w*)\s*\)\s*\('),
)


def rewrite_indirect_calls(source):
    """Turn Ghidra's `(**(code **)(p))(a,b)` into a typed function-pointer call.

    Ghidra types indirect calls through its `code` pseudo-type, which becomes
    `void` in the draft and cannot be called.  A concrete function-pointer type
    with the call's own arity reproduces the same `lw t9`/`jalr t9` sequence.
    """
    pointer_names = set(re.findall(r'\*\s*([A-Za-z_]\w*)\s*[;=]', source))
    pointer_names.add('self')
    for _ in range(4):
        changed = False
        position = 0
        output = []
        while position < len(source):
            best = None
            for pattern in INDIRECT_PATTERNS:
                match = pattern.search(source, position)
                if match and (best is None or match.start() < best[0].start()):
                    best = (match, pattern)
            if best is None:
                output.append(source[position:])
                break
            match, pattern = best
            # Locate the argument list: after the closing paren of the callee.
            if pattern is INDIRECT_PATTERNS[2]:
                callee_end = match.end() - 1
                call_open = callee_end
                target = match.group(1)
            else:
                inner_open = match.end() - 1
                inner_close = matching_paren(source, inner_open)
                if inner_close < 0:
                    output.append(source[position:match.end()])
                    position = match.end()
                    continue
                inner = source[inner_open + 1:inner_close]
                callee_end = inner_close + 1
                if callee_end >= len(source) or source[callee_end] != ')':
                    output.append(source[position:match.end()])
                    position = match.end()
                    continue
                call_open = callee_end + 1
                if pattern is INDIRECT_PATTERNS[0]:
                    target = '*(void **)(%s)' % inner
                else:
                    target = '(%s)' % inner
            while call_open < len(source) and source[call_open] in ' \t\r\n':
                call_open += 1
            if call_open >= len(source) or source[call_open] != '(':
                output.append(source[position:match.end()])
                position = match.end()
                continue
            call_close = matching_paren(source, call_open)
            if call_close < 0:
                output.append(source[position:match.end()])
                position = match.end()
                continue
            arguments, _ = split_args(source, call_open + 1)
            kind = pointer_call_type(arguments, pointer_names)
            output.append(source[position:match.start()])
            output.append('((%s)%s)' % (kind, target))
            position = callee_end + 1
            changed = True
        source = ''.join(output)
        if not changed:
            break
    return source


GHIDRA_SYMBOLS = DECOMP / 'build' / 'ghidra-symbols.tsv'
SYMBOL_CACHE = {}


def load_ghidra_symbols():
    if 'map' in SYMBOL_CACHE:
        return SYMBOL_CACHE['map']
    mapping = {}
    try:
        for line in GHIDRA_SYMBOLS.read_text(encoding='utf-8', errors='replace').splitlines():
            parts = line.split('\t')
            if len(parts) >= 3 and parts[2] == 'Function':
                try:
                    mapping[parts[0]] = int(parts[1], 16)
                except ValueError:
                    continue
    except OSError:
        pass
    SYMBOL_CACHE['map'] = mapping
    return mapping


CALL_NAME = re.compile(r'\b([A-Za-z_]\w*)\s*\(')
DECLARED = re.compile(r'extern\s+"C"\s+[^;]*?\b([A-Za-z_]\w*)\s*\(')
LOCAL_NAME = re.compile(
    r'\b(?:unsigned\s+|signed\s+)?(?:int|short|char|long|float|double|void)\s*\*?\s*'
    r'([A-Za-z_]\w*)\s*[;=]')


def declare_known_symbols(source, symbols):
    """Declare and resolve calls Ghidra named but DWARF does not describe.

    PS2 SDK routines appear in the decompiled body under their real names
    (`TerminateThread`, `SignalSema`).  Their addresses live only in the Ghidra
    symbol table, so the draft gets an `extern "C"` declaration and the caller
    gets a `--defsym` for the address.
    """
    declared = set(DECLARED.findall(source))
    locals_ = set(LOCAL_NAME.findall(source))
    sites = {}
    for match in CALL_NAME.finditer(source):
        name = match.group(1)
        if name in declared or name in locals_ or name in KEYWORDS:
            continue
        if match.start() > 0 and source[match.start() - 1] in ':.>':
            continue
        prefix = source[source.rfind('\n', 0, match.start()) + 1:match.start()]
        if re.match(r'^\s*(?:(?:unsigned|signed)\s+)?'
                    r'(?:void|int|char|short|long|float|double)\s*\**\s*$', prefix):
            continue
        if name.startswith(('retail_', 'ext_')):
            continue
        open_index = source.find('(', match.end() - 1)
        if open_index < 0:
            continue
        args, close = split_args(source, open_index + 1)
        sites.setdefault(name, []).append((open_index, close, args))
    unknown = {name: calls for name, calls in sites.items() if name in symbols}
    if not unknown:
        return source, ()

    def slot_kind(argument):
        if is_null_constant(argument):
            return 'int'
        if re.search(r'\bfloat\b', argument) or re.search(r'\d\.\d', argument):
            return 'float'
        if (re.search(r'\(\s*(?:void|int|char|short|long|unsigned)\s*\*+\s*\)', argument)
                or argument.strip().startswith('&')):
            return 'void*'
        return 'int'

    declarations = []
    defsyms = []
    for name, calls in sorted(unknown.items()):
        arity = max(len(call[2]) for call in calls)
        kinds = []
        for index in range(arity):
            seen = {slot_kind(call[2][index]) for call in calls if index < len(call[2])}
            if 'void*' in seen:
                kinds.append('void*')
            elif 'float' in seen:
                kinds.append('float')
            else:
                kinds.append('int')
        declarations.append('extern "C" int %s(%s);'
                            % (name, ', '.join(kinds) if kinds else 'void'))
        defsyms.append('%s=0x%x' % (name, symbols[name]))

    def rewrite(match):
        name = match.group(1)
        if name not in unknown:
            return match.group(0)
        open_index = source.find('(', match.end() - 1)
        if open_index < 0:
            return match.group(0)
        args, close = split_args(source, open_index + 1)
        # Determine the shared prototype for this name.
        arity = max(len(call[2]) for call in unknown[name])
        kinds = []
        for index in range(arity):
            seen = {slot_kind(call[2][index]) for call in unknown[name]
                    if index < len(call[2])}
            kinds.append('void*' if 'void*' in seen else
                         ('float' if 'float' in seen else 'int'))
        cast = []
        for index, argument in enumerate(args):
            kind = kinds[index] if index < len(kinds) else 'int'
            null = is_null_constant(argument)
            if kind == 'void*':
                cast.append('(void*)0' if null else '(void*)(%s)' % argument)
            elif kind == 'float':
                cast.append('0.0f' if null else '(%s)' % argument)
            else:
                cast.append('0' if null else '(int)(%s)' % argument)
        for _ in range(len(cast), len(kinds)):
            cast.append('0')
        return '%s(%s)' % (name, ', '.join(cast))

    # Rewrite every call, preserving surrounding text.
    output = []
    cursor = 0
    for match in list(CALL_NAME.finditer(source)):
        if match.start() < cursor or match.group(1) not in unknown:
            continue
        open_index = source.find('(', match.end() - 1)
        if open_index < 0:
            continue
        _, close = split_args(source, open_index + 1)
        output.append(source[cursor:match.start()])
        output.append(rewrite(match))
        cursor = close + 1
    output.append(source[cursor:])
    source = ''.join(output)
    head = source.split('\n')
    index = 0
    for i, line in enumerate(head):
        if line.startswith('extern "C"'):
            index = i + 1
        else:
            break
    source = '\n'.join(head[:index] + declarations + [''] + head[index:])
    return source, tuple(defsyms)


HEAD = re.compile(r'^([^\n;{}()]+?)\s+((?:[A-Za-z_]\w*::)*[A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*$', re.M)


def cast_void_pointer_returns(source):
    """Ghidra returns a `void *` local from a function typed as `T *`.

    C++ rejects that implicit conversion.  Return types are not part of the
    Itanium mangling, so casting the returned value -- rather than changing the
    prototype -- keeps the retail linkage name intact.
    """
    match = HEAD.search(source)
    if not match:
        return source
    ret = match.group(1).strip()
    if '*' not in ret or ret.replace(' ', '') == 'void*':
        return source
    names = set(re.findall(r'\bvoid\s*\*\s*([A-Za-z_]\w*)\s*[;=]', source))
    for name in names:
        pattern = re.compile(r'\breturn\s+%s\s*;' % re.escape(name))
        source = pattern.sub('return (%s)%s;' % (ret, name), source)
    return source


SQRT_MACRO = '#define SQRT(x) __sqrt((float)(x), 0.0f)\n'


def add_compat_macros(source):
    """Supply the compiler intrinsics Ghidra names but does not define."""
    if 'SQRT(' in source:
        lines = source.split('\n')
        index = 0
        while index < len(lines) and lines[index].startswith('#'):
            index += 1
        lines.insert(index, SQRT_MACRO)
        source = '\n'.join(lines)
    return source


TYPE_DECL = re.compile(
    r'^\s*(?:extern\s+)?([A-Za-z_][\w ]*?)\s*(\*+)\s*([A-Za-z_]\w*)\s*'
    r'(?:\[[^\]]*\])?\s*[;=]', re.M)


def declared_types(source):
    """Map local/parameter names to (base type, pointer depth)."""
    types = {}
    head = HEAD.search(source)
    if head:
        for part in head.group(3).split(','):
            match = re.match(r'^\s*(.+?)\s*(\*+)\s*([A-Za-z_]\w*)\s*$', part)
            if match:
                types[match.group(3)] = (match.group(1).strip(), len(match.group(2)))
            else:
                match = re.match(r'^\s*(.+?)\s+([A-Za-z_]\w*)\s*$', part)
                if match:
                    types[match.group(2)] = (match.group(1).strip(), 0)
    for match in TYPE_DECL.finditer(source):
        base = match.group(1).strip()
        if base.split()[-1] in ('return', 'goto', 'case'):
            continue
        types[match.group(3)] = (base, len(match.group(2)))
    return types


def strip_outer_parens(text):
    while True:
        text = text.strip()
        if not (text.startswith('(') and text.endswith(')')):
            return text
        depth = 0
        enclosing = True
        for index, char in enumerate(text):
            depth += char == '('
            depth -= char == ')'
            if depth == 0:
                enclosing = index == len(text) - 1
                break
        if not enclosing:
            return text
        text = text[1:-1]


def type_of(expression, types):
    """Best-effort (base, depth) of an expression, or None."""
    text = strip_outer_parens(expression)
    stars = 0
    while text.startswith('*'):
        stars += 1
        text = text[1:].lstrip()
    match = re.match(r'^\(\s*([A-Za-z_][\w ]*?)\s*(\*+)\s*\)', text)
    if match:
        return match.group(1).strip(), len(match.group(2)) - stars
    match = re.match(r'^&\s*([A-Za-z_]\w*)', text)
    if match and match.group(1) in types:
        base, depth = types[match.group(1)]
        return base, depth + 1
    match = re.match(r'^([A-Za-z_]\w*)\s*\[', text)
    if match and match.group(1) in types:
        base, depth = types[match.group(1)]
        return base, depth - 1
    match = re.match(r'^([A-Za-z_]\w*)', text)
    if match and match.group(1) in types:
        base, depth = types[match.group(1)]
        return base, depth - stars
    return None


def spell(base, depth):
    return base + '*' * max(depth, 0)


def cast_pointer_mismatches(source):
    """MWCC rejects implicit pointer<->integer conversions.

    Ghidra routinely stores a pointer into an `unsigned int` slot (and back).
    Infer both sides from the local declarations and make the conversion
    explicit.
    """
    types = declared_types(source)
    if not types:
        return source
    lines = source.split('\n')
    for index, line in enumerate(lines):
        stripped = line.strip()
        if not stripped.endswith(';') or stripped.startswith(('return', '//', '#')):
            continue
        if stripped.count('=') != 1 or any(op in stripped for op in ('==', '!=', '<=', '>=', '+=')):
            continue
        left, right = stripped[:-1].split('=', 1)
        left_type = type_of(left, types)
        right_type = type_of(right, types)
        if not left_type or not right_type:
            continue
        left_ptr = left_type[1] > 0
        right_ptr = right_type[1] > 0
        if left_ptr == right_ptr:
            continue
        target = spell(left_type[0], left_type[1])
        indent = line[:len(line) - len(line.lstrip())]
        lines[index] = '%s%s = (%s)(%s);' % (indent, left.strip(), target, right.strip())
    return '\n'.join(lines)


def translate(record, entry, data, functions, symbols):
    sig = g.signature(entry, data)
    if sig is None:
        sig = g.synthesize_signature(record)
    source, reason = g.make_source(record, entry, data,
                                   allow=('FUN_', '(code *)'), sig=sig)
    if source is None and reason == 'unmapped-param':
        fallback = g.synthesize_signature(record)
        if fallback is not None:
            source, reason = g.make_source(record, entry, data,
                                           allow=('FUN_', '(code *)'), sig=fallback)
    if source is None:
        return None, reason
    if any(marker in source for marker in UNSUPPORTED):
        return None, 'unsupported-marker'

    prototypes = {}
    arity = {}
    hints = {}

    def address_like(argument):
        stripped = argument.strip()
        while stripped.startswith('(') and stripped.endswith(')'):
            stripped = stripped[1:-1].strip()
        if stripped.startswith('&'):
            return True
        if re.fullmatch(r'[A-Za-z_]\w*', stripped):
            return bool(re.search(r'\b%s\s*\[' % stripped, source))
        return False

    for address, args in call_sites(source):
        arity[address] = max(arity.get(address, 0), len(args))
        slots = hints.setdefault(address, {})
        for index, argument in enumerate(args):
            if address_like(argument):
                slots[index] = True

    def name_for(address):
        known = symbols.get(address)
        if known:
            sanitized = re.sub(r'[^A-Za-z0-9_]', '_', known['linkage'])
            return 'retail_' + sanitized
        return 'ext_%08x' % address

    for address in arity:
        prototypes[address] = callee_prototype(
            address, functions, data, arity[address],
            [hints.get(address, {}).get(index, False)
             for index in range(arity[address])])

    output = []
    cursor = 0
    for match in list(re.finditer(r'\bFUN_([0-9a-fA-F]{8})\b', source)):
        if match.start() < cursor:
            continue
        address = int(match.group(1), 16)
        open_index = source.find('(', match.end())
        if open_index < 0:
            continue
        args, close = split_args(source, open_index + 1)
        _, params = prototypes[address]
        cast_args = []
        for i, arg in enumerate(args):
            kind = params[i] if i < len(params) else 'int'
            null = is_null_constant(arg)
            is_address = address_like(arg)
            if kind == 'void*':
                cast_args.append('(void*)0' if null else '(void*)(%s)' % arg)
            elif kind == 'float':
                cast_args.append('0.0f' if null else '(%s)' % arg)
            elif kind == 'double':
                cast_args.append('0.0' if null else '(%s)' % arg)
            elif is_address:
                cast_args.append('(int)(void*)(%s)' % arg)
            else:
                cast_args.append('0' if null else '(int)(%s)' % arg)
        for _ in range(len(cast_args), len(params)):
            cast_args.append('0')
        output.append(source[cursor:match.start()])
        output.append('%s(%s)' % (name_for(address), ', '.join(cast_args)))
        cursor = close + 1
    output.append(source[cursor:])
    source = ''.join(output)
    if CALL_RE.search(source):
        return None, 'unrewritten-call'

    declarations = []
    defsyms = []
    for address in sorted(prototypes):
        ret, params = prototypes[address]
        declarations.append('extern "C" %s %s(%s);' % (ret, name_for(address), ', '.join(params)))
        defsyms.append('%s=0x%x' % (name_for(address), address))
    if declarations:
        # Place declarations after any leading preprocessor lines.
        lines = source.split('\n')
        index = 0
        while index < len(lines) and lines[index].startswith('#'):
            index += 1
        source = '\n'.join(lines[:index] + declarations + [''] + lines[index:])
    source = declare_unknown_types(source)
    source = rewrite_indirect_calls(source)
    source, known_defsyms = declare_known_symbols(source, load_ghidra_symbols())
    defsyms += list(known_defsyms)
    source = cast_void_pointer_returns(source)
    source = cast_pointer_mismatches(source)
    source = add_compat_macros(source)
    return {'source': source, 'defsyms': defsyms}, None


METHOD = re.compile(r'^([^\n;{}()]+?)\s+(\w+)::(\w+)\s*\(([^;{}]*)\)\s*$', re.M)
CLASS_BLOCK = re.compile(r'^class\s+\w+\s*\{.*?^\};\s*', re.M | re.S)


def c_fallback_source(source_path, work):
    """Rewrite the draft for a C compile, which allows void* conversions.

    The decompiled body is C-shaped; the generated wrapper is either a class
    block with a method definition or a forward declaration.  A method becomes
    a free function with an explicit `this` parameter, which keeps the same
    body while letting C apply its looser pointer conversions.
    """
    source = source_path.read_text(encoding='utf-8')
    text = source.replace('extern "C" ', '')
    text = CLASS_BLOCK.sub('', text)
    method = METHOD.search(text)
    if method is not None:
        name = method.group(3)
        params = method.group(4).strip()
        signature = '%s %s(void *this%s)' % (
            method.group(1).strip(), name, (', ' + params) if params else '')
        text = text[:method.start()] + signature + text[method.end():]
    else:
        free = HEAD.search(text)
        if free is None or '::' in free.group(2):
            return None
        name = free.group(2)
    text = re.sub(r'^class\s+([A-Za-z_]\w*)\s*;', r'typedef struct \1 \1;', text, flags=re.M)
    path = work / 'candidate.c'
    path.write_text(text, encoding='utf-8')
    return name, path


RUNTIME_HELPERS = (
    # CodeWarrior's soft-float / 64-bit conversion helpers.  They live in the
    # compiler's runtime library, which is not linked here; giving them an
    # absolute address lets the object link so the function body can be built.
    'dpadd', 'dpsub', 'dpmul', 'dpdiv', 'dpcmp', 'dpneg', 'dptofp', 'dptoli',
    'dptoul', 'fptodp', 'fptosi', 'fptoui', 'litodp', '_dpflt', '_dpfle',
    '_dpfeq', '_dpfge', '_dpfgt', '_dpflt', '_f_ulltof', '_f_lltof',
    '_f_ulltod', '_f_lltod',
)


def compare(source_path, entry, defsyms, work):
    best = None
    out = work / 'candidate.elf'
    defsyms = tuple(defsyms) + tuple('%s=0x0' % name for name in RUNTIME_HELPERS)
    for toolchain, optim, _ in lab.ATTEMPTS:
        result = lab.compare(source_path, entry, work, lab.TOOLCHAINS[toolchain], optim,
                             defsyms)
        result.update({'toolchain': toolchain, 'opt': optim})
        if best is None or result['diff'] < best['diff'] or result['ok']:
            best = result
        if result['ok']:
            break
    if not best.get('ok'):
        fallback = c_fallback_source(source_path, work)
        if fallback is not None:
            name, path = fallback
            result = lab.compare(path, dict(entry, symbol=name), work,
                                 lab.TOOLCHAINS['3.0'], '-O3', defsyms,
                                 extra_flags=('-lang', 'c'))
            result.update({'toolchain': '3.0-c', 'opt': '-O3'})
            if result['ok'] or result['diff'] < best['diff']:
                best = result
    return best


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--decompiled', type=Path,
                        default=DECOMP / 'build' / 'call-pipeline' / 'drafts.txt')
    parser.add_argument('--out', type=Path,
                        default=DECOMP / 'build' / 'call-pipeline' / 'drafts')
    parser.add_argument('--addresses', nargs='*')
    parser.add_argument('--limit', type=int, default=0)
    parser.add_argument('--try', dest='try_compile', action='store_true')
    parser.add_argument('--jobs', type=int, default=8)
    args = parser.parse_args(argv)

    reference, functions, configured = g.load_tables()
    elf = lab.Elf(str(g.ELF_PATH))
    data = elf.section_data(elf.sections[elf.names.index('.debug')])
    symbols = load_symbols()
    records = g.parse_drafts(args.decompiled)
    if args.addresses:
        wanted = {int(a, 16) for a in args.addresses}
        records = {a: r for a, r in records.items() if int(a, 16) in wanted}
    items = sorted(records.items(), key=lambda kv: int(kv[0], 16))
    if args.limit:
        items = items[:args.limit]

    args.out.mkdir(parents=True, exist_ok=True)
    drafts = []
    skipped = []
    for address, record in items:
        key = int(address, 16)
        entry = functions.get(key)
        if entry is None:
            skipped.append({'address': address, 'reason': 'not-in-dwarf'})
            continue
        try:
            translated, reason = translate(record, entry, data, functions, symbols)
        except Exception as exc:  # noqa: BLE001
            translated, reason = None, 'exception: %s' % str(exc)[:80]
        if translated is None:
            skipped.append({'address': address, 'reason': reason})
            continue
        stem = '0x%x' % key
        source_path = args.out / (stem + '.cpp')
        source_path.write_text(translated['source'], encoding='utf-8')
        (args.out / (stem + '.defsyms')).write_text(
            '\n'.join(translated['defsyms']) + ('\n' if translated['defsyms'] else ''),
            encoding='utf-8')
        drafts.append({'address': entry['address'], 'size': int(entry['size']),
                       'symbol': entry['names'][0], 'source': source_path,
                       'defsyms': translated['defsyms'],
                       'unit': (entry.get('compilation_units') or [{}])[0].get(
                           'source', 'c_recovered.cpp')})

    print('drafted: %d  skipped: %d' % (len(drafts), len(skipped)))
    for item in skipped[:10]:
        print('  skip', item['address'], item['reason'])
    (args.out.parent / 'call-draft-report.json').write_text(
        json.dumps({'drafted': [
            {k: (str(v) if isinstance(v, Path) else v) for k, v in d.items()}
            for d in drafts], 'skipped': skipped}, indent=2) + '\n', encoding='utf-8')

    if not args.try_compile:
        return 0

    def run(draft):
        work = DECOMP / 'build' / 'call-pipeline' / 'try' / ('0x%x' % int(draft['address'], 16))
        work.mkdir(parents=True, exist_ok=True)
        entry = {
            'address': draft['address'],
            'size': draft['size'],
            'symbol': draft['symbol'],
            'unit': draft['unit'],
        }
        result = compare(draft['source'], entry, draft['defsyms'], work)
        result.update(draft)
        return result

    rows = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for result in pool.map(run, drafts):
            rows.append(result)
    rows.sort(key=lambda r: (not r['ok'], r['diff']))
    print('exact: %d' % sum(1 for r in rows if r['ok']))
    for r in rows[:30]:
        print('%s %4d %-9s %-9s %-3s %s' % (
            r['address'], r['size'], 'MATCH' if r['ok'] else 'diff %d' % r['diff'],
            r['toolchain'], r['opt'], r['symbol'][:44]))
    (args.out.parent / 'call-try-report.json').write_text(
        json.dumps([{k: (str(v) if isinstance(v, Path) else v) for k, v in r.items()
                     if k not in ('actual', 'expected')} for r in rows], indent=2) + '\n',
        encoding='utf-8')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
