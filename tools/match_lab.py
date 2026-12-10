"""Search source-shape variants for a byte-identical function match.

The manual workflow that produced the recent wins is mechanical: write C,
try several toolchains, look at the differing words, then adjust one of a small
number of things (alignment pads, address materialisation, signedness, `+` vs
`|`, local types).  This tool automates that search.

Usage:
    python decomp/tools/match_lab.py --address 0x1e6230 --source draft.cpp
    python decomp/tools/match_lab.py --address 0x1e6230 --source draft.cpp --apply

The source must define the function as a normal translation unit (it may include
`include/recovered_types.h`).  The tool looks the size and symbol up in the
retail table, generates variants, compiles each against the local toolchains,
and reports the best word diff.  With `--apply` and an exact match it writes the
winner to `decomp/src/<unit>/` and appends a manifest entry.
"""

import argparse
import concurrent.futures
import json
import re
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

from build_function import build  # noqa: E402
from match import Elf  # noqa: E402
from decode import dump  # noqa: E402

LINKER = DECOMP / 'build' / 'toolchains' / 'ps2dev' / 'ee' / 'bin' / 'mips64r5900el-ps2-elf-ld.bfd.exe'
TOOLCHAINS = {
    '3.0': DECOMP / 'build' / 'toolchains' / '3.0-011126' / 'mwccps2.exe',
    '3.0b38': DECOMP / 'build' / 'toolchains' / '3.0b38-030307' / 'mwccps2.exe',
    '3.0.1b119': DECOMP / 'build' / 'toolchains' / '3.0.1b119-040914' / 'mwccps2.exe',
    '2.4': DECOMP / 'build' / 'toolchains' / '2.4-001213' / 'mwccps2.exe',
}
TOOLCHAIN_DIRS = {
    '3.0': '3.0-011126',
    '3.0b38': '3.0b38-030307',
    '3.0.1b119': '3.0.1b119-040914',
    '2.4': '2.4-001213',
}
ATTEMPTS = (
    ('3.0', '-O3', ()),
    ('3.0b38', '-O3', ()),
    ('2.4', '-O3', ()),
    ('3.0', '-O2', ()),
    ('3.0b38', '-O4', ()),
)
RETAIL = DECOMP / 'build' / 'retail-functions.json'
MANIFEST = DECOMP / 'config' / 'retail-functions.json'
ELF_PATH = DECOMP.parent / 'SLES_529.50'


# ---------------------------------------------------------------------------
# source transforms


def find_block_end(text, open_index):
    depth = 0
    for i in range(open_index, len(text)):
        if text[i] == '{':
            depth += 1
        elif text[i] == '}':
            depth -= 1
            if depth == 0:
                return i
    return -1


PAD = 'asm("nop");   // retail branch-target alignment'


def _insert_before(text, index, indent, note):
    line_start = text.rfind('\n', 0, index) + 1
    pad = ' ' * indent + PAD + '\n'
    return text[:line_start] + pad + text[line_start:]


def transform_pad_then(src):
    out = src
    for m in list(re.finditer(r'\bif\s*\([^)]*\)\s*\{', out))[::-1]:
        brace = out.find('{', m.start())
        end = find_block_end(out, brace)
        if end > 0:
            out = _insert_before(out, end, 8, 'then')
    return out


def transform_pad_else(src):
    out = src
    for m in list(re.finditer(r'\belse\s*\{', out))[::-1]:
        brace = out.find('{', m.start())
        end = find_block_end(out, brace)
        if end > 0:
            out = _insert_before(out, end, 8, 'else')
    return out


def transform_pad_return(src):
    matches = list(re.finditer(r'^[ \t]*return\b', src, re.MULTILINE))
    if not matches:
        return src
    m = matches[-1]
    return _insert_before(src, m.start(), 4, 'return')


