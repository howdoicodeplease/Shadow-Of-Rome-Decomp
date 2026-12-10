"""Compiler-guided beam synthesis for source variants.

This is the deterministic search engine: it never calls an AI model.  It takes a
candidate translation unit, generates semantically safe source variants with a
small structural parser, compiles them with the retail toolchains, scores each
result against the original bytes, and keeps the best beam.

Design notes
------------
* Transforms are structural, not textual: they locate operands, statements and
  blocks with balanced scanning and only rewrite forms whose equivalence is
  local (commutative operands without calls, declaration placement for scalars,
  branch inversion, ternary of pure assignments, array/pointer forms).
* The beam score is a similarity, not a pass/fail: exact words weigh most,
  then matching mnemonics, then the longest common run.  Only a byte-identical
  result is ever offered for `--apply`.
* Every candidate is hashed; identical sources are compiled once.  A checkpoint
  file records visited hashes, attempts and the best result so a run can be
  resumed.

Usage
-----
    python decomp/tools/beam_synth.py --address 0x144c20 --source draft.cpp \
        --defsym-file draft.defsyms --depth 3 --beam 6

    python decomp/tools/beam_synth.py --bench report.json --count 10 \
        --drafts decomp/build/call-pipeline/drafts-256 --jobs 8

    python decomp/tools/beam_synth.py ... --apply     # only on an exact match
"""

import argparse
import concurrent.futures
import hashlib
import json
import re
import subprocess
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / 'build'))

from build_function import build  # noqa: E402
from decode import dump  # noqa: E402
from match import Elf  # noqa: E402
import match_lab as lab  # noqa: E402
import match_batch as mb  # noqa: E402

WORK = DECOMP / 'build' / 'beam'
CHECKPOINTS = WORK / 'checkpoints'

KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'do', 'case'}
SCALARS = ('int', 'unsigned int', 'short', 'unsigned short', 'char',
           'unsigned char', 'signed char', 'long', 'unsigned long', 'float',
           'double')


# ---------------------------------------------------------------------------
# structural helpers


def hash_source(text):
    return hashlib.sha256(text.encode('utf-8')).hexdigest()


def split_args(text, start):
    depth = 0
    parts = []
    current = []
    for index in range(start, len(text)):
        char = text[index]
        if char in '([{':
            depth += 1
        elif char in ')]}':
            if depth == 0:
                return parts, index
            depth -= 1
        elif char == ',' and depth == 0:
            parts.append(''.join(current).strip())
            current = []
            continue
        current.append(char)
    tail = ''.join(current).strip()
    if tail:
        parts.append(tail)
    return parts, len(text)


def read_left(text, position):
    """Return (start, operand) for the operand ending before `position`."""
    index = position - 1
    while index >= 0 and text[index] in ' \t':
        index -= 1
    end = index + 1
    depth = 0
    while index >= 0:
        char = text[index]
        if char in ')]':
            depth += 1
        elif char in '([{':
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and char in '+*/%|&^<>=!?:,;{}':
            break
        index -= 1
    start = index + 1
    while start < end and text[start] in ' \t':
        start += 1
    return start, text[start:end].strip()


def read_right(text, position):
    index = position
    while index < len(text) and text[index] in ' \t':
        index += 1
    start = index
    depth = 0
    while index < len(text):
        char = text[index]
        if char in '([{':
            depth += 1
        elif char in ')]}':
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and char in '+*/%|&^<>=!?:,;{}':
            break
        index += 1
    end = index
    while end > start and text[end - 1] in ' \t':
        end -= 1
    return end, text[start:end].strip()


SIMPLE = re.compile(r'^(?:\(\s*(?:unsigned|signed)?\s*\w+\s*\*?\s*\)\s*)?'
                    r'[A-Za-z_]\w*(?:\s*(?:\.|->)\s*[A-Za-z_]\w*|\[[^\]]*\])*$')


def is_simple(operand):
    return bool(operand) and bool(SIMPLE.match(operand))


def statement_lines(text):
    return text.split('\n')


# ---------------------------------------------------------------------------
# transform families


COMMUTATIVE = ('+', '|', '&', '^', '*')


def transform_operand_order(source):
    """Reverse both operands of a commutative operator when both are pure."""
    variants = []
    for operator in COMMUTATIVE:
        for match in re.finditer(re.escape(operator), source):
            position = match.start()
            # Skip assignment-like or double operators.
            previous = source[position - 1:position]
            following = source[position + 1:position + 2]
            if previous in '+-*/%|&^<>=' or following in '=|&':
                continue
            left_start, left = read_left(source, position)
            right_end, right = read_right(source, position + 1)
            if not is_simple(left) or not is_simple(right) or left == right:
                continue
            replacement = '%s %s %s' % (right, operator, left)
            variants.append((source[:left_start] + replacement + source[right_end:],
                             'swap %s' % operator))
    return variants


DECL = re.compile(
    r'^(?P<indent>[ \t]*)(?P<type>(?:unsigned |signed )?(?:int|short|char|long|float|double))'
    r'\s+(?P<name>[A-Za-z_]\w*)\s*;[ \t]*$', re.MULTILINE)


def transform_declaration_placement(source):
    """Move a scalar declaration to just before its first use in the same block."""
    variants = []
    lines = statement_lines(source)
    for index, line in enumerate(lines):
        match = DECL.match(line)
        if not match:
            continue
        name = match.group('name')
        use = re.compile(r'\b%s\b' % re.escape(name))
        first = None
        for later in range(index + 1, min(len(lines), index + 40)):
            if use.search(lines[later]):
                first = later
                break
        if first is None or first == index + 1:
            continue
        candidate = lines[:index] + lines[index + 1:]
        target = first - 1
        candidate.insert(target, line)
        variants.append(('\n'.join(candidate), 'decl-first-use %s' % name))
    return variants


ASSIGN = re.compile(r'^([ \t]*)([A-Za-z_]\w*)\s*=\s*(.+);[ \t]*$')


def transform_ternary(source):
    """if (c) { x = A; } else { x = B; }  ->  x = c ? A : B;"""
    variants = []
    pattern = re.compile(
        r'(?P<indent>[ \t]*)if\s*\((?P<cond>[^()]*(?:\([^()]*\)[^()]*)*)\)\s*\{\s*'
        r'(?P<a>[^{}]*?)\s*\}\s*else\s*\{\s*(?P<b>[^{}]*?)\s*\}', re.DOTALL)
    for match in pattern.finditer(source):
        left = ASSIGN.match(match.group('a').strip())
        right = ASSIGN.match(match.group('b').strip())
        if not left or not right or left.group(2) != right.group(2):
            continue
        if not (is_simple(left.group(3).strip()) or '(' in left.group(3)):
            continue
        text = '%s%s = (%s) ? (%s) : (%s);' % (
            match.group('indent'), left.group(2), match.group('cond').strip(),
            left.group(3).strip(), right.group(3).strip())
        variants.append((source[:match.start()] + text + source[match.end():],
                         'ternary %s' % left.group(2)))
    return variants


def transform_branch_inversion(source):
    variants = []
    pattern = re.compile(
        r'(?P<indent>[ \t]*)if\s*\((?P<cond>[^{}]+?)\)\s*\{\s*(?P<a>[^{}]*?)\s*\}'
        r'\s*else\s*\{\s*(?P<b>[^{}]*?)\s*\}', re.DOTALL)
    for match in pattern.finditer(source):
        condition = match.group('cond').strip()
        negated = condition[1:] if condition.startswith('!') else '!(%s)' % condition
        text = '%sif (%s) {\n%s\n%s}\n%selse {\n%s\n%s}' % (
            match.group('indent'), negated,
            match.group('b'), match.group('indent'), match.group('indent'),
            match.group('a'), match.group('indent'))
        variants.append((source[:match.start()] + text + source[match.end():],
                         'invert-branch'))
    return variants


INDEX = re.compile(r'\b([A-Za-z_]\w*)\s*\[([^\[\]]+)\]')