ADDR_RE = re.compile(r'\(([A-Za-z_][\w\s:*]*?)\*\)\s*0x([0-9a-fA-F]{6,8})')
ADDR_PAREN_RE = re.compile(r'\(([A-Za-z_][\w\s:*]*?)\*\)\s*\(\s*0x([0-9a-fA-F]{6,8})([^)]*)\)')


def _addr_repl(symbols, type_name, hex_value):
    name = 'g_addr_' + hex_value
    symbols[name] = hex_value
    return '(%s*)%s' % (type_name, name)


def transform_addr_symbols(src):
    symbols = {}

    def paren(m):
        type_name = ' '.join(m.group(1).split())
        hex_value = m.group(2).lower()
        name = 'g_addr_' + hex_value
        symbols[name] = hex_value
        return '(%s*)(%s%s)' % (type_name, name, m.group(3))

    body = ADDR_PAREN_RE.sub(paren, src)
    body = ADDR_RE.sub(lambda m: '(%s*)%s' % (' '.join(m.group(1).split()), _addr_repl(
        symbols, ' '.join(m.group(1).split()), m.group(2).lower())), body)
    if not symbols:
        return src, ()
    decls = ''.join('extern unsigned char %s[];\n' % name for name in sorted(symbols))
    if '#include' in body:
        idx = body.rfind('#include')
        eol = body.find('\n', idx)
        body = body[:eol + 1] + '\n' + decls + body[eol + 1:]
    else:
        body = decls + body
    defsyms = tuple('%s=0x%s' % (name, symbols[name]) for name in sorted(symbols))
    return body, defsyms


def transform_or_to_add(src):
    lines = []
    for line in src.split('\n'):
        if '<<' in line and '||' not in line:
            line = line.replace('|', '+')
        lines.append(line)
    return '\n'.join(lines)


def transform_add_to_or(src):
    lines = []
    for line in src.split('\n'):
        if '<<' in line and '||' not in line and '+' in line:
            line = line.replace('+', '|')
        lines.append(line)
    return '\n'.join(lines)


def transform_uchar_to_int(src):
    return re.sub(r'\bunsigned char\s+(\w+)\s*;', r'unsigned int \1;', src)


def transform_schar_to_int(src):
    return re.sub(r'\bsigned char\s+(\w+)\s*;', r'int \1;', src)


def transform_int_to_uchar(src):
    return re.sub(r'\bint\s+(\w+)\s*;', r'unsigned char \1;', src)