def transform_array_pointer(source):
    variants = []
    for match in INDEX.finditer(source):
        name, index = match.group(1), match.group(2).strip()
        replacement = '*(%s + (%s))' % (name, index)
        variants.append((source[:match.start()] + replacement + source[match.end():],
                         'index-to-pointer'))
    for match in re.finditer(r'\*\(\s*([A-Za-z_]\w*)\s*\+\s*([^()]+?)\s*\)', source):
        name, index = match.group(1), match.group(2).strip()
        replacement = '%s[%s]' % (name, index)
        variants.append((source[:match.start()] + replacement + source[match.end():],
                         'pointer-to-index'))
    return variants


MUL_POW2 = re.compile(r'\b([A-Za-z_]\w*)\s*\*\s*(2|4|8|16|32|64|128|256)\b')
def transform_shift_forms(source):
    variants = []
    for match in MUL_POW2.finditer(source):
        name, factor = match.group(1), int(match.group(2))
        shift = factor.bit_length() - 1
        replacement = '(%s << %d)' % (name, shift)
        variants.append((source[:match.start()] + replacement + source[match.end():],
                         'mul-to-shift %s' % name))
    for match in re.finditer(r'\b([A-Za-z_]\w*)\s*<<\s*(\d)\b', source):
        name, shift = match.group(1), int(match.group(2))
        if shift > 8:
            continue
        replacement = '(%s * %d)' % (name, 1 << shift)
        variants.append((source[:match.start()] + replacement + source[match.end():],
                         'shift-to-mul %s' % name))
    return variants


def transform_offset_forms(source):
    """Pointer arithmetic on a byte base <-> array subscript form."""
    variants = []
    pattern = re.compile(
        r'\*\(\s*(?P<type>[A-Za-z_][\w ]*?(?:\s*\*)?)\s*\*\s*\)\s*'
        r'\(\s*\(\s*(?P<base>[A-Za-z_]\w*)\s*\+\s*(?P<offset>0x[0-9a-fA-F]+)\s*\)\s*\)')
    sizes = {'unsigned int': 4, 'int': 4, 'float': 4, 'unsigned short': 2,
             'short': 2, 'unsigned char': 1, 'char': 1, 'unsigned long': 8,
             'long': 8}
    for match in pattern.finditer(source):
        spelling = ' '.join(match.group('type').split())
        size = sizes.get(spelling)
        offset = int(match.group('offset'), 16)
        if not size or offset % size:
            continue
        replacement = '((%s*)%s)[%d]' % (spelling, match.group('base'), offset // size)
        variants.append((source[:match.start()] + replacement + source[match.end():],
                         'offset-to-index'))
    for match in re.finditer(r'\(\(\s*([A-Za-z_][\w ]*?)\s*\*\s*\)\s*([A-Za-z_]\w*)\)'
                             r'\s*\[\s*(\d+)\s*\]', source):
        spelling, base, index = match.group(1), match.group(2), int(match.group(3))
        size = sizes.get(' '.join(spelling.split()))
        if not size:
            continue
        replacement = '*(%s *)((char*)%s + 0x%x)' % (spelling, base, index * size)
        variants.append((source[:match.start()] + replacement + source[match.end():],
                         'index-to-offset'))
    return variants


BASE_ACCESS = re.compile(r'\(\(\s*char\s*\*\s*\)\s*([A-Za-z_]\w*)\s*\+')


def transform_base_pointer(source):
    """Introduce a single char* base local for repeated `(char*)x + offset` uses."""
    names = {}
    for match in BASE_ACCESS.finditer(source):
        names[match.group(1)] = names.get(match.group(1), 0) + 1
    variants = []
    for name, count in names.items():
        if count < 2:
            continue
        local = '%s_bytes' % name
        body = source.replace('(char*)%s' % name, local).replace(
            '(char *)%s' % name, local)
        marker = re.search(r'^[ \t]*unsigned int\* %s = \(unsigned int\*\)this;\n'
                           % re.escape(name), body, re.MULTILINE)
        if marker:
            insert = marker.end()
        else:
            brace = body.find('{')
            if brace < 0:
                continue
            insert = body.find('\n', brace) + 1
        body = body[:insert] + '  unsigned char* %s = (unsigned char*)%s;\n' % (
            local, name) + body[insert:]
        variants.append((body, 'base-pointer %s' % name))
    return variants


def matching_brace(text, start):
    depth = 0
    for index in range(start, len(text)):
        if text[index] == '{':
            depth += 1
        elif text[index] == '}':
            depth -= 1
            if depth == 0:
                return index
    return -1


FOR_HEADER = re.compile(r'(?P<indent>[ \t]*)for\s*\((?P<init>[^;]*);(?P<cond>[^;]*);'
                        r'(?P<inc>[^)]*)\)\s*\{')


def transform_loop_forms(source):
    """for <-> while, and return-ternary, using brace matching."""
    variants = []
    for match in FOR_HEADER.finditer(source):
        brace = match.end() - 1
        end = matching_brace(source, brace)
        if end < 0:
            continue
        body = source[brace + 1:end]
        if re.search(r'\bcontinue\b', body):
            continue
        indent = match.group('indent')
        init = match.group('init').strip()
        cond = match.group('cond').strip()
        inc = match.group('inc').strip()
        header = ''
        if init:
            header += '%s%s;\n' % (indent, init)
        header += '%swhile (%s) {' % (indent, cond or '1')
        text = '%s\n%s\n' % (body.rstrip('\n'), ('%s    %s;' % (indent, inc)) if inc else '')
        replacement = header + text + '\n%s}' % indent
        variants.append((source[:match.start()] + replacement + source[end + 1:],
                         'for-to-while'))
    for match in re.finditer(r'(?P<indent>[ \t]*)while\s*\((?P<cond>[^{}]*)\)\s*\{', source):
        brace = match.end() - 1
        end = matching_brace(source, brace)
        if end < 0:
            continue
        indent = match.group('indent')
        replacement = '%sfor (; %s; ) {' % (indent, match.group('cond').strip())
        variants.append((source[:match.start()] + replacement + source[brace:],
                         'while-to-for'))
    return variants


RETURN_TERNARY = re.compile(
    r'(?P<indent>[ \t]*)if\s*\((?P<cond>[^{}]+?)\)\s*\{\s*return\s+(?P<a>[^;{}]+);\s*\}'
    r'\s*return\s+(?P<b>[^;{}]+);', re.DOTALL)


def transform_return_ternary(source):
    variants = []
    for match in RETURN_TERNARY.finditer(source):
        text = '%sreturn (%s) ? (%s) : (%s);' % (
            match.group('indent'), match.group('cond').strip(),
            match.group('a').strip(), match.group('b').strip())
        variants.append((source[:match.start()] + text + source[match.end():],
                         'return-ternary'))
    return variants


SCALAR_INIT = re.compile(
    r'^(?P<indent>[ \t]*)(?P<type>(?:unsigned |signed )?(?:int|short|char|long))'
    r'\s+(?P<name>[A-Za-z_]\w*)\s*=\s*(?P<expr>[^;]+);[ \t]*$', re.MULTILINE)


def transform_temp_elimination(source):
    """Inline a scalar temporary that is pure and read exactly once."""
    variants = []
    for match in SCALAR_INIT.finditer(source):
        name = match.group('name')
        expression = match.group('expr').strip()
        if re.search(r'[A-Za-z_]\w*\s*\(', expression):
            continue          # calls are not pure
        if any(operator in expression for operator in ('++', '--', '=')):
            continue
        after = source[match.end():]
        uses = list(re.finditer(r'\b%s\b' % re.escape(name), after))
        if len(uses) != 1:
            continue
        # The single use must not be an assignment target.
        tail = after[uses[0].end():].lstrip()
        if tail.startswith('=') and not tail.startswith('=='):
            continue
        spliced = after[:uses[0].start()] + '(%s)' % expression + after[uses[0].end():]
        candidate = source[:match.start()] + spliced
        variants.append((candidate, 'temp-eliminate %s' % name))
    return variants


MIRROR = {'<': '>', '>': '<', '<=': '>=', '>=': '<=', '==': '==', '!=': '!='}
COMPARE = re.compile(
    r'(?P<left>[A-Za-z_]\w*(?:\[[^\]]*\])?|\d+|0x[0-9a-fA-F]+)\s*'
    r'(?P<op><=|>=|==|!=|<|>)\s*'
    r'(?P<right>[A-Za-z_]\w*(?:\[[^\]]*\])?|\d+|0x[0-9a-fA-F]+)')


def transform_comparisons(source):
    """Mirror a comparison's operands, and collapse comparisons with zero."""
    variants = []
    for match in COMPARE.finditer(source):
        left, operator, right = match.group('left'), match.group('op'), match.group('right')
        if left == right:
            continue
        replacement = '%s %s %s' % (right, MIRROR[operator], left)
        variants.append((source[:match.start()] + replacement + source[match.end():],
                         'mirror %s' % operator))
    for match in re.finditer(r'if\s*\(\s*([A-Za-z_]\w*)\s*(==|!=)\s*0\s*\)', source):
        name, operator = match.group(1), match.group(2)
        condition = '!%s' % name if operator == '==' else name
        variants.append((source[:match.start()] + 'if (%s)' % condition
                         + source[match.end():], 'compare-zero %s' % name))
    for match in re.finditer(r'if\s*\(\s*!(?!!)\s*([A-Za-z_]\w*)\s*\)', source):
        name = match.group(1)
        variants.append((source[:match.start()] + 'if (%s == 0)' % name
                         + source[match.end():], 'negate-condition %s' % name))
    return variants


OFFSET_USE = re.compile(r'\(\s*\(\s*char\s*\*\s*\)\s*([A-Za-z_]\w*)\s*\+\s*'
                        r'(0x[0-9a-fA-F]+)\s*\)')


def transform_temp_introduce(source):
    """Introduce a byte-pointer temporary for a repeated constant offset."""
    counts = {}
    for match in OFFSET_USE.finditer(source):
        key = (match.group(1), match.group(2))
        counts[key] = counts.get(key, 0) + 1
    variants = []
    for (base, offset), count in counts.items():
        if count < 2:
            continue
        local = '%s_p%s' % (base, offset[2:])
        body = source.replace('(char*)%s + %s' % (base, offset), local)
        body = body.replace('(char *)%s + %s' % (base, offset), local)
        brace = body.find('{')
        if brace < 0:
            continue
        insert = body.find('\n', brace) + 1
        declaration = ('  unsigned char* %s = (unsigned char*)%s + %s;\n'
                       % (local, base, offset))
        body = body[:insert] + declaration + body[insert:]
        variants.append((body, 'temp-introduce %s' % local))
    return variants


TRANSFORMS = (
    ('operand-order', transform_operand_order),
    ('decl-placement', transform_declaration_placement),
    ('ternary', transform_ternary),
    ('branch-inversion', transform_branch_inversion),
    ('array-pointer', transform_array_pointer),
    ('shift-forms', transform_shift_forms),
    ('offset-forms', transform_offset_forms),
    ('base-pointer', transform_base_pointer),
    ('loop-forms', transform_loop_forms),
    ('return-ternary', transform_return_ternary),
    ('temp-elimination', transform_temp_elimination),
    ('comparisons', transform_comparisons),
    ('temp-introduce', transform_temp_introduce),
)


def generate(source, limit_per_family=6):
    variants = []
    seen = {hash_source(source)}
    for label, function in TRANSFORMS:
        try:
            produced = function(source)
        except Exception:  # noqa: BLE001
            continue
        for text, note in produced[:limit_per_family]:
            digest = hash_source(text)
            if digest in seen:
                continue
            seen.add(digest)
            variants.append((text, '%s: %s' % (label, note)))
    # Reuse the proven catalogue: every single match_lab transform is a
    # deterministic, safe variant of its own.
    for name, _ in lab.TRANSFORMS:
        try:
            text, _defsyms = lab.apply_transforms(source, (name,))
        except Exception:  # noqa: BLE001
            continue
        if text == source:
            continue
        digest = hash_source(text)
        if digest in seen:
            continue
        seen.add(digest)
        variants.append((text, 'matchlab: %s' % name))
    return variants


# ---------------------------------------------------------------------------
# compile and score


def compile_candidate(source_path, entry, work, toolchain, optim, defsyms):
    address = int(entry['address'], 16)
    size = int(entry['size'])
    out = work / 'candidate.elf'
    try:
        build(lab.TOOLCHAINS[toolchain], lab.LINKER, source_path, out,
              hex(address), entry['symbol'], optim,
              extra_flags=('-sdatathreshold', '0', '-I' + str(DECOMP / 'src')),
              defsyms=defsyms, diagnostics=subprocess.DEVNULL)
        candidate = Elf(str(out))
        available = lab.executable_available(candidate, address)
        count = min(size, available) & ~3
        if count <= 0:
            return None
        actual = candidate.code(address, count)
        expected = Elf(str(lab.ELF_PATH)).code(address, size)[:count]
    except Exception:  # noqa: BLE001
        return None
    if count == size and actual == expected:
        return {'ok': True, 'score': 10 ** 9, 'diff': 0,
                'actual': actual, 'expected': expected}
    words = count // 4
    exact = 0
    opcode = 0
    run = 0
    best_run = 0
    first = words
    for index, i in enumerate(range(0, count, 4)):
        a = actual[i:i + 4]
        b = expected[i:i + 4]
        if a == b:
            exact += 1
            run += 1
            best_run = max(best_run, run)
            continue
        if first == words:
            first = index
        run = 0
        if dump(a.hex()).split('  ', 1)[-1].split(None, 1)[0] == \
                dump(b.hex()).split('  ', 1)[-1].split(None, 1)[0]:
            opcode += 1
    diff = (size - count) // 4 + (words - exact)
    score = exact * 8 + opcode * 2 + best_run * 4 + first * 3
    return {'ok': False, 'score': score, 'diff': diff, 'exact': exact,
            'opcode': opcode, 'run': best_run, 'first': first, 'words': words,
            'actual': actual, 'expected': expected}


def score_candidates(items, entry, toolchain, optim, defsyms, jobs):
    results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        futures = []
        for text, label, digest in items:
            folder = WORK / ('0x%x' % int(entry['address'], 16)) / digest[:12]
            folder.mkdir(parents=True, exist_ok=True)
            path = folder / 'source.cpp'
            path.write_text(text, encoding='utf-8')
            futures.append((text, label, digest, path, folder))
        def run(item):
            text, label, digest, path, folder = item
            outcome = compile_candidate(path, entry, folder, toolchain, optim, defsyms)
            if outcome is None:
                return None
            outcome.update({'text': text, 'label': label, 'digest': digest})
            return outcome
        for outcome in pool.map(run, futures):
            if outcome is not None:
                results.append(outcome)
    return results


# ---------------------------------------------------------------------------
# search


def load_checkpoint(address):
    path = CHECKPOINTS / ('0x%x.json' % address)
    if not path.exists():
        return {'visited': [], 'attempts': 0, 'best': None}
    return json.loads(path.read_text(encoding='utf-8'))


def save_checkpoint(address, state):
    CHECKPOINTS.mkdir(parents=True, exist_ok=True)
    (CHECKPOINTS / ('0x%x.json' % address)).write_text(
        json.dumps(state, indent=1) + '\n', encoding='utf-8')


def search(address, source_text, defsyms, args):
    retail = json.loads(lab.RETAIL.read_text(encoding='utf-8'))
    entry = mb.load_entry(retail, address)
    if entry is None:
        return None
    state = load_checkpoint(address)
    if args.fresh:
        state = {'visited': [], 'attempts': 0, 'best': None}
    visited = set(state.get('visited') or [])
    attempts = state.get('attempts', 0)
    best = state.get('best')
    started = time.time()

    frontier = [(source_text, 'base', hash_source(source_text))]
    visited.add(frontier[0][2])
    base_results = score_candidates(frontier, entry, args.toolchain, args.opt,
                                    defsyms, args.jobs)
    if base_results:
        base = base_results[0]
        attempts += 1
        if best is None or base['score'] > best.get('score', -1):
            best = {key: base.get(key) for key in
                    ('score', 'diff', 'label', 'digest', 'exact', 'opcode', 'run')}
        if base['ok']:
            state.update({'best': best, 'attempts': attempts})
            save_checkpoint(address, state)
            return {'address': entry['address'], 'name': entry['retail_name'],
                    'size': entry['size'], 'attempts': attempts,
                    'seconds': round(time.time() - started, 1), 'best': best,
                    'exact': True,
                    'source': WORK / ('0x%x' % address) / best['digest'][:12] / 'source.cpp'}
    for depth in range(args.depth):
        generated = []
        for text, _, _ in frontier:
            for variant, label in generate(text, args.per_family):
                digest = hash_source(variant)
                if digest in visited:
                    continue
                visited.add(digest)
                generated.append((variant, label, digest))
        if not generated:
            break
        generated = generated[:max(0, args.max_attempts - attempts)]
        if not generated:
            break
        attempts += len(generated)
        results = score_candidates(generated, entry, args.toolchain, args.opt,
                                   defsyms, args.jobs)
        results.sort(key=lambda item: (-item['score'], item['diff']))
        if results:
            if best is None or results[0]['score'] > best.get('score', -1):
                best = {key: results[0].get(key) for key in
                        ('score', 'diff', 'label', 'digest', 'exact', 'opcode', 'run')}
            if results[0]['ok']:
                break
            frontier = [(item['text'], item['label'], item['digest'])
                        for item in results[:args.beam]]
        else:
            frontier = []
        state.update({'visited': sorted(visited), 'attempts': attempts, 'best': best})
        save_checkpoint(address, state)
        if args.verbose:
            print('  depth %d: %d candidates, best diff %s' % (
                depth + 1, len(generated), best and best.get('diff')))

    exact_result = None
    if best and best.get('diff') == 0:
        folder = WORK / ('0x%x' % address) / best['digest'][:12]
        exact_result = folder / 'source.cpp'
    elapsed = time.time() - started
    return {'address': entry['address'], 'name': entry['retail_name'],
            'size': entry['size'], 'attempts': attempts, 'seconds': round(elapsed, 1),
            'best': best, 'exact': bool(exact_result), 'source': exact_result}


def benchmark(args):
    report = json.loads(args.bench.read_text(encoding='utf-8'))
    rows = [row for row in report if not row.get('ok')]
    rows.sort(key=lambda row: row.get('diff', 1 << 30))
    rows = rows[args.skip:args.skip + args.count]
    summary = []
    for row in rows:
        address = int(row['address'], 16)
        source = args.drafts / ('0x%x.cpp' % address)
        if not source.exists():
            continue
        defsyms = ()
        side = source.with_suffix('.defsyms')
        if side.exists():
            defsyms = tuple(line.strip() for line in
                            side.read_text(encoding='utf-8').splitlines() if line.strip())
        text, extra = lab.apply_transforms(
            source.read_text(encoding='utf-8'),
            tuple(row['label'].split('+')) if row.get('label') not in (None, 'base')
            else ('addr-symbols', 'float-literals'))
        defsyms += tuple(extra)
        if row.get('toolchain'):
            args.toolchain = row['toolchain']
        if row.get('opt'):
            args.opt = row['opt']
        print('%s %s (diff %s)' % (row['address'], row.get('name', ''), row.get('diff')))
        result = search(address, text, defsyms, args)
        if result:
            summary.append(result)
            print('  best diff %s after %d attempts (%.1fs)' % (
                result['best'] and result['best'].get('diff'), result['attempts'],
                result['seconds']))
    output = WORK / 'benchmark.json'
    output.write_text(json.dumps(summary, indent=1, default=str) + '\n',
                      encoding='utf-8')
    exact = [row for row in summary if row['exact']]
    print('\nbenchmark: %d functions, %d exact, %d attempts, %.1fs' % (
        len(summary), len(exact), sum(row['attempts'] for row in summary),
        sum(row['seconds'] for row in summary)))
    print('wrote', output)
    return 0


def sweep(args):
    folder = args.sweep
    summary = []
    for source in sorted(folder.glob('0x*.cpp')):
        address = int(source.stem, 16)
        defsyms = ()
        side = source.with_suffix('.defsyms')
        if side.exists():
            defsyms = tuple(line.strip() for line in
                            side.read_text(encoding='utf-8').splitlines() if line.strip())
        base_transforms = tuple(args.transform) if args.transform else (
            'addr-symbols', 'float-literals')
        text, extra = lab.apply_transforms(source.read_text(encoding='utf-8'),
                                           base_transforms)
        defsyms += tuple(extra)
        result = search(address, text, defsyms, args)
        if result is None:
            continue
        summary.append(result)
        print('%s %5d attempts %3d best %s%s' % (
            result['address'], result['size'], result['attempts'],
            result['best'] and result['best'].get('diff'),
            ' EXACT' if result['exact'] else ''))
        if result['exact'] and args.apply:
            retail = json.loads(lab.RETAIL.read_text(encoding='utf-8'))
            entry = mb.load_entry(retail, address)
            match = next(f for f in retail['functions']
                         if int(f['address'], 16) == address)
            lab.apply_match(entry, {'source': str(result['source']),
                                    'toolchain': args.toolchain, 'opt': args.opt,
                                    'defsyms': defsyms}, match['names'][0])
    output = WORK / 'sweep.json'
    output.write_text(json.dumps(summary, indent=1, default=str) + '\n', encoding='utf-8')
    exact = [row for row in summary if row['exact']]
    print('sweep: %d functions, %d exact, %d attempts' % (
        len(summary), len(exact), sum(row['attempts'] for row in summary)))
    print('wrote', output)
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--address')
    parser.add_argument('--source', type=Path)
    parser.add_argument('--defsym-file', type=Path)
    parser.add_argument('--transform', action='append', default=[],
                        help='base transform (repeatable); defaults to addr-symbols + float-literals')
    parser.add_argument('--toolchain', default='3.0')
    parser.add_argument('--opt', default='-O3')
    parser.add_argument('--depth', type=int, default=3)
    parser.add_argument('--beam', type=int, default=6)
    parser.add_argument('--per-family', type=int, default=6)
    parser.add_argument('--max-attempts', type=int, default=300)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--apply', action='store_true')
    parser.add_argument('--verbose', action='store_true')
    parser.add_argument('--bench', type=Path)
    parser.add_argument('--sweep', type=Path,
                        help='run the search over every draft in this directory')
    parser.add_argument('--drafts', type=Path)
    parser.add_argument('--count', type=int, default=10)
    parser.add_argument('--skip', type=int, default=0)
    parser.add_argument('--fresh', action='store_true')
    args = parser.parse_args(argv)
    WORK.mkdir(parents=True, exist_ok=True)

    if args.bench:
        if not args.drafts:
            parser.error('--bench needs --drafts')
        return benchmark(args)

    if args.sweep:
        return sweep(args)

    if not (args.address and args.source):
        parser.error('--address and --source are required')
    address = int(args.address, 16)
    defsyms = ()
    if args.defsym_file:
        defsyms = tuple(line.strip() for line in
                        args.defsym_file.read_text(encoding='utf-8').splitlines()
                        if line.strip())
    base_transforms = tuple(args.transform) if args.transform else (
        'addr-symbols', 'float-literals')
    text, extra = lab.apply_transforms(args.source.read_text(encoding='utf-8'),
                                       base_transforms)
    defsyms += tuple(extra)
    result = search(address, text, defsyms, args)
    if result is None:
        return 2
    print('%s %s' % (result['address'], result['name']))
    print('attempts %d in %.1fs' % (result['attempts'], result['seconds']))
    print('best: diff %s (%s)' % (
        result['best'] and result['best'].get('diff'),
        result['best'] and result['best'].get('label')))
    if result['exact']:
        print('EXACT MATCH:', result['source'])
        if args.apply:
            retail = json.loads(lab.RETAIL.read_text(encoding='utf-8'))
            entry = mb.load_entry(retail, address)
            match = next(f for f in retail['functions']
                         if int(f['address'], 16) == address)
            lab.apply_match(entry, {'source': str(result['source']),
                                    'toolchain': args.toolchain, 'opt': args.opt,
                                    'defsyms': defsyms}, match['names'][0])
        return 0
    return 1


if __name__ == '__main__':
    raise SystemExit(main())