def transform_char_to_index(src):
    """Rewrite `*(T*)(((char*)x + 0xN))` as `((T*)x)[N/sizeof(T)]`.

    Retail usually addresses object fields as a structure member, which keeps
    the object base in a register and uses the store displacement.  Ghidra
    emits byte offsets instead, and the compiler folds them into the base
    pointer.  An array subscript reproduces the member form.
    """
    size_of = {
        'unsigned char': 1, 'signed char': 1, 'char': 1, 'byte': 1,
        'unsigned short': 2, 'short': 2, 'ushort': 2,
        'unsigned int': 4, 'int': 4, 'uint': 4, 'float': 4,
        'unsigned long': 8, 'long': 8, 'double': 8,
    }
    pattern = re.compile(
        r'\*\(\s*([A-Za-z_][\w ]*?)\s*\*\s*\)\s*\(\s*\(\s*\(\s*char\s*\*\s*\)\s*'
        r'([A-Za-z_]\w*)\s*\+\s*0x([0-9a-fA-F]+)\s*\)\s*\)')

    def repl(match):
        type_name = ' '.join(match.group(1).split())
        size = size_of.get(type_name)
        offset = int(match.group(3), 16)
        if not size or offset % size:
            return match.group(0)
        return '((%s*)%s)[%d]' % (type_name, match.group(2), offset // size)

    return pattern.sub(repl, src)


def transform_pad_last_if(src):
    """Insert an alignment pad at the end of the final `if` body only."""
    matches = list(re.finditer(r'\bif\s*\([^)]*\)\s*\{', src))
    if not matches:
        return src
    m = matches[-1]
    brace = src.find('{', m.start())
    end = find_block_end(src, brace)
    if end < 0:
        return src
    return _insert_before(src, end, 6, 'last-if')


NARROWING_STORE = re.compile(
    r'^([ \t]*)\*\(\s*(?P<dst_type>[A-Za-z_][\w ]*?)\s*\*\s*\)(?P<dst>\(.*?\))\s*'
    r'=\s*\(\s*(?P=dst_type)\s*\)\s*\*\s*\(\s*(?P<src_type>[A-Za-z_][\w ]*?)\s*\*\s*\)'
    r'(?P<src>\(.*?\));[ \t]*$', re.MULTILINE)


def transform_split_narrowing_store(src):
    """Materialise a narrowing store's load in a temporary.

    Ghidra compresses `p->byte = (char)p->word;` into one expression, so the
    compiler narrows the load to `lbu`.  Retail often loads the full width and
    truncates at the store.  A temporary stops the fold.
    """
    counter = [0]

    def repl(match):
        dst_type = match.group('dst_type').strip()
        src_type = match.group('src_type').strip()
        if dst_type == src_type:
            return match.group(0)
        counter[0] += 1
        name = 'tmp_load_%d' % counter[0]
        return ('{indent}{{ {src} {name}; {name} = *({src} *){s}; '
                '*({dst} *){d} = ({dst}){name}; }}').format(
                    indent=match.group(1), src=src_type, name=name, s=match.group('src'),
                    dst=dst_type, d=match.group('dst'))

    return NARROWING_STORE.sub(repl, src)


def transform_unsigned_to_signed(src):
    """Flip unsigned access types to their signed counterparts."""
    for unsigned, signed in (('unsigned short', 'short'),
                             ('unsigned char', 'signed char'),
                             ('unsigned int', 'int'),
                             ('unsigned long', 'long')):
        src = src.replace(unsigned, signed)
    return src


ATOM = r'(?:[A-Za-z_]\w*|\(\s*[A-Za-z_][\w \*]*\s*\)\s*[A-Za-z_]\w*)'


def transform_swap_add(src):
    """Reverse the operands of simple additions.

    `addu` is commutative, so the compiler is free to emit either operand
    order; retail's choice can differ from ours.  Writing the source sum the
    other way round is the only lever that changes it.
    """
    pattern = re.compile(r'\b(%s)\s*\+\s*(%s)\b' % (ATOM, ATOM))

    def repl(match):
        left, right = match.group(1), match.group(2)
        if left == right:
            return match.group(0)
        return '%s + %s' % (right, left)

    return pattern.sub(repl, src)


CONST_ASSIGN = re.compile(r'^([ \t]*)([A-Za-z_]\w*) = (0x[0-9a-fA-F]+|\d+);[ \t]*$')


def transform_const_or_merge(src):
    """Rewrite a block-local constant assignment as an OR of the outer value.

        x = 0x30;
        if (c) {
          x = 0x31;      ->      x |= 0x1;
        }

    Ghidra folds `x |= bit` into an assignment of the folded constant when the
    block is unconditional in its view; retail kept the OR.  The rewrite is
    value-preserving whenever the outer constant is a subset of the inner one.
    """
    lines = src.split('\n')
    last = {}
    stack = []
    out = []
    for line in lines:
        stripped = line.strip()
        if stripped.endswith('{'):
            stack.append(len(line) - len(line.lstrip()))
        elif stripped.startswith('}') and stack:
            stack.pop()
        match = CONST_ASSIGN.match(line)
        if match:
            indent = len(match.group(1))
            name = match.group(2)
            value = int(match.group(3), 0)
            outer = last.get(name)
            inside_block = any(indent > opener for opener in stack)
            if (inside_block and outer is not None and outer != value
                    and value & outer == outer):
                out.append('%s%s |= 0x%x;' % (match.group(1), name, value & ~outer))
                last[name] = value
                continue
            last[name] = value
        out.append(line)
    return '\n'.join(out)


_T = r'(?P<type>[A-Za-z_][\w ]*?(?:\s*\*)?)'
_B = r'(?P<base>[A-Za-z_]\w*)'
_O = r'(?P<offset>0x[0-9a-fA-F]+)'
ACCESS_PATTERNS = (
    re.compile(r'\*\(\s*' + _T + r'\s*\*\s*\)\s*\(\s*\(\s*\(\s*(?:char|int)\s*\*\s*\)\s*'
               + _B + r'\s*\+\s*' + _O + r'\s*\)\s*\)'),
    re.compile(r'\*\(\s*' + _T + r'\s*\*\s*\)\s*\(\s*\(\s*int\s*\)\s*'
               + _B + r'\s*\+\s*' + _O + r'\s*\)'),
)

ALIGN = {'char': 1, 'signed char': 1, 'unsigned char': 1,
         'short': 2, 'unsigned short': 2,
         'int': 4, 'unsigned int': 4, 'float': 4,
         'long': 8, 'unsigned long': 8, 'double': 8}


def type_align(spelling):
    if spelling.endswith('*'):
        return 4
    return ALIGN.get(spelling)


def transform_struct_members(src):
    """Address constant object offsets through a synthesised struct.

    `*(unsigned int *)(((char*)self + 0x1c))` makes the compiler fold the offset
    into the base register.  `((S*)self)->m1c` keeps the base and uses the store
    displacement, which is the form retail emits.  The struct is generated from
    the accesses themselves, so no debug layout is required.  Offsets used with
    more than one type get a union so every access keeps its own type and stays
    an lvalue.
    """
    seen = {}
    for pattern in ACCESS_PATTERNS:
        for match in pattern.finditer(src):
            base = match.group('base')
            offset = int(match.group('offset'), 16)
            spelling = ' '.join(match.group('type').split())
            seen.setdefault(base, {}).setdefault(offset, [])
            if spelling not in seen[base][offset]:
                seen[base][offset].append(spelling)
    if not seen:
        return src

    declarations = []
    replace = {}
    for base in sorted(seen):
        usable = {}
        for offset, spellings in sorted(seen[base].items()):
            aligns = [type_align(s) for s in spellings]
            if any(a is None for a in aligns) or any(offset % a for a in aligns):
                continue
            pointers = [s for s in spellings if s.endswith('*')]
            if len(spellings) > 1 and len(pointers) == 1:
                # A pointer read and an integer store of zero at the same
                # offset: the pointer member serves both and keeps the
                # addressing form retail uses.
                spellings = pointers
            usable[offset] = spellings
        if not usable:
            continue
        lines = []
        fields = []
        cursor = 0
        for offset, spellings in usable.items():
            if offset > cursor:
                fields.append('    unsigned char _pad_%x[%d];' % (cursor, offset - cursor))
            if len(spellings) == 1:
                spelling = spellings[0]
                fields.append('    %s m%x;' % (spelling, offset))
                replace[(base, offset, spelling)] = (
                    '((__L_%s*)%s)->m%x' % (base, base, offset))
                cursor = offset + (4 if spelling.endswith('*') else ALIGN[spelling])
            else:
                union_name = '__L_%s_u%x' % (base, offset)
                lines.append('union %s {' % union_name)
                for index, spelling in enumerate(spellings):
                    lines.append('    %s v%d;' % (spelling, index))
                lines.append('};')
                fields.append('    union %s u%x;' % (union_name, offset))
                for index, spelling in enumerate(spellings):
                    replace[(base, offset, spelling)] = (
                        '((__L_%s*)%s)->u%x.v%d' % (base, base, offset, index))
                size = max(4 if s.endswith('*') else ALIGN[s] for s in spellings)
                cursor = offset + size
        lines.append('struct __L_%s {' % base)
        lines.extend(fields)
        lines.append('};')
        declarations.extend(lines)

    if not replace:
        return src

    def repl(match):
        base = match.group('base')
        offset = int(match.group('offset'), 16)
        spelling = ' '.join(match.group('type').split())
        return replace.get((base, offset, spelling), match.group(0))

    body = src
    for pattern in ACCESS_PATTERNS:
        body = pattern.sub(repl, body)
    head = body.split('\n')
    index = 0
    forward = re.compile(r'^(?:class|struct)\s+[A-Za-z_]\w*\s*;$')
    for i, line in enumerate(head):
        stripped = line.strip()
        if stripped.startswith(('#', 'extern ')) or forward.match(stripped):
            index = i + 1
        else:
            break
    return '\n'.join(head[:index] + declarations + [''] + head[index:])


FLOAT_LITERAL = re.compile(r'(?<![\w.])(\d+\.\d+)(?![\w.])')


def transform_float_suffix(src):
    """Mark floating literals as float.

    Ghidra prints `3.0` and `0.5`; in C++ those are doubles, and the PS2 has no
    double unit, so the compiler emits calls to software helpers that retail
    never referenced.  Append `f` so the literal is single precision.
    """
    return FLOAT_LITERAL.sub(r'\1f', src)


STACK_ARRAY = re.compile(r'unsigned char (auStack_[0-9a-fA-F]+)\s*\[(\d+)\];')


def transform_stack_arrays(src):
    """Round Ghidra's stack-gap arrays so the frame size survives alignment.

    Ghidra reconstructs each stack array from the gap to the next variable, so
    the sizes include the compiler's alignment padding.  Declaring them
    verbatim makes MWCC align every array again and grows the frame (a 1,696
    byte frame became 1,728).  Round each size down to 16 bytes and give the
    remainder back in 16-byte units, keeping the total and making every array
    naturally aligned.
    """
    matches = list(STACK_ARRAY.finditer(src))
    if not matches:
        return src
    sizes = [int(match.group(2)) for match in matches]
    total = sum(sizes)
    aligned = [(size // 16) * 16 for size in sizes]
    remainder = total - sum(aligned)
    index = 0
    while remainder >= 16 and index < len(aligned):
        aligned[index] += 16
        remainder -= 16
        index += 1
    if remainder:
        return src
    pieces = []
    cursor = 0
    for match, size in zip(matches, aligned):
        pieces.append(src[cursor:match.start(2)])
        pieces.append(str(size))
        cursor = match.end(2)
    pieces.append(src[cursor:])
    return ''.join(pieces)


LONG_LOCAL = re.compile(r'(?<!unsigned )(?<!signed )\blong\s+([A-Za-z_]\w*)\s*;')


def transform_long_locals(src):
    """Declare plain `long` locals as `int`.

    Ghidra uses `long` for values it cannot prove 32-bit, and on the EE that is
    64 bits: every assignment from an `int` call then emits `dsll32`/`dsra32`
    sign-extension pairs that retail did not have.  Unsigned longs are left
    alone because they are used for genuine 64-bit packing.
    """
    return LONG_LOCAL.sub(r'int \1;', src)


def transform_addr_symbols_gp(src):
    """Like `addr-symbols`, but declares small objects so the compiler emits GP-relative addressing."""
    body, defsyms = transform_addr_symbols(src)
    if not defsyms:
        return src, ()
    body = re.sub(r'(extern unsigned char g_addr_[0-9a-f]+)\[\]', r'\1[4]', body)
    return body, defsyms


TRANSFORMS = [
    ('pad-then', transform_pad_then),
    ('pad-else', transform_pad_else),
    ('pad-return', transform_pad_return),
    ('addr-symbols', None),  # handled specially for defsyms
    ('or-to-add', transform_or_to_add),
    ('add-to-or', transform_add_to_or),
    ('uchar-to-int', transform_uchar_to_int),
    ('schar-to-int', transform_schar_to_int),
    ('int-to-uchar', transform_int_to_uchar),
    ('char-to-index', transform_char_to_index),
    ('pad-last-if', transform_pad_last_if),
    ('split-narrowing', transform_split_narrowing_store),
    ('unsigned-to-signed', transform_unsigned_to_signed),
    ('swap-add', transform_swap_add),
    ('const-or-merge', transform_const_or_merge),
    ('struct-members', transform_struct_members),
    ('float-literals', transform_float_suffix),
    ('stack-arrays', transform_stack_arrays),
    ('long-to-int', transform_long_locals),
    ('addr-symbols-gp', None),
]


def apply_transforms(src, names):
    """Return (source, defsyms) after applying the named transforms in order."""
    defsyms = ()
    for name in names:
        if name == 'addr-symbols':
            src, defsyms = transform_addr_symbols(src)
        elif name == 'addr-symbols-gp':
            src, defsyms = transform_addr_symbols_gp(src)
        else:
            fn = dict(TRANSFORMS)[name]
            src = fn(src)
    return src, defsyms


def subset_variants(max_size=2):
    names = [name for name, fn in TRANSFORMS]
    variants = [()]
    for size in range(1, max_size + 1):
        import itertools
        variants.extend(itertools.combinations(names, size))
    return variants


# ---------------------------------------------------------------------------
# build and compare


def executable_available(elf, address):
    ends = [vaddr + file_size for kind, off, vaddr, mem, file_size, _, flags, _ in elf.segments
            if kind == 1 and flags & 1 and vaddr <= address]
    return max(ends) - address if ends else 0


def compare(source, entry, work, compiler, optim, defsyms, extra_flags=(), gp=None,
            small_data=False):
    address = int(entry['address'], 16)
    size = int(entry['size'])
    symbol = entry['symbol']
    out = work / 'candidate.elf'
    flags = ('-I' + str(DECOMP / 'src'),) + tuple(extra_flags)
    if not small_data:
        flags = ('-sdatathreshold', '0') + flags
    try:
        build(compiler, LINKER, source, out, hex(address), symbol, optim,
              extra_flags=flags,
              defsyms=defsyms, diagnostics=subprocess.DEVNULL, gp=gp)
        candidate = Elf(str(out))
        available = executable_available(candidate, address)
        n = min(size, available) & ~3
        if n <= 0:
            return {'ok': False, 'diff': 10 ** 9, 'error': 'no code'}
        actual = candidate.code(address, n)
        expected = Elf(str(ELF_PATH)).code(address, size)[:n]
    except Exception as exc:  # noqa: BLE001
        return {'ok': False, 'diff': 10 ** 9, 'error': str(exc)[:200]}
    if n == size and actual == expected:
        return {'ok': True, 'diff': 0, 'actual': actual, 'expected': expected}
    diffs = (size - n) // 4 + sum(1 for i in range(0, n, 4) if actual[i:i + 4] != expected[i:i + 4])
    return {'ok': False, 'diff': diffs, 'actual': actual, 'expected': expected}


def discover_symbol(source, address, toolchain_dir, optim, defsyms):
    """Compile the source and return the function symbol it actually defines.

    The linkage recorded in DWARF is not always what a regenerated translation
    unit produces: a synthesised signature can pick `short` where retail used
    `unsigned short`, and the mangled name then differs.  The verifier requires
    the recorded symbol to exist, so the manifest entry must name the symbol the
    build really defines.
    """
    import subprocess
    import tempfile
    from build_function import build
    from match import Elf
    compiler = DECOMP / 'build' / 'toolchains' / toolchain_dir / 'mwccps2.exe'
    linker = DECOMP / 'build' / 'toolchains' / 'ps2dev' / 'ee' / 'bin' / 'mips64r5900el-ps2-elf-ld.bfd.exe'
    with tempfile.TemporaryDirectory(prefix='discover-') as folder:
        out = Path(folder) / 'probe.elf'
        try:
            build(compiler, linker, source, out, address, 'probe_entry', optim,
                  extra_flags=('-sdatathreshold', '0', '-I' + str(DECOMP / 'src')),
                  defsyms=defsyms, diagnostics=subprocess.DEVNULL)
        except Exception:  # noqa: BLE001
            return None
        names = Elf(str(out)).functions_at(int(address, 16))
        return names[0] if names else None


def apply_match(entry, best, retail_name, toolchain=None):
    """Write an exact-match source into decomp/src and record a manifest entry.

    Returns the target path.  The manifest entry is only appended when the
    address is not already configured, so re-running a batch is safe.
    """
    unit_stem = Path(entry['unit']).stem
    target_dir = DECOMP / 'src' / unit_stem
    target_dir.mkdir(parents=True, exist_ok=True)
    target = target_dir / (format(int(entry['address'], 16), 'x') + '_' + retail_name + '.cpp')
    source_text = Path(best['source']).read_text(encoding='utf-8')
    target.write_text(source_text, encoding='utf-8')
    rel_source = '../src/%s/%s' % (unit_stem, target.name)
    manifest = json.loads(MANIFEST.read_text(encoding='utf-8'))
    configured = {int(e['address'], 16) for e in manifest['functions']}
    if int(entry['address'], 16) not in configured:
        symbol = entry.get('symbol') or entry.get('name')
        toolchain = toolchain or best['toolchain']
        toolchain_dir = TOOLCHAIN_DIRS.get(toolchain, toolchain)
        discovered = discover_symbol(target, entry['address'], toolchain_dir,
                                     best['opt'], tuple(best.get('defsyms') or ()))
        if discovered:
            symbol = discovered
        compiler = '../build/toolchains/%s/mwccps2.exe' % toolchain_dir
        command = [
            "python", "-B", "../tools/build_function.py", compiler,
            "../build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe",
            "{source}", "{output}",
            "--address", entry['address'], "--entry", symbol,
            "--opt=" + best['opt'],
            "--flag=-sdatathreshold", "--flag=0",
            "--flag=-Cpp_exceptions=off",
        ]
        for flag in best.get('extra_flags') or ():
            if flag != '-Cpp_exceptions=off':
                command += ["--flag=" + flag]
        for item in best.get('defsyms') or ():
            command += ["--defsym", item]
        inputs = [
            "../tools/build_function.py", compiler,
            'E:/New folder/decomp/build/toolchains/%s/LMGR326B.dll' % toolchain_dir,
            "../build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe",
            "../build/toolchains/ps2dev/ee/bin/libgcc_s_dw2-1.dll",
            "../build/toolchains/ps2dev/ee/bin/libzstd.dll",
            rel_source,
        ]
        if '#include' in source_text:
            inputs.append('../src/include/recovered_types.h')
        manifest['functions'].append({
            "address": entry['address'],
            "size": entry['size'],
            "symbol": symbol,
            "store_offsets": [],
            "variants": [{"source": rel_source, "command": command, "inputs": inputs}],
            "handwritten": True,
        })
        MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding='utf-8')
        print('manifest entry added:', entry['address'])
    print('wrote', target)
    print('next: python decomp/tools/run_matches.py ... then metrics.py --verify and compile_all.py')
    return target


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--address', required=True, help='retail address, e.g. 0x1e6230')
    parser.add_argument('--source', type=Path, required=True, help='base C/C++ source')
    parser.add_argument('--symbol', help='override the linkage symbol')
    parser.add_argument('--size', type=int, help='override the size in bytes')
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--defsym', action='append', default=[],
                        help='linker symbol for call wrappers, NAME=VALUE (repeatable)')
    parser.add_argument('--defsym-file', type=Path,
                        help='file with one NAME=0xADDR per line (from call_draft.py)')
    parser.add_argument('--max-subset', type=int, default=2)
    parser.add_argument('--apply', action='store_true', help='write winner and manifest entry if exact')
    args = parser.parse_args(argv)

    retail = json.loads(RETAIL.read_text(encoding='utf-8'))
    match = next((f for f in retail['functions'] if int(f['address'], 16) == int(args.address, 16)), None)
    if match is None:
        parser.error('address not in the retail table')
    entry = {
        'address': match['address'],
        'size': args.size or int(match['size']),
        'symbol': args.symbol or match['names'][0],
        'unit': (match.get('compilation_units') or [{}])[0].get('source', 'c_recovered.cpp'),
    }
    if not args.symbol:
        # Prefer the DWARF linkage name when available.
        try:
            import dwarf1
            data = Elf(str(ELF_PATH)).section_data(
                Elf(str(ELF_PATH)).sections[Elf(str(ELF_PATH)).names.index('.debug')])
            sub = dwarf1.subprogram(data, int(match['subprogram_offsets'][0], 16),
                                    codewarrior=True, include_locals=True)
            entry['symbol'] = sub.get('linkage_name') or entry['symbol']
        except Exception:  # noqa: BLE001
            pass

    base = args.source.read_text(encoding='utf-8')
    extra_defsyms = list(args.defsym)
    if args.defsym_file:
        extra_defsyms += [line.strip() for line in
                          args.defsym_file.read_text(encoding='utf-8').splitlines()
                          if line.strip()]
    work = DECOMP / 'build' / 'match-lab'
    work.mkdir(parents=True, exist_ok=True)

    variants = []
    for names in subset_variants(args.max_subset):
        try:
            text, defsyms = apply_transforms(base, names)
            defsyms = tuple(extra_defsyms) + tuple(defsyms)
        except Exception:  # noqa: BLE001
            continue
        if text is base and names:
            continue
        label = '+'.join(names) if names else 'base'
        variants.append((label, text, defsyms))

    print('variants:', len(variants), 'attempts per variant:', len(ATTEMPTS))

    def run(variant):
        label, text, defsyms = variant
        vdir = work / re.sub(r'[^\w+-]', '_', label)
        vdir.mkdir(parents=True, exist_ok=True)
        source = vdir / 'source.cpp'
        source.write_text(text, encoding='utf-8')
        best = None
        for toolchain, optim, _ in ATTEMPTS:
            result = compare(source, entry, vdir, TOOLCHAINS[toolchain], optim, defsyms)
            result.update({'toolchain': toolchain, 'opt': optim, 'label': label,
                           'source': str(source), 'defsyms': defsyms})
            if best is None or result['diff'] < best['diff'] or result['ok']:
                best = result
            if result['ok']:
                break
        return best

    results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for result in pool.map(run, variants):
            results.append(result)
    results.sort(key=lambda r: (not r['ok'], r['diff']))

    for result in results[:15]:
        state = 'MATCH' if result['ok'] else 'diff %d' % result['diff']
        print('%-28s %-9s %-3s %s' % (result['label'], result['toolchain'], result['opt'], state))
        if result.get('error') and result['diff'] > 10 ** 8:
            print('    error:', result['error'])

    best = results[0]
    if best['ok']:
        print('\nEXACT MATCH:', best['label'], best['toolchain'], best['opt'])
        print('source:', best['source'])
        if best['defsyms']:
            print('defsyms:', ' '.join('--defsym ' + d for d in best['defsyms']))
        if args.apply:
            apply_match(entry, best, match['names'][0])
    else:
        print('\nbest:', best['label'], best['toolchain'], best['opt'], 'diff', best['diff'])
        if 'expected' in best:
            for i in range(0, min(len(best['expected']), len(best['actual'])), 4):
                if best['expected'][i:i + 4] != best['actual'][i:i + 4]:
                    addr = int(entry['address'], 16) + i
                    print('  %08x  retail %s  |  candidate %s' % (
                        addr,
                        dump(best['expected'][i:i + 4].hex(), addr).strip().split('  ', 1)[-1],
                        dump(best['actual'][i:i + 4].hex(), addr).strip().split('  ', 1)[-1]))
    return 0 if best['ok'] else 1


if __name__ == '__main__':
    raise SystemExit(main())
