#!/usr/bin/env python3
"""Near-miss shuffler: a C++-tolerant source permuter scored on retail bytes.

decomp-permuter needs pycparser-clean C, and our drafts are CodeWarrior C++
(classes, inline members, `asm` blocks, `extern "C"`).  This tool works on the
text instead.  It finds the target function (and, optionally, the static
inline helpers in the same file), generates semantics-preserving rewrites,
builds every candidate with the draft's own build.py CONFIG through
workbench.build_score, and keeps whatever lowers the retail word diff.

Rewrites (each one has closed a real function in this corpus; see TOOLS.md):

    stmt_move    move a simple statement within its run of statements
    decl_move    move a local declaration within its declaration run
                 (s-register / FPU colouring follows declaration order)
    commute      swap the operands of + * & | == != (simple operands only)
    cmp_const    x > 5  <->  x >= 6,  x < 5 <-> x <= 4
    truth        if (x) <-> if (x != 0),  if (x == 0) <-> if (!x)
    incdec       x++  <->  ++x  <->  x += 1
    sign         int <-> unsigned int, char <-> unsigned char, short <-> unsigned short
    temp         hoist a member / array read into a __typeof__ temporary
    temp_expr    hoist `a OP b` into a temporary, in place or declared at the top
    split_init   `T x = e;` -> `T x;` ... `x = e;` after the declarations
    if_swap      if (c) {A} else {B}  ->  if (!(c)) {B} else {A}
    ternary      x = c ? a : b;  <->  if (c) x = a; else x = b;
    scope        wrap 1-3 statements in their own { } block
    index_cast   a[i] -> a[(int)i]
    barrier      put an independent statement between a member store and its reread
                 (forces the reload), or pull them together (forwards the store)

Search: first every single rewrite of the base (best-first hill climb, repeated
from each improvement), then a random walk that stacks 1-3 rewrites on the
current best and its equal-score plateau.  `//@PERM` ... `//@ENDPERM` marks a
region whose statement lines are also tried in every order (like
build/group2/perm.py), up to --perm-limit orders.

Single target (any directory with a scaffold-style build.py):

    python -B tools/shuffle.py run build/group3/1d80b0 --minutes 10 --jobs 6
    python -B tools/shuffle.py run 0x1d80b0            # finds build/*/1d80b0/build.py

    python -B tools/shuffle.py run --source x.cpp --defs x.defs --address 0x12de60

Batch over the near-miss ledgers (every unmatched line with "N words"):

    python -B tools/shuffle.py batch --max-words 40 --minutes 5 --jobs 6
    python -B tools/shuffle.py batch --ledger build/group2/near-misses.txt --dry-run

Output goes to build/shuffle/<addr>/: best.cpp, best.diff (unified diff from
the base), result.json (score, trail of rewrites) and log.txt.  The batch
writes build/shuffle/summary.md.  Nothing under src/ or config/ is touched;
register a 0-word result the usual way (finalize.py / fin2.py).
"""

from __future__ import annotations

import argparse
import difflib
import hashlib
import itertools
import json
import queue
import random
import re
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor, FIRST_COMPLETED, wait
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
OUT = BUILD / 'shuffle'
sys.path.insert(0, str(TOOLS))

import workbench as wb  # noqa: E402

INF = 10 ** 9

# ---------------------------------------------------------------------------
# target loading


def load_build_py(path):
    """Return (source, config, address) from a scaffold-style build.py."""
    path = Path(path).resolve()
    text = path.read_text(encoding='utf-8')
    head = text.split('function =')[0]
    namespace = {'__file__': str(path), '__name__': 'shuffle_target'}
    exec(compile(head, str(path), 'exec'), namespace)  # noqa: S102
    match = re.search(r"wb\.resolve\(\s*['\"](0x[0-9a-fA-F]+|[\w:]+)['\"]", text)
    if not match:
        raise SystemExit('%s: no wb.resolve(...) address' % path)
    return Path(namespace['SOURCE']), dict(namespace['CONFIG']), match.group(1)


def find_build_dir(address):
    """Locate build/<anything>/<addr>/build.py for an address."""
    value = wb.parse_int(address)
    name = '%x' % value
    hits = sorted(BUILD.glob('*/%s/build.py' % name)) + \
        sorted(BUILD.glob('*/*/%s/build.py' % name))
    hits = [hit for hit in hits if 'shuffle' not in hit.parts]
    if not hits:
        return None
    # prefer the most recently edited draft
    return max(hits, key=lambda item: item.stat().st_mtime)


def config_from_defs(address, defs_path=None, gp='0x4b8a70'):
    config = wb.default_config()
    config['compiler'] = str(config['compiler'])
    if defs_path and Path(defs_path).exists():
        defsyms = []
        for line in Path(defs_path).read_text(encoding='utf-8').splitlines():
            line = line.strip()
            if line and not line.startswith('#') and '=' in line:
                defsyms.append(line)
        config['defsyms'] = defsyms
    config['gp'] = gp
    return config


class Target:
    def __init__(self, source, config, address, label=None):
        self.source = Path(source).resolve()
        self.config = dict(config)
        self.function = wb.resolve(address, quiet=True)
        self.address = int(self.function['address'])
        self.label = label or self.function.get('name') or hex(self.address)
        flags = list(self.config.get('flags') or [])
        # Candidates are compiled from a scratch directory: keep the draft's
        # own folder (and its parent) on the include path.
        flags += ['-I%s' % self.source.parent, '-I%s' % self.source.parent.parent]
        self.config['flags'] = flags
        self.text = self.source.read_text(encoding='utf-8')


# ---------------------------------------------------------------------------
# lexical helpers


def mask(text):
    """Blank out comments, string/char contents and preprocessor lines."""
    out = list(text)
    i, n = 0, len(text)
    line_start = True
    while i < n:
        c = text[i]
        if line_start and c in ' \t':
            i += 1
            continue
        if line_start and c == '#':
            j = text.find('\n', i)
            j = n if j < 0 else j
            while j > i and text[j - 1] == '\\' and j < n:
                j = text.find('\n', j + 1)
                j = n if j < 0 else j
            for k in range(i, j):
                out[k] = ' '
            i = j
            continue
        line_start = c == '\n'
        if text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
            for k in range(i, j):
                out[k] = ' '
            i = j
            continue
        if text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != '\n':
                    out[k] = ' '
            i = j
            continue
        if c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                if text[j] == '\\':
                    j += 1
                j += 1
            for k in range(i + 1, min(j, n)):
                if out[k] != '\n':
                    out[k] = ' '
            i = j + 1
            continue
        i += 1
    return ''.join(out)


def matching_brace(masked, open_index):
    depth = 0
    for index in range(open_index, len(masked)):
        char = masked[index]
        if char == '{':
            depth += 1
        elif char == '}':
            depth -= 1
            if depth == 0:
                return index
    return -1


AGGREGATE = re.compile(r'\b(struct|class|union|enum|namespace)\b')
NAME_BEFORE_PAREN = re.compile(r'([A-Za-z_~][\w:~]*)\s*\(')


def find_functions(masked):
    """Top-level function bodies: dicts with name, inline, open, close."""
    found = []
    boundary = 0
    index = 0
    n = len(masked)
    while index < n:
        char = masked[index]
        if char in ';}':
            boundary = index + 1
        elif char == '{':
            header = masked[boundary:index]
            if re.search(r'extern\s+"\s*"\s*$', header) or \
                    re.search(r'extern\s+"[^"]*"\s*$', header):
                boundary = index + 1          # extern "C" { ... } is transparent
                index += 1
                continue
            close = matching_brace(masked, index)
            if close < 0:
                break
            before_paren = header.split('(')[0]
            if '(' in header and not AGGREGATE.search(before_paren) and \
                    not header.rstrip().endswith('='):
                match = NAME_BEFORE_PAREN.search(header)
                if match:
                    found.append({
                        'name': match.group(1),
                        'base': match.group(1).split('::')[-1],
                        'inline': bool(re.search(r'\binline\b', header)),
                        'header': boundary,
                        'open': index,
                        'close': close,
                    })
            index = close + 1
            boundary = index
            continue
        index += 1
    return found


CONTROL = re.compile(r'^\s*(if|for|while|do|switch|case|default|return|break|'
                     r'continue|goto|else|asm|__asm)\b')
TYPE_WORDS = ('unsigned', 'signed', 'int', 'char', 'short', 'long', 'float',
              'double', 'void', 'const', 'volatile', 'static', 'register',
              'bool', 'struct', 'class', 'union')
DECL = re.compile(
    r'^\s*((?:const|volatile|static|register|unsigned|signed|struct|class|union)\s+)*'
    r'[A-Za-z_][\w:]*(?:<[^;]*>)?'
    r'(?:\s+(?:int|char|short|long|const|volatile))*'
    r'[\s\*&]+(?:const\s+)?\**\s*[A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;\s*$')
NOT_DECL_START = ('return', 'delete', 'goto', 'else', 'case', 'throw', 'new')


class Line:
    __slots__ = ('start', 'end', 'text', 'masked', 'depth', 'kind')

    def __init__(self, start, end, text, masked, depth):
        self.start, self.end = start, end
        self.text, self.masked, self.depth = text, masked, depth
        self.kind = classify(masked)


def classify(masked):
    stripped = masked.strip()
    if not stripped:
        return 'blank'
    if '{' in stripped or '}' in stripped:
        return 'brace'
    if re.match(r'^[A-Za-z_]\w*\s*:(?!:)', stripped) and not stripped.startswith(('default', 'case')):
        return 'label'
    if CONTROL.match(stripped):
        return 'control'
    if not stripped.endswith(';'):
        return 'open'          # multi-line statement or braceless header
    first = stripped.split()[0]
    if first not in NOT_DECL_START and DECL.match(stripped):
        return 'decl'
    return 'stmt'


def body_lines(text, masked, func):
    """Lines strictly inside the function braces, with brace depth."""
    lines = []
    start = text.index('\n', func['open']) + 1 if '\n' in text[func['open']:func['close']] else func['open'] + 1
    depth = 1
    position = start
    while position < func['close']:
        end = text.find('\n', position)
        if end < 0 or end > func['close']:
            end = func['close']
        else:
            end += 1
        segment_masked = masked[position:end]
        line_depth = depth
        stripped = segment_masked.strip()
        if stripped.startswith('}'):
            line_depth -= 1
        if position < func['close']:
            lines.append(Line(position, end, text[position:end], segment_masked, line_depth))
        depth += segment_masked.count('{') - segment_masked.count('}')
        position = end
    return lines


# ---------------------------------------------------------------------------
# rewrite generators.  Each returns a list of (label, [(start, end, new), ...])


def runs(lines, kinds):
    """Maximal same-depth runs of lines whose kind is in kinds (blanks skipped)."""
    result = []
    current = []

    def flush():
        if len(current) >= 2:
            result.append(list(current))
        current.clear()

    previous = None
    for line in lines:
        if line.kind == 'blank':
            continue
        braceless_body = previous is not None and previous.kind in ('control', 'open') and \
            not previous.masked.rstrip().endswith((';', '{', ':'))
        if line.kind in kinds and not braceless_body and \
                (not current or current[0].depth == line.depth):
            current.append(line)
        else:
            flush()
            if line.kind in kinds and not braceless_body:
                current.append(line)
        previous = line
    flush()
    return result


def move_edits(run, tag):
    edits = []
    span_start, span_end = run[0].start, run[-1].end
    for i, j in itertools.permutations(range(len(run)), 2):
        order = list(range(len(run)))
        item = order.pop(i)
        order.insert(j, item)
        pieces = []
        for k, original in enumerate(run):
            # keep blank lines/comments between run members attached to the slot
            pieces.append(run[order[k]].text)
        new = ''.join(pieces)
        old_text_between = any(run[k].end != run[k + 1].start for k in range(len(run) - 1))
        if old_text_between:
            # rebuild slot by slot, leaving gap text where it was
            new_parts = []
            for k in range(len(run)):
                new_parts.append((run[k].start, run[k].end, run[order[k]].text))
            label = '%s %s -> %d' % (tag, run[i].text.strip()[:48], j - i)
            edits.append((label, new_parts))
            continue
        label = '%s %s -> %d' % (tag, run[i].text.strip()[:48], j - i)
        edits.append((label, [(span_start, span_end, new)]))
    return edits


def gen_stmt_move(ctx):
    edits = []
    for run in runs(ctx.lines, ('stmt',)):
        edits += move_edits(run[:8], 'stmt_move')
    return edits


def gen_decl_move(ctx):
    edits = []
    for run in runs(ctx.lines, ('decl',)):
        edits += move_edits(run[:8], 'decl_move')
    return edits


ATOM = r'(?:[A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*|\[[^\[\]]*\])*|\d[\w.]*)'
ATOM_RE = re.compile(ATOM)


def prev_token(masked, index):
    j = index - 1
    while j >= 0 and masked[j] in ' \t\r\n':
        j -= 1
    if j < 0:
        return ''
    if masked[j].isalnum() or masked[j] == '_':
        k = j
        while k >= 0 and (masked[k].isalnum() or masked[k] == '_'):
            k -= 1
        return masked[k + 1:j + 1]
    return masked[max(0, j - 1):j + 1] if masked[j - 1:j + 1] in (
        '->', '==', '!=', '<=', '>=', '&&', '||', '<<', '>>', '+=', '-=', '*=', '|=', '&=') \
        else masked[j]


def next_token(masked, index):
    j = index
    while j < len(masked) and masked[j] in ' \t\r\n':
        j += 1
    if j >= len(masked):
        return ''
    two = masked[j:j + 2]
    if two in ('==', '!=', '<=', '>=', '&&', '||', '<<', '>>', '->', '++', '--'):
        return two
    return masked[j]


COMMUTE = {
    # operator: (allowed previous tokens, allowed next tokens)
    '+': ({'(', '=', ',', '[', '?', ':', 'return', '<', '>', '<=', '>=', '==', '!=',
           '&&', '||', '&', '|', '^', '<<', '>>', '+=', '-=', '*=', '|=', '&='},
          {')', ';', ',', ']', '?', ':', '<', '>', '<=', '>=', '==', '!=', '&&',
           '||', '&', '|', '^', '<<', '>>'}),
    '*': ({'(', '=', ',', '[', '?', ':', 'return', '<', '>', '<=', '>=', '==', '!=',
           '&&', '||', '+', '-', '+=', '-=', '*=', '&', '|'},
          {')', ';', ',', ']', '?', ':', '<', '>', '<=', '>=', '==', '!=', '&&',
           '||', '+', '-', '&', '|', '^'}),
    '==': ({'(', '=', ',', 'return', '&&', '||', '?'}, {')', ';', ',', '?', '&&', '||'}),
    '!=': ({'(', '=', ',', 'return', '&&', '||', '?'}, {')', ';', ',', '?', '&&', '||'}),
    '&': ({'(', '=', ',', 'return', '&&', '||'}, {')', ';', ',', '&&', '||', '?'}),
    '|': ({'(', '=', ',', 'return', '|='}, {')', ';', ',', '?'}),
}
BINOP = re.compile(r'(%s)(\s*)(\+(?![+=])|\*(?!=)|==|!=|&(?![&=])|\|(?![|=]))(\s*)(%s)'
                   % (ATOM, ATOM))


def gen_commute(ctx):
    edits = []
    masked = ctx.masked
    for match in BINOP.finditer(masked, ctx.body_start, ctx.body_end):
        op = match.group(3)
        left_start = match.start(1)
        # reject partial atoms (x in p->x, b in a.b, 2 in 1.2)
        if left_start > 0 and (masked[left_start - 1].isalnum() or masked[left_start - 1] in '_.>'):
            if not (masked[left_start - 1] == '>' and masked[left_start - 2:left_start] != '->'):
                continue
        before = prev_token(masked, left_start)
        after = next_token(masked, match.end(5))
        if op in ('+', '-') and before == '-':
            continue
        allowed_before, allowed_after = COMMUTE[op]
        if before not in allowed_before or after not in allowed_after:
            continue
        if masked[match.end(5):match.end(5) + 1] == '(':
            continue
        left, right = match.group(1), match.group(5)
        if left == right:
            continue
        new = right + match.group(2) + op + match.group(4) + left
        edits.append(('commute %s' % ctx.text[match.start():match.end()].strip(),
                      [(match.start(), match.end(), new)]))
    return edits


CMP = re.compile(r'(?<![<>=!-])(>=|<=|>|<)(?![<>=])(\s*)(-?\d+)(?![\w.])')


def gen_cmp_const(ctx):
    edits = []
    for match in CMP.finditer(ctx.masked, ctx.body_start, ctx.body_end):
        op, value = match.group(1), int(match.group(3))
        if prev_token(ctx.masked, match.start()) in ('', 'template'):
            continue
        new_op, new_value = {'>': ('>=', value + 1), '>=': ('>', value - 1),
                             '<': ('<=', value - 1), '<=': ('<', value + 1)}[op]
        new = '%s%s%d' % (new_op, match.group(2), new_value)
        edits.append(('cmp_const %s%d -> %s' % (op, value, new),
                      [(match.start(), match.end(), new)]))
    return edits


TRUTH_NE = re.compile(r'\b(if|while)(\s*)\((\s*)(%s)\s*!=\s*0\s*\)' % ATOM)
TRUTH_EQ = re.compile(r'\b(if|while)(\s*)\((\s*)(%s)\s*==\s*0\s*\)' % ATOM)
TRUTH_BARE = re.compile(r'\b(if|while)(\s*)\((\s*)(%s)\s*\)' % ATOM)
TRUTH_NOT = re.compile(r'\b(if|while)(\s*)\((\s*)!\s*(%s)\s*\)' % ATOM)


def gen_truth(ctx):
    edits = []
    spans = ctx.body_start, ctx.body_end
    for regex, template in ((TRUTH_NE, '%s%s(%s)'), (TRUTH_EQ, '%s%s(!%s)'),
                            (TRUTH_BARE, '%s%s(%s != 0)'), (TRUTH_NOT, '%s%s(%s == 0)')):
        for match in regex.finditer(ctx.masked, *spans):
            atom = ctx.text[match.start(4):match.end(4)]
            new = template % (match.group(1), match.group(2), atom)
            edits.append(('truth %s' % ctx.text[match.start():match.end()],
                          [(match.start(), match.end(), new)]))
    return edits


INCDEC_POST = re.compile(r'(?<![\w.>+-])(%s)(\+\+|--)(\s*[;)])' % ATOM)
INCDEC_PRE = re.compile(r'(?<![\w.>+-])(\+\+|--)(%s)(\s*[;)])' % ATOM)
INCDEC_COMPOUND = re.compile(r'(?<![\w.>])(%s)\s*(\+|-)=\s*1(\s*[;)])' % ATOM)


def gen_incdec(ctx):
    edits = []
    spans = ctx.body_start, ctx.body_end
    for match in INCDEC_POST.finditer(ctx.masked, *spans):
        atom, op, tail = match.group(1), match.group(2), match.group(3)
        for new in ('%s%s%s' % (op, atom, tail), '%s %s= 1%s' % (atom, op[0], tail)):
            edits.append(('incdec %s%s -> %s' % (atom, op, new.strip()),
                          [(match.start(), match.end(), new)]))
    for match in INCDEC_PRE.finditer(ctx.masked, *spans):
        op, atom, tail = match.group(1), match.group(2), match.group(3)
        new = '%s%s%s' % (atom, op, tail)
        edits.append(('incdec %s%s -> %s' % (op, atom, new.strip()),
                      [(match.start(), match.end(), new)]))
    for match in INCDEC_COMPOUND.finditer(ctx.masked, *spans):
        atom, op, tail = match.group(1), match.group(2), match.group(3)
        new = '%s%s%s' % (atom, op * 2, tail)
        edits.append(('incdec %s %s= 1 -> %s' % (atom, op, new.strip()),
                      [(match.start(), match.end(), new)]))
    return edits


SIGN_SWAPS = [
    (re.compile(r'\bunsigned\s+int\b'), 'int'),
    (re.compile(r'(?<!unsigned )(?<!signed )\bint\b'), 'unsigned int'),
    (re.compile(r'\bunsigned\s+char\b'), 'char'),
    (re.compile(r'\bsigned\s+char\b'), 'unsigned char'),
    (re.compile(r'(?<!unsigned )(?<!signed )\bchar\b'), 'unsigned char'),
    (re.compile(r'\bunsigned\s+short\b'), 'short'),
    (re.compile(r'(?<!unsigned )(?<!signed )\bshort\b'), 'unsigned short'),
]


def gen_sign(ctx):
    edits = []
    for line in ctx.lines:
        if line.kind != 'decl':
            continue
        # only the declared type: text before the declarator name
        head = re.match(r'^\s*[^=;\[]*?(?=[\s\*&]+\**\s*[A-Za-z_]\w*\s*(?:\[|=|;))', line.masked)
        if not head:
            continue
        for regex, replacement in SIGN_SWAPS:
            match = regex.search(line.masked, 0, head.end())
            if match:
                start = line.start + match.start()
                end = line.start + match.end()
                edits.append(('sign %s -> %s: %s' % (match.group(0), replacement,
                                                    line.text.strip()[:40]),
                              [(start, end, replacement)]))
                break
    return edits


MEMBER = re.compile(r'(?<![\w.>&*])([A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*|\[[^\[\]]*\])+)'
                    r'(?!\s*(?:=(?!=)|\+\+|--|[-+*/|&^%]=|\(|\.|->|\[))')


def gen_temp(ctx):
    edits = []
    counter = 0
    for line in ctx.lines:
        if line.kind not in ('stmt', 'decl') and not (
                line.kind == 'control' and re.match(r'^\s*(if|switch|return)\b', line.masked)):
            continue
        if line.kind == 'control' and not line.masked.rstrip().endswith(('{', ';', ')')):
            continue
        indent = re.match(r'^\s*', line.text).group(0)
        # for a declaration, only hoist from the initializer
        search_from = line.masked.find('=') + 1 if line.kind == 'decl' else 0
        if line.kind == 'decl' and search_from == 0:
            continue
        for match in MEMBER.finditer(line.masked, search_from):
            expression = line.text[match.start():match.end()]
            if '(' in expression or ')' in expression:
                continue
            if prev_token(line.masked, match.start()) in ('&', '++', '--', 'sizeof'):
                continue
            counter += 1
            name = '_sh%d' % counter
            temp = '%s__typeof__(%s) %s = %s;\n' % (indent, expression, name, expression)
            new_line = line.text[:match.start()] + name + line.text[match.end():]
            edits.append(('temp %s' % expression,
                          [(line.start, line.end, temp + new_line)]))
    return edits


BINARY_SUB = re.compile(r'(%s)\s*([-+*/])\s*(%s)' % (ATOM, ATOM))


def first_decl_end(ctx):
    """Offset just after the function's leading declaration run (or body start)."""
    position = None
    for line in ctx.lines:
        if line.kind == 'blank':
            continue
        if line.kind == 'decl' and line.depth == 1:
            position = line.end
            continue
        break
    if position is None:
        position = ctx.lines[0].start if ctx.lines else ctx.body_start
    return position


def gen_temp_expr(ctx):
    """Hoist `a OP b` into a temporary, before the statement or at function top."""
    edits = []
    counter = 0
    top = first_decl_end(ctx)
    for line in ctx.lines:
        if line.kind not in ('stmt', 'decl', 'control'):
            continue
        if line.kind == 'control' and not re.match(r'^\s*(if|return)\b', line.masked):
            continue
        indent = re.match(r'^\s*', line.text).group(0)
        search_from = line.masked.find('=') + 1 if line.kind == 'decl' else 0
        if line.kind == 'decl' and search_from == 0:
            continue
        for match in BINARY_SUB.finditer(line.masked, search_from):
            start = match.start()
            if start > 0 and (line.masked[start - 1].isalnum() or line.masked[start - 1] in '_.>'):
                continue
            op = match.group(2)
            before = prev_token(line.masked, start)
            after = next_token(line.masked, match.end())
            if op in '*/':
                ok_before = before in COMMUTE['*'][0] and not (op == '/' and before in ('+', '-'))
                ok_after = after in COMMUTE['*'][1] | {'*', '/'} if op == '*' else after in COMMUTE['*'][1]
            else:
                ok_before = before in COMMUTE['+'][0]
                ok_after = after in COMMUTE['+'][1]
            if not (ok_before and ok_after) or line.masked[match.end():match.end() + 1] == '(':
                continue
            expression = line.text[start:match.end()]
            counter += 1
            name = '_sx%d' % counter
            new_line = line.text[:start] + name + line.text[match.end():]
            local = '%s__typeof__(%s) %s = %s;\n' % (indent, expression, name, expression)
            edits.append(('temp_expr %s' % expression,
                          [(line.start, line.end, local + new_line)]))
            if line.start >= top:
                edits.append(('temp_expr_top %s' % expression,
                              [(top, top, '    __typeof__(%s) %s;\n' % (expression, name)),
                               (line.start, line.end, '%s%s = %s;\n%s' % (
                                   indent, name, expression, new_line))]))
    return edits


def gen_split_init(ctx):
    edits = []
    for run in runs(ctx.lines, ('decl',)) + [[line] for line in ctx.lines if line.kind == 'decl']:
        last = run[-1]
        for line in run:
            match = re.match(r'^(\s*)(.*?[\w\]])\s*=\s*([^;]*);\s*$', line.text.rstrip('\n'))
            if not match or '{' in match.group(3):
                continue
            name_match = re.search(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*$', match.group(2))
            if not name_match or '[' in match.group(2):
                continue
            name = name_match.group(1)
            if re.search(r'\bconst\b', match.group(2)):
                continue
            indent = match.group(1)
            decl = '%s%s;\n' % (indent, match.group(2))
            assign = '%s%s = %s;\n' % (indent, name, match.group(3))
            if line is last:
                edits.append(('split_init %s' % name, [(line.start, line.end, decl + assign)]))
            else:
                edits.append(('split_init %s' % name, [(line.start, line.end, decl),
                                                        (last.end, last.end, assign)]))
        if len(run) == 1:
            continue
    # de-duplicate (single-line runs repeat the multi-line ones)
    unique = {}
    for label, parts in edits:
        unique[(label, tuple(parts))] = (label, parts)
    return list(unique.values())


def block_end(ctx, index):
    """Index of the line holding the '}' that closes the '{' opened on line index."""
    depth = ctx.lines[index].depth
    for k in range(index + 1, len(ctx.lines)):
        line = ctx.lines[k]
        if line.depth == depth and line.masked.strip().startswith('}'):
            return k
    return None


def gen_if_swap(ctx):
    edits = []
    lines = ctx.lines
    for index, line in enumerate(lines):
        match = re.match(r'^(\s*)(?:\}\s*else\s+)?if\s*\((.*)\)\s*\{\s*$', line.masked.rstrip('\n'))
        if not match or line.masked.strip().startswith('}'):
            continue
        middle = block_end(ctx, index)
        if middle is None:
            continue
        if not re.match(r'^\s*\}\s*else\s*\{\s*$', lines[middle].masked):
            continue
        end = block_end(ctx, middle)
        if end is None or not re.match(r'^\s*\}\s*$', lines[end].masked):
            continue
        cond_start = line.start + line.masked.index('(') + 1
        cond_end = line.start + line.masked.rindex(')')
        condition = ctx.text[cond_start:cond_end]
        then_body = ''.join(item.text for item in lines[index + 1:middle])
        else_body = ''.join(item.text for item in lines[middle + 1:end])
        new = ctx.text[line.start:cond_start] + '!(' + condition + ')' + \
            ctx.text[cond_end:line.end] + else_body + lines[middle].text + then_body
        edits.append(('if_swap if (%s)' % condition.strip()[:40],
                      [(line.start, lines[end].start, new)]))
    return edits


TERNARY = re.compile(r'^(\s*)([A-Za-z_][\w.\->\[\]]*)\s*=\s*([^?;=]+?(?:[=!<>]=[^?;=]*?)?)\s*\?\s*([^:;?]+?)\s*:\s*([^;?]+?);\s*$')


def gen_ternary(ctx):
    edits = []
    lines = ctx.lines
    for line in lines:
        if line.kind != 'stmt':
            continue
        match = TERNARY.match(line.text.rstrip('\n'))
        if not match or line.masked.count('?') != 1:
            continue
        indent, lhs, cond, a, b = match.groups()
        cond = cond.strip()
        new = ('%sif (%s) {\n%s    %s = %s;\n%s} else {\n%s    %s = %s;\n%s}\n'
               % (indent, cond, indent, lhs, a, indent, indent, lhs, b, indent))
        edits.append(('ternary->if %s' % lhs, [(line.start, line.end, new)]))
    # if (c) { x = a; } else { x = b; }  ->  x = c ? a : b;
    for index, line in enumerate(lines):
        match = re.match(r'^(\s*)if\s*\((.*)\)\s*\{\s*$', line.masked.rstrip('\n'))
        if not match or index + 4 >= len(lines):
            continue
        a_line, mid, b_line, close = lines[index + 1:index + 5]
        if not (re.match(r'^\s*\}\s*else\s*\{\s*$', mid.masked) and
                re.match(r'^\s*\}\s*$', close.masked) and close.depth == line.depth):
            continue
        ma = re.match(r'^\s*([A-Za-z_][\w.\->\[\]]*)\s*=\s*([^;=][^;]*);\s*$', a_line.text)
        mb = re.match(r'^\s*([A-Za-z_][\w.\->\[\]]*)\s*=\s*([^;=][^;]*);\s*$', b_line.text)
        if not (ma and mb and ma.group(1) == mb.group(1)):
            continue
        cond_start = line.start + line.masked.index('(') + 1
        cond_end = line.start + line.masked.rindex(')')
        cond = ctx.text[cond_start:cond_end]
        new = '%s%s = (%s) ? %s : %s;\n' % (match.group(1), ma.group(1), cond,
                                            ma.group(2).strip(), mb.group(2).strip())
        edits.append(('if->ternary %s' % ma.group(1), [(line.start, close.end, new)]))
    return edits


def gen_scope(ctx):
    edits = []
    for run in runs(ctx.lines, ('stmt',)) + [[line] for line in ctx.lines if line.kind == 'stmt']:
        for size in (1, 2, 3):
            for first in range(0, len(run) - size + 1):
                chunk = run[first:first + size]
                if any(chunk[k].end != chunk[k + 1].start for k in range(size - 1)):
                    continue
                indent = re.match(r'^\s*', chunk[0].text).group(0)
                inner = ''.join('    ' + item.text for item in chunk)
                new = '%s{\n%s%s}\n' % (indent, inner, indent)
                edits.append(('scope %s' % chunk[0].text.strip()[:40],
                              [(chunk[0].start, chunk[-1].end, new)]))
    unique = {}
    for label, parts in edits:
        unique[tuple(parts)] = (label, parts)
    return list(unique.values())


INDEX = re.compile(r'\[\s*([A-Za-z_]\w*)\s*\]')


def gen_index_cast(ctx):
    edits = []
    for match in INDEX.finditer(ctx.masked, ctx.body_start, ctx.body_end):
        name = match.group(1)
        if name.isupper():
            continue
        new = '[(int)%s]' % name
        edits.append(('index_cast [%s]' % name, [(match.start(), match.end(), new)]))
    return edits


def decl_name(line):
    """(name, has_init) for a single-declarator declaration line, else None."""
    masked = line.masked.strip().rstrip(';').strip()
    if ',' in masked.split('=')[0] or '(' in masked.split('=')[0]:
        return None
    head = masked.split('=')[0].rstrip()
    match = re.search(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*$', head)
    if not match or re.search(r'\b(static|const|extern)\b', head):
        return None
    return match.group(1), '=' in masked


def brace_stacks(ctx, positions):
    """For each position, the tuple of '{' offsets that enclose it (inside the body)."""
    wanted = sorted(set(positions))
    result = {}
    stack = []
    index = 0
    for offset in range(ctx.body_start, ctx.body_end):
        while index < len(wanted) and wanted[index] == offset:
            result[offset] = tuple(stack)
            index += 1
        char = ctx.masked[offset]
        if char == '{':
            stack.append(offset)
        elif char == '}' and stack:
            stack.pop()
    return result


def gen_decl_sink(ctx):
    """Move a function-level declaration into the innermost block that holds
    every use (retail keeps a block-local variable in its own register)."""
    edits = []
    for line in ctx.lines:
        if line.kind != 'decl' or line.depth != 1:
            continue
        found = decl_name(line)
        if not found:
            continue
        name, _ = found
        uses = [m.start() for m in re.finditer(r'\b%s\b' % re.escape(name),
                                                ctx.masked[line.end:ctx.body_end])]
        if not uses:
            continue
        uses = [line.end + u for u in uses]
        stacks = brace_stacks(ctx, uses)
        common = None
        for use in uses:
            stack = stacks.get(use, ())
            if common is None:
                common = stack
            else:
                k = 0
                while k < min(len(common), len(stack)) and common[k] == stack[k]:
                    k += 1
                common = common[:k]
        if not common:
            continue
        brace = common[-1]
        newline = ctx.text.find('\n', brace)
        if newline < 0 or newline >= ctx.body_end:
            continue
        after = ctx.text[newline + 1:ctx.text.find('\n', newline + 1) + 1]
        indent = re.match(r'^[ \t]*', after).group(0) or '    '
        moved = indent + line.text.strip() + '\n'
        edits.append(('decl_sink %s' % name, [(line.start, line.end, ''),
                                               (newline + 1, newline + 1, moved)]))
    return edits


COMPOUND_OPS = ('<<', '>>', '+', '-', '*', '/', '|', '&', '^')


def gen_compound(ctx):
    """x = x op y  <->  x op= y."""
    edits = []
    for line in ctx.lines:
        if line.kind != 'stmt':
            continue
        text = line.text.rstrip('\n')
        match = re.match(r'^(\s*)(%s)\s*=\s*(%s)\s*(<<|>>|[-+*/|&^])\s*(.+?);\s*$' % (ATOM, ATOM),
                         text)
        if match and match.group(2) == match.group(3):
            rest = match.group(5)
            if re.fullmatch(ATOM, rest.strip()) or (
                    rest.strip().startswith('(') and rest.strip().endswith(')')) or (
                    match.group(4) in '+-' and not re.search(r'[-+|&^<>?=]', rest)):
                new = '%s%s %s= %s;\n' % (match.group(1), match.group(2), match.group(4), rest)
                edits.append(('compound %s %s=' % (match.group(2), match.group(4)),
                              [(line.start, line.end, new)]))
            continue
        match = re.match(r'^(\s*)(%s)\s*(<<|>>|[-+*/|&^])=\s*(.+?);\s*$' % ATOM, text)
        if match:
            rest = match.group(4).strip()
            if not re.fullmatch(ATOM, rest):
                rest = '(%s)' % rest
            new = '%s%s = %s %s %s;\n' % (match.group(1), match.group(2), match.group(2),
                                          match.group(3), rest)
            edits.append(('compound %s %s= -> long' % (match.group(2), match.group(3)),
                          [(line.start, line.end, new)]))
    return edits


def gen_for_while(ctx):
    """for (a; b; c) { ... }  ->  a; while (b) { ... c; }"""
    edits = []
    for line in ctx.lines:
        if line.kind != 'brace':
            continue
        match = re.match(r'^(\s*)for\s*\((.*)\)\s*\{\s*$', line.masked.rstrip('\n'))
        if not match:
            continue
        inner = line.text[line.masked.index('(') + 1:line.masked.rindex(')')]
        inner_masked = line.masked[line.masked.index('(') + 1:line.masked.rindex(')')]
        if inner_masked.count(';') != 2:
            continue
        first = inner_masked.index(';')
        second = inner_masked.index(';', first + 1)
        init, cond, inc = (inner[:first].strip(), inner[first + 1:second].strip(),
                           inner[second + 1:].strip())
        open_index = line.start + line.masked.rindex('{')
        close = matching_brace(ctx.masked, open_index)
        if close < 0 or re.search(r'\bcontinue\b', ctx.masked[open_index:close]):
            continue
        indent = match.group(1)
        head = ''
        if init:
            head += '%s%s;\n' % (indent, init)
        head += '%swhile (%s) {\n' % (indent, cond or '1')
        parts = [(line.start, line.end, head)]
        if inc:
            line_start = ctx.text.rfind('\n', 0, close) + 1
            parts.append((line_start, line_start, '%s    %s;\n' % (indent, inc)))
        edits.append(('for_while %s' % inner.strip()[:40], parts))
    return edits


def enclosing_block_end(ctx, position):
    """Offset of the '}' that closes the innermost block holding position."""
    stack = []
    for offset in range(ctx.body_start, position):
        char = ctx.masked[offset]
        if char == '{':
            stack.append(offset)
        elif char == '}' and stack:
            stack.pop()
    if not stack:
        return ctx.body_end
    end = matching_brace(ctx.masked, stack[-1])
    return end if end > 0 else ctx.body_end


def word_uses(ctx, name, start, end):
    return [m.start() for m in re.finditer(r'(?<![\w.>])%s\b' % re.escape(name),
                                           ctx.masked[start:end])]


def is_assigned(ctx, name, start, end):
    pattern = r'(?<![\w.>])%s\s*(?:=(?!=)|\+\+|--|[-+*/|&^%%]=|<<=|>>=)|(?:\+\+|--|&)\s*%s\b' % (
        re.escape(name), re.escape(name))
    return re.search(pattern, ctx.masked[start:end]) is not None


def gen_reread(ctx):
    """Drop a local that only caches a member read; read the member at each use
    (`T x = p->a; ... x ... x` -> `... p->a ... p->a`)."""
    edits = []
    for line in ctx.lines:
        if line.kind != 'decl':
            continue
        match = re.match(r'^\s*[^=;]*?([A-Za-z_]\w*)\s*=\s*([^;]+);\s*$', line.masked)
        if not match:
            continue
        name = match.group(1)
        expression = line.text[line.masked.index('=', match.start(1)) + 1:
                               line.masked.rindex(';')].strip()
        if not MEMBER.fullmatch(expression) and not re.fullmatch(r'[A-Za-z_]\w*', expression):
            continue
        if ',' in line.masked.split('=')[0] or '(' in expression:
            continue
        end = enclosing_block_end(ctx, line.start)
        if is_assigned(ctx, name, line.end, end):
            continue
        uses = word_uses(ctx, name, line.end, end)
        if not uses or len(uses) > 8:
            continue
        parts = [(line.start, line.end, '')]
        for use in uses:
            position = line.end + use
            parts.append((position, position + len(name), expression))
        edits.append(('reread %s -> %s' % (name, expression[:30]), parts))
    return edits


def gen_cse_local(ctx):
    """Read a member that the function reads several times into one local
    before its first read (`p->a ... p->a` -> `T _c = p->a; ... _c ... _c`)."""
    edits = []
    counter = 0
    seen = {}
    for match in MEMBER.finditer(ctx.masked, ctx.body_start, ctx.body_end):
        expression = ctx.text[match.start():match.end()]
        if '(' in expression or prev_token(ctx.masked, match.start()) in ('&', '++', '--', 'sizeof'):
            continue
        seen.setdefault(re.sub(r'\s+', '', expression), []).append(match.start())
    for expression, positions in seen.items():
        if len(positions) < 2:
            continue
        first = positions[0]
        line = next((item for item in ctx.lines if item.start <= first < item.end), None)
        if line is None or line.kind not in ('stmt', 'decl', 'control', 'brace') or (
                line.kind in ('control', 'brace') and
                not re.match(r'^\s*(if|switch|return|while)\b', line.masked)):
            continue
        end = enclosing_block_end(ctx, first)
        base = re.match(r'[A-Za-z_]\w*', expression).group(0)
        if is_assigned(ctx, base, first, end):
            continue
        within = [p for p in positions if p < end]
        if len(within) < 2:
            continue
        # every occurrence must still be the same text (no write to the member)
        if re.search(r'%s\s*(?:=(?!=)|\+\+|--|[-+*/|&^%%]=)' % re.escape(ctx.text[first:first + len(expression)]),
                     ctx.masked[first:end]):
            continue
        counter += 1
        name = '_cs%d' % counter
        indent = re.match(r'^\s*', line.text).group(0)
        length = MEMBER.match(ctx.masked, first).end() - first
        source_text = ctx.text[first:first + length]
        parts = [(line.start, line.start, '%s__typeof__(%s) %s = %s;\n' % (
            indent, source_text, name, source_text))]
        for position in within:
            span = MEMBER.match(ctx.masked, position)
            parts.append((position, span.end(), name))
        edits.append(('cse_local %s x%d' % (source_text[:30], len(within)), parts))
    return edits


def gen_temp_inline(ctx):
    """Fold a local that is assigned once and read once back into its use."""
    edits = []
    for line in ctx.lines:
        if line.kind != 'decl':
            continue
        match = re.match(r'^\s*[^=;]*?([A-Za-z_]\w*)\s*=\s*([^;]+);\s*$', line.masked)
        if not match or ',' in line.masked.split('=')[0]:
            continue
        name = match.group(1)
        expression = line.text[line.masked.index('=', match.start(1)) + 1:
                               line.masked.rindex(';')].strip()
        end = enclosing_block_end(ctx, line.start)
        if is_assigned(ctx, name, line.end, end):
            continue
        uses = word_uses(ctx, name, line.end, end)
        if len(uses) != 1:
            continue
        position = line.end + uses[0]
        wrapped = expression if (re.fullmatch(ATOM, expression) or MEMBER.fullmatch(expression)) \
            else '(%s)' % expression
        edits.append(('temp_inline %s' % name, [(line.start, line.end, ''),
                                                (position, position + len(name), wrapped)]))
    return edits


def gen_split_var(ctx):
    """Give a re-assigned local a fresh name from its second top-level
    assignment on (one variable per DWARF local keeps colouring right)."""
    edits = []
    for line in ctx.lines:
        if line.kind != 'decl' or line.depth != 1:
            continue
        found = decl_name(line)
        if not found:
            continue
        name, _ = found
        assigns = [item for item in ctx.lines if item.kind == 'stmt' and item.depth == 1
                   and item.start > line.end and
                   re.match(r'^\s*%s\s*=(?!=)' % re.escape(name), item.masked)]
        if not assigns:
            continue
        for index, assign in enumerate(assigns[:3]):
            if index == 0 and not found[1]:
                # first assignment of an uninitialised decl starts the first range
                if len(assigns) < 2:
                    break
                continue
            new = '%s_%d' % (name, index + 2)
            parts = [(line.end, line.end, '%s__typeof__(%s) %s;\n' % (
                re.match(r'^\s*', line.text).group(0), name, new))]
            lhs = assign.start + re.match(r'^\s*', assign.masked).end()
            parts.append((lhs, lhs + len(name), new))
            for use in word_uses(ctx, name, assign.end, ctx.body_end):
                position = assign.end + use
                parts.append((position, position + len(name), new))
            edits.append(('split_var %s from line %s' % (name, assign.text.strip()[:30]), parts))
    return edits


CALL_RE = re.compile(r'\b(?!(?:if|while|for|switch|return|sizeof)\b)[A-Za-z_]\w*\s*\(')
CONST_RE = re.compile(r'^\s*\(?\s*(?:\(\s*[\w\s]+\)\s*)?(?:0x[0-9a-fA-F]+|\d+)[uUlL]*\s*'
                      r'(?:<<\s*\d+)?\s*\)?\s*$')
SHIFT_CAST_RE = re.compile(r'^\s*\(\s*(u_long|unsigned long|u_long64|unsigned long long)\s*\)\s*'
                           r'\((.+)<<\s*(\d+)\s*\)\s*$', re.S)


def or_chains(masked, start, end):
    """(span start, [(operand start, operand end)]) for every `a | b | c` chain."""
    chains = {}
    for pos in range(start, end):
        if masked[pos] != '|' or masked[pos - 1:pos + 1] == '||' or \
                masked[pos:pos + 2] in ('||', '|='):
            continue
        depth, left = 0, pos - 1
        while left >= start:
            char = masked[left]
            if char == ')':
                depth += 1
            elif char == '(':
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and char in ';{},=?:':
                break
            left -= 1
        depth, right = 0, pos + 1
        while right < end:
            char = masked[right]
            if char == '(':
                depth += 1
            elif char == ')':
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and char in ';},?:':
                break
            right += 1
        span = (left + 1, right)
        if span in chains:
            continue
        operands, depth, last = [], 0, span[0]
        for k in range(span[0], span[1]):
            char = masked[k]
            if char == '(':
                depth += 1
            elif char == ')':
                depth -= 1
            elif depth == 0 and char == '|' and masked[k - 1] != '|' and masked[k + 1] != '|':
                operands.append((last, k))
                last = k + 1
        operands.append((last, span[1]))
        chains[span] = operands
    return chains


def gen_inline_operand(ctx):
    """Move the call-free operand of an `a | call() | b` chain into a tiny
    static inline that takes the value as a parameter (Fable thread,
    screfc_after_image: tex0_work(fbp)).  MWCC orders the operands of a
    commutative or differently when one comes from an inline expansion."""
    edits = []
    header = getattr(ctx, 'header', None)
    if header is None:
        return edits
    for span, operands in or_chains(ctx.masked, ctx.body_start, ctx.body_end).items():
        if len(operands) < 2 or not CALL_RE.search(ctx.masked[span[0]:span[1]]):
            continue
        texts = [ctx.text[a:b] for a, b in operands]
        for index, (a, b) in enumerate(operands):
            text = texts[index]
            if CALL_RE.search(ctx.masked[a:b]) or CONST_RE.match(text) or \
                    not re.search(r'[A-Za-z_]', text):
                continue
            name = 'si_op%d' % a
            variants = [('v', text.strip(), b)]
            nxt = index + 1
            if nxt < len(operands) and CONST_RE.match(texts[nxt]):
                # keep the constant with it: v | K inside the inline
                variants.append(('v |%s' % texts[nxt].rstrip(), text.strip(), operands[nxt][1]))
            shifted = SHIFT_CAST_RE.match(text)
            if shifted:
                body = '(%s)(v << %s)' % (shifted.group(1), shifted.group(3))
                end = b
                if nxt < len(operands) and CONST_RE.match(texts[nxt]):
                    body += ' |%s' % texts[nxt].rstrip()
                    end = operands[nxt][1]
                variants.append((body, shifted.group(2).strip(), end))
            for body, argument, end in variants:
                definition = '\nstatic inline unsigned long %s(unsigned long v)\n{\n' \
                             '    return %s;\n}\n' % (name, body)
                lead = ctx.text[a:a + len(ctx.text[a:b]) - len(ctx.text[a:b].lstrip())]
                trail = ' ' if ctx.text[end - 1:end] == ' ' else ''
                edits.append(('inline_operand %s(%s) { %s }' % (name, argument[:24], body[:30]),
                              [(header, header, definition),
                               (a, end, '%s%s(%s)%s' % (lead, name, argument, trail))]))
    return edits


PURE_EXPR = re.compile(r'^[^=;]*$')


def use_subsets(count):
    """Which uses move to the twin: every non-empty proper subset for up to 4
    uses, otherwise halves, alternating ones and each single use."""
    if count < 2:
        return []
    if count <= 4:
        return [tuple(k for k in range(count) if mask >> k & 1)
                for mask in range(1, (1 << count) - 1)]
    half = count // 2
    subsets = [tuple(range(half, count)), tuple(range(half)), tuple(range(1, count, 2)),
               tuple(range(0, count, 2))]
    subsets += [(k,) for k in range(count)]
    return subsets


def gen_dup_local(ctx):
    """One value in two locals (Fable thread, screfc_procedural_mist): give a
    local a twin with the same value (`h = <same expression>`) and switch some
    uses to it.  MWCC merges the two into one shared temp that gets a
    different saved register; fixes s0/s1 swaps no reordering can."""
    edits = []
    decls = {}
    for line in ctx.lines:
        if line.kind == 'decl':
            found = decl_name(line)
            if found:
                decls[found[0]] = line
    for name, decl in decls.items():
        if name.endswith('_b') and name[:-2] in decls:
            continue
        end = enclosing_block_end(ctx, decl.start)
        found = decl_name(decl)
        sources = []
        if found[1]:
            sources.append(decl)
        assigns = [line for line in ctx.lines if line.kind == 'stmt' and decl.end <= line.start < end
                   and re.match(r'^\s*%s\s*=(?!=)\s*[^;]+;\s*$' % re.escape(name), line.masked)]
        if not found[1] and len(assigns) == 1:
            sources.append(assigns[0])
        for source in sources:
            masked = source.masked
            eq = masked.index('=')
            expression = source.text[eq + 1:masked.rindex(';')].strip()
            rhs = masked[eq + 1:masked.rindex(';')]
            if not PURE_EXPR.match(rhs) or CALL_RE.search(rhs) or '++' in rhs or '--' in rhs:
                continue
            if is_assigned(ctx, name, source.end, end):
                continue
            uses = [source.end + offset for offset in word_uses(ctx, name, source.end, end)]
            twin = name + '_b'
            if re.search(r'\b%s\b' % re.escape(twin), ctx.masked):
                # the twin exists already: move single uses across, both ways
                for position in uses:
                    edits.append(('dup_local use +%d %s -> %s' % (position, name, twin),
                                  [(position, position + len(name), twin)]))
                for offset in word_uses(ctx, twin, source.end, end):
                    position = source.end + offset
                    if ctx.masked[position - 1:position] in (' ', '\t') and \
                            re.match(r'\s*=(?!=)', ctx.masked[position + len(twin):]):
                        continue          # its own definition
                    edits.append(('dup_local use +%d %s -> %s' % (position, twin, name),
                                  [(position, position + len(twin), name)]))
                continue
            lines_of = [ctx.text.count('\n', 0, position) for position in uses]
            later = tuple(k for k in range(len(uses)) if k and lines_of[k] == lines_of[k - 1])
            type_text = decl.text[:decl.masked.index(name)].strip()
            indent = re.match(r'\s*', source.text).group(0)
            if source is decl:
                insert = (source.end, source.end, '%s%s %s = %s;\n' % (indent, type_text, twin,
                                                                    expression))
                declare = []
            else:
                insert = (source.end, source.end, '%s%s = %s;\n' % (indent, twin, expression))
                dindent = re.match(r'\s*', decl.text).group(0)
                declare = [(decl.end, decl.end, '%s%s %s;\n' % (dindent, type_text, twin))]
            subsets = use_subsets(len(uses))
            if later and later not in subsets:
                subsets.append(later)    # x/y pairs: the second use on a line
            for subset in subsets:
                parts = [insert] + declare + [(uses[k], uses[k] + len(name), twin) for k in subset]
                edits.append(('dup_local %s uses %s' % (name, ','.join(str(k + 1) for k in subset)),
                              parts))
    return edits


def top_level_split(expression):
    """Index and operator of the last top-level binary + - | ^ & of the
    lowest precedence that appears in a masked expression, or None."""
    depth = 0
    best = None
    rank = {'|': 0, '^': 1, '&': 2, '+': 3, '-': 3}
    i = 0
    while i < len(expression):
        c = expression[i]
        if c in '([':
            depth += 1
        elif c in ')]':
            depth -= 1
        elif depth == 0 and c in rank:
            two = expression[i:i + 2]
            prev = expression[:i].rstrip()
            if two in ('&&', '||', '->', '++', '--') or expression[i - 1:i + 1] in ('&&', '||', '->', '++', '--'):
                i += 1
                continue
            if not prev or prev[-1] in '=(<>!&|^+-*/%,?:~':
                i += 1          # unary
                continue
            if best is None or rank[c] <= rank[best[1]]:
                best = (i, c)
        i += 1
    if best is None:
        return None
    return best


def gen_split_assign(ctx):
    """`x = A + B;` -> `x = A; x += B;` (and `x = B; x += A;` for commutative
    operators).  A DWARF local built in steps gets another register than the
    one-expression form (centering 0x213bb0: `end = pos; end += pitch * ...`)."""
    edits = []
    for line in ctx.lines:
        if line.kind not in ('stmt', 'decl'):
            continue
        match = re.match(r'^(\s*)((?:[A-Za-z_][\w\s\*]*\s+\**)?)([A-Za-z_]\w*)\s*=(?!=)\s*(.+);\s*$',
                         line.masked.rstrip('\n'))
        if not match or re.match(r'\s*(return|else|case)\b', match.group(2) or ''):
            continue
        indent, type_text, name = match.group(1), match.group(2), match.group(3)
        start, end = line.start + match.start(4), line.start + match.end(4)
        split = top_level_split(ctx.masked[start:end])
        if not split:
            continue
        op_index, op = split
        left = ctx.text[start:start + op_index].strip()
        right = ctx.text[start + op_index + 1:end].strip()
        if not left or not right:
            continue
        head = '%s%s%s' % (indent, type_text, name)
        options = [(left, right)]
        if op in '+|^&':
            options.append((right, left))
        for first, second in options:
            text = '%s = %s;\n%s%s %s= %s;\n' % (head, first, indent, name, op, second)
            edits.append(('split_assign %s %s= (%s first)' % (name, op, first[:20]),
                          [(line.start, line.end, text)]))
    return edits

def _lhs(line):
    """(lvalue text, root identifier) of `LV = ...;` / `LV op= ...;`, else (None, None)."""
    match = re.match(r'^\s*([A-Za-z_][\w.\->\[\]]*?)\s*(?:[-+*/|&^%]|<<|>>)?=(?!=)', line.masked)
    if not match:
        return None, None
    return match.group(1), re.match(r'[A-Za-z_]\w*', match.group(1)).group(0)


def _names(text):
    return set(re.findall(r'(?<![\w.>])[A-Za-z_]\w*', text))


def _crosses(moved, others):
    """True if moving statement `moved` across `others` keeps every def/use apart."""
    _, root = _lhs(moved)
    moved_names = _names(moved.masked)
    for other in others:
        _, other_root = _lhs(other)
        if root and root in _names(other.masked):
            return False
        if other_root and other_root in moved_names:
            return False
        if root is None and other_root is None:      # two calls: keep their order
            return False
    return True


def _joined_lines(lines):
    """ctx.lines with multi-line statements (an 'open' line plus its continuation,
    no braces) merged into one 'stmt' Line."""
    out = []
    pending = []
    for line in lines:
        if pending:
            pending.append(line)
            if line.kind in ('brace', 'control', 'label', 'decl') and '{' in line.masked + line.masked:
                out.extend(pending)
                pending = []
            elif line.masked.rstrip().endswith(';'):
                merged = Line(pending[0].start, line.end, ''.join(p.text for p in pending),
                              ''.join(p.masked for p in pending), pending[0].depth)
                merged.kind = 'stmt' if '{' not in merged.masked and '}' not in merged.masked                     and not CONTROL.match(merged.masked.strip()) else 'open'
                out.append(merged)
                pending = []
            continue
        if line.kind == 'open' and not CONTROL.match(line.masked.strip()) and '(' in line.masked:
            pending = [line]
        else:
            out.append(line)
    return out + pending


def gen_barrier(ctx):
    """Store/reload barrier.  MWCC forwards a member store to a read of the same
    lvalue in the very next statement (volatile does not stop it); any statement
    in between makes it reload, as retail often does.  For `LV = e;` followed by a
    read of LV this moves a neighbouring independent statement between the two,
    and when they are already apart it moves the read (or the store) next to the
    other to get the forwarding back."""
    edits = []
    for run in runs(_joined_lines(ctx.lines), ('stmt',)):
        for k, store in enumerate(run):
            lvalue, _ = _lhs(store)
            if not lvalue or not re.search(r'->|\.|\[', lvalue):
                continue
            pattern = re.compile(r'(?<![\w.>])%s(?![\w\[])' % re.escape(lvalue))
            reader = next((r for r in range(k + 1, min(len(run), k + 7))
                           if pattern.search(run[r].masked)), None)
            if reader is None:
                continue
            def move(i, j, tag):
                order = list(range(len(run)))
                order.insert(j, order.pop(i))
                parts = [(run[n].start, run[n].end, run[order[n]].text) for n in range(len(run))
                         if order[n] != n]
                edits.append(('barrier %s: %s' % (tag, store.text.strip()[:40]), parts))
            if reader == k + 1:
                for m in range(len(run)):
                    if m in (k, k + 1):
                        continue
                    crossed = run[k + 1:m] if m > k + 1 else run[m + 1:k + 1]
                    if _crosses(run[m], crossed):
                        move(m, k + 1 if m > k else k, 'insert %s' % run[m].text.strip()[:24])
            else:
                if _crosses(run[reader], run[k + 1:reader]):
                    move(reader, k + 1, 'pull read up')
                if _crosses(store, run[k + 1:reader]):
                    move(k, reader - 1, 'push store down')
    return edits


GENERATORS = {
    'barrier': (gen_barrier, 2),
    'dup_local': (gen_dup_local, 2),
    'inline_operand': (gen_inline_operand, 1),
    'stmt_move': (gen_stmt_move, 6),
    'decl_move': (gen_decl_move, 6),
    'commute': (gen_commute, 3),
    'cmp_const': (gen_cmp_const, 1),
    'truth': (gen_truth, 1),
    'incdec': (gen_incdec, 1),
    'sign': (gen_sign, 1),
    'temp': (gen_temp, 3),
    'temp_expr': (gen_temp_expr, 2),
    'split_init': (gen_split_init, 2),
    'if_swap': (gen_if_swap, 1),
    'ternary': (gen_ternary, 1),
    'scope': (gen_scope, 1),
    'index_cast': (gen_index_cast, 1),
    'decl_sink': (gen_decl_sink, 2),
    'compound': (gen_compound, 1),
    'for_while': (gen_for_while, 1),
    'reread': (gen_reread, 2),
    'cse_local': (gen_cse_local, 2),
    'temp_inline': (gen_temp_inline, 2),
    'split_var': (gen_split_var, 2),
    'split_assign': (gen_split_assign, 2),
}

# rewrites that only change which value lives in which register
REGALLOC = ['barrier', 'decl_move', 'decl_sink', 'split_init', 'temp', 'temp_expr', 'temp_inline',
            'reread', 'cse_local', 'split_var', 'scope', 'stmt_move', 'commute', 'dup_local',
            'split_assign']


class Region:
    """One function body of the current text, with parsed lines."""

    def __init__(self, text, masked, func):
        self.text, self.masked = text, masked
        self.body_start, self.body_end = func['open'] + 1, func['close']
        self.header = func.get('header')
        self.lines = body_lines(text, masked, func)
        self.name = func['name']


def regions(text, target_base, include_inlines=True):
    masked = mask(text)
    found = []
    for func in find_functions(masked):
        if func['base'] == target_base or (include_inlines and func['inline']):
            found.append(Region(text, masked, func))
    return found


def all_edits(text, target_base, kinds, include_inlines=True):
    result = []
    for region in regions(text, target_base, include_inlines):
        for kind in kinds:
            generator = GENERATORS[kind][0]
            try:
                for label, parts in generator(region):
                    result.append((kind, '%s: %s' % (region.name.split('::')[-1], label), parts))
            except Exception as exc:  # a generator must never kill the search
                print('  [warn] %s on %s: %s' % (kind, region.name, exc), file=sys.stderr)
    return result


def apply_edit(text, parts):
    for start, end, new in sorted(parts, key=lambda item: -item[0]):
        text = text[:start] + new + text[end:]
    return text


# ---------------------------------------------------------------------------
# scoring


def shape(word):
    op = word >> 26
    if op == 0:
        return (0, word & 0x3f)
    if op in (0x11, 0x12):
        return (op, (word >> 21) & 0x1f, word & 0x3f)
    if op == 0x1c:
        return (op, word & 0x7ff)
    return (op,)


def fine_score(result):
    if result.get('error'):
        return INF
    value = abs(result['candidate_size'] - result['expected_size']) // 4 * 4
    for row in result['mismatches']:
        value += 1 if shape(row['expected']) == shape(row['actual']) else 3
    return value


BRANCH_MASK_OPS = {0x01, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17}


def align_key(word):
    """Word with PC-relative fields masked, so an inserted instruction does not
    make every later branch look different."""
    op = word >> 26
    if op in BRANCH_MASK_OPS or (op in (0x11, 0x12) and ((word >> 21) & 0x1f) == 8):
        return word & 0xffff0000
    if op in (0x02, 0x03):
        return word & 0xfc000000
    return word


def full_candidate(result, function):
    image = wb.Elf(str(Path(result['work']) / 'candidate.elf'))
    try:
        got, size = image.function(function['symbol'])
    except Exception:
        names = image.functions_at(int(function['address']))
        got, size = image.function(names[0])
    size = min(size, wb.executable_available(image, got)) & ~3
    return image.code(got, size)


def aligned_score(result, function):
    """Words that do not line up when the draft and retail code are aligned
    with difflib (0 only for an exact match). Positional diff counts every
    word after an inserted or missing instruction; this counts the edit."""
    expected = result['expected']
    if result['candidate_size'] != result['expected_size']:
        expected = wb.retail_code(int(function['address']), result['expected_size'])
        actual = full_candidate(result, function)
    else:
        actual = result['actual']
    left = [int.from_bytes(expected[i:i + 4], 'little') for i in range(0, len(expected), 4)]
    right = [int.from_bytes(actual[i:i + 4], 'little') for i in range(0, len(actual), 4)]
    matcher = difflib.SequenceMatcher(None, [align_key(w) for w in left],
                                      [align_key(w) for w in right], autojunk=False)
    matched = 0
    inexact = 0
    for a, b, n in matcher.get_matching_blocks():
        matched += n
        inexact += sum(1 for k in range(n) if left[a + k] != right[b + k])
    return max(len(left), len(right)) - matched + inexact


class Evaluator:
    def __init__(self, target, work, jobs, aligned=False):
        self.target = target
        self.aligned = aligned
        self.work = Path(work)
        self.slots = queue.Queue()
        for index in range(jobs):
            self.slots.put(index)
        self.cache = {}
        self.lock = threading.Lock()
        self.builds = 0
        self.errors = 0
        self.repeats = 0          # cache hits in a row (search space exhausted)

    def __call__(self, text):
        key = hashlib.sha1(text.encode('utf-8')).hexdigest()
        with self.lock:
            if key in self.cache:
                self.repeats += 1
                return self.cache[key]
            self.repeats = 0
        slot = self.slots.get()
        try:
            directory = self.work / ('slot%d' % slot)
            directory.mkdir(parents=True, exist_ok=True)
            source = directory / self.target.source.name
            for attempt in range(5):
                try:   # Windows: a scanner or another process may hold the file
                    source.write_text(text, encoding='utf-8')
                    break
                except PermissionError:
                    time.sleep(0.5 * (attempt + 1))
            else:
                source = None
            result = wb.build_score(source, self.target.function, self.target.config,
                                    work=directory) if source else {'error': 'source locked'}
        finally:
            self.slots.put(slot)
        if result.get('error'):
            score = (INF, INF)
        elif self.aligned:
            try:
                score = (aligned_score(result, self.target.function), result['diff'])
            except Exception:  # noqa: BLE001
                score = (result['diff'], fine_score(result))
        else:
            score = (result['diff'], fine_score(result))
        with self.lock:
            self.builds += 1
            if score[0] >= INF:
                self.errors += 1
            self.cache[key] = score
        return score


# ---------------------------------------------------------------------------
# search


def perm_region_texts(text, limit):
    if '//@PERM' not in text or '//@ENDPERM' not in text:
        return []
    start = text.index('//@PERM')
    start = text.index('\n', start) + 1
    end = text.index('//@ENDPERM')
    end = text.rfind('\n', 0, end) + 1
    lines = text[start:end].splitlines(keepends=True)
    result = []
    for order in itertools.islice(itertools.permutations(range(len(lines))), 1, limit + 1):
        result.append(('perm %s' % (order,), text[:start] + ''.join(lines[i] for i in order) + text[end:]))
    return result


class Search:
    def __init__(self, target, kinds, jobs, minutes, max_builds, seed, out,
                 include_inlines=True, neighbourhood=600, perm_limit=5040, log=None,
                 aligned=False):
        self.target = target
        self.kinds = kinds
        self.jobs = jobs
        self.deadline = time.time() + minutes * 60
        self.max_builds = max_builds
        self.rng = random.Random(seed)
        self.out = Path(out)
        self.include_inlines = include_inlines
        self.neighbourhood = neighbourhood
        self.perm_limit = perm_limit
        self.evaluate = Evaluator(target, self.out / 'work', jobs, aligned)
        self.base_name = target.function['name'].split('::')[-1]
        self.log_file = log
        self.best = None          # (score, text, trail)
        self.plateau = []         # [(text, trail)] with best score
        self.started = time.time()

    # -- bookkeeping
    def log(self, message):
        line = '[%6.1fs %5d builds] %s' % (time.time() - self.started,
                                           self.evaluate.builds, message)
        print(line, flush=True)
        if self.log_file:
            self.log_file.write(line + '\n')
            self.log_file.flush()

    def done(self):
        if self.best and self.best[0][0] == 0:
            return True
        if time.time() > self.deadline:
            return True
        return self.max_builds and self.evaluate.builds >= self.max_builds

    def consider(self, score, text, trail):
        if score[0] >= INF:
            return False
        if self.best is None or score < self.best[0]:
            improved = self.best is not None
            self.best = (score, text, trail)
            self.plateau = [(text, trail)]
            if improved:
                self.log('improved -> %d words (fine %d) via %s' % (score[0], score[1], trail[-1]))
            self.save()
            return True
        if score == self.best[0] and len(self.plateau) < 40 and \
                all(text != item[0] for item in self.plateau):
            self.plateau.append((text, trail))
        return False

    def save(self):
        score, text, trail = self.best
        (self.out / 'best.cpp').write_text(text, encoding='utf-8')
        diff = difflib.unified_diff(self.target.text.splitlines(keepends=True),
                                    text.splitlines(keepends=True),
                                    'base/' + self.target.source.name,
                                    'best/' + self.target.source.name)
        (self.out / 'best.diff').write_text(''.join(diff), encoding='utf-8')

    # -- parallel map with early stop
    def run_batch(self, items):
        """items: iterable of (text, trail). Returns True if anything improved."""
        improved = False
        iterator = iter(items)
        with ThreadPoolExecutor(self.jobs) as pool:
            pending = {}
            for _ in range(self.jobs * 2):
                item = next(iterator, None)
                if item is None:
                    break
                pending[pool.submit(self.evaluate, item[0])] = item
            while pending:
                finished, _ = wait(list(pending), return_when=FIRST_COMPLETED)
                for future in finished:
                    text, trail = pending.pop(future)
                    if self.consider(future.result(), text, trail):
                        improved = True
                if self.done():
                    for future in pending:
                        future.cancel()
                    break
                for _ in range(len(finished)):
                    item = next(iterator, None)
                    if item is None:
                        break
                    pending[pool.submit(self.evaluate, item[0])] = item
        return improved

    def neighbours(self, text, trail):
        edits = all_edits(text, self.base_name, self.kinds, self.include_inlines)
        self.rng.shuffle(edits)
        edits = edits[:self.neighbourhood]
        for kind, label, parts in edits:
            yield apply_edit(text, parts), trail + [label]

    def random_child(self):
        text, trail = self.rng.choice(self.plateau)
        steps = self.rng.choice((1, 1, 2, 2, 3))
        for _ in range(steps):
            edits = all_edits(text, self.base_name, self.kinds, self.include_inlines)
            if not edits:
                break
            weights = [GENERATORS[kind][1] for kind, _, _ in edits]
            kind, label, parts = self.rng.choices(edits, weights)[0]
            text = apply_edit(text, parts)
            trail = trail + [label]
        return text, trail

    def run(self):
        score = self.evaluate(self.target.text)
        if score[0] >= INF:
            self.log('base does not build; fix it first')
            return None
        self.best = (score, self.target.text, [])
        self.plateau = [(self.target.text, [])]
        self.save()
        count = len(all_edits(self.target.text, self.base_name, self.kinds,
                              self.include_inlines))
        self.log('base: %d words (fine %d), %d candidate rewrites' % (score[0], score[1], count))
        perms = perm_region_texts(self.target.text, self.perm_limit)
        if not count and not perms:
            self.log('nothing to rewrite (is the function name found in the source?)')
            return self.best
        if perms:
            self.log('trying %d orders of the //@PERM region' % len(perms))
            self.run_batch((text, [label]) for label, text in perms)
        # hill climb: whole neighbourhood of the best, again after each gain
        while not self.done():
            text, trail = self.best[1], self.best[2]
            self.log('neighbourhood scan at %d words' % self.best[0][0])
            if not self.run_batch(self.neighbours(text, trail)):
                break
        # random walk over the plateau
        if not self.done():
            self.log('random walk (%d plateau variants)' % len(self.plateau))

            def generate():
                while not self.done() and self.evaluate.repeats < 2000:
                    yield self.random_child()
            self.run_batch(generate())
        return self.best


def run_target(target, args, out=None):
    out = Path(out or OUT / ('%x' % target.address))
    out.mkdir(parents=True, exist_ok=True)
    kinds = [kind for kind in GENERATORS if kind not in set(args.skip or ())]
    if args.only:
        kinds = [kind for kind in args.only]
    elif getattr(args, 'preset', None) == 'regalloc':
        kinds = [kind for kind in REGALLOC if kind not in set(args.skip or ())]
    with open(out / 'log.txt', 'a', encoding='utf-8') as log:
        log.write('\n=== %s %s source %s\n' % (time.strftime('%Y-%m-%d %H:%M'),
                                              hex(target.address), target.source))
        aligned = getattr(args, 'aligned', 'auto')
        if aligned == 'auto':
            work = out / 'work' / 'probe'
            work.mkdir(parents=True, exist_ok=True)
            source = work / target.source.name
            source.write_text(target.text, encoding='utf-8')
            first = wb.build_score(source, target.function, target.config, work=work)
            aligned = (not first.get('error')
                       and first['candidate_size'] != first['expected_size'])
        else:
            aligned = aligned == 'on'
        if aligned:
            log.write('scoring: aligned (draft size differs from retail)\n')
            print('scoring: aligned words (draft size differs from retail)')
        search = Search(target, kinds, args.jobs, args.minutes, args.max_builds,
                        args.seed, out, include_inlines=not args.no_inlines,
                        neighbourhood=args.neighbourhood, perm_limit=args.perm_limit,
                        log=log, aligned=aligned)
        best = search.run()
    if best is None:
        result = {'address': hex(target.address), 'name': target.label,
                  'source': str(target.source), 'error': 'base does not build'}
    else:
        result = {
            'address': hex(target.address), 'name': target.label,
            'source': str(target.source),
            'base_words': search.evaluate(target.text)[0],
            'best_words': best[0][0], 'best_fine': best[0][1],
            'scoring': 'aligned' if aligned else 'positional',
            'matched': best[0][0] == 0,
            'trail': best[2], 'builds': search.evaluate.builds,
            'build_errors': search.evaluate.errors,
            'seconds': round(time.time() - search.started, 1),
            'best': str(out / 'best.cpp'),
            'config': {key: (str(value) if isinstance(value, Path) else value)
                       for key, value in target.config.items()},
        }
    (out / 'result.json').write_text(json.dumps(result, indent=1) + '\n', encoding='utf-8')
    print(json.dumps({key: result.get(key) for key in
                      ('address', 'base_words', 'best_words', 'matched', 'builds', 'trail')},
                     indent=1))
    if result.get('matched'):
        print('MATCH: %s  (register it with finalize.py / fin2.py using the same CONFIG)'
              % (out / 'best.cpp'))
    return result


# ---------------------------------------------------------------------------
# ledgers


LEDGER_ADDR = re.compile(r'^\s*(?:0x)?([0-9a-fA-F]{5,8})\b')
LEDGER_WORDS = re.compile(r'(?:(\d+)/)?(\d+)\s+words?\b')   # 'N words' off, or 'M/T words' matching/total
LEDGER_ANY_SOURCE = re.compile(r'([\w./\\-]+\.(?:cpp|c))\b')
DONE_WORDS = ('MATCHED', 'DEFERRED', 'matched', 'registered')


def default_ledgers():
    found = sorted(BUILD.glob('group*/near*miss*.txt'))
    return [path for path in found if path.is_file()]


def ledger_rows(paths):
    rows = {}
    for path in paths:
        for line in Path(path).read_text(encoding='utf-8', errors='replace').splitlines():
            match = LEDGER_ADDR.match(line)
            if not match:
                continue
            head = line[:160]
            if any(word in head for word in DONE_WORDS):
                rows.pop(int(match.group(1), 16), None)
                continue
            words = LEDGER_WORDS.search(line)
            address = int(match.group(1), 16)
            source = None
            for found in LEDGER_ANY_SOURCE.finditer(line):
                rel = found.group(1).replace('\\', '/').rstrip('.')
                for base in (DECOMP, Path(path).parent):
                    if (base / rel).is_file():
                        source = (base / rel).resolve().relative_to(DECOMP).as_posix()
                        break
                if source:
                    break
            if source is None:
                local = Path(path).parent / ('%x' % address) / 'build.py'
                if local.exists():
                    source = local.resolve().relative_to(DECOMP).as_posix()
            rows[address] = {
                'address': address,
                'words': ((int(words.group(2)) - int(words.group(1)) if words.group(1) else int(words.group(2)))
                          if words else None),
                'source': source,
                'ledger': str(path),
                'line': line.strip()[:200],
            }
    return rows


def target_for_row(row):
    """Best build configuration for a ledger row, or (None, reason)."""
    address = row['address']
    source = (DECOMP / row['source']) if row.get('source') else None
    if source is not None and source.name == 'build.py':
        src, config, _ = load_build_py(source)
        return Target(src, config, address), None
    if source is not None:
        build_py = source.parent / 'build.py'
        if build_py.exists():
            src, config, addr = load_build_py(build_py)
            if wb.parse_int(addr) == address:
                return Target(source if source.exists() else src, config, address), None
    build_py = find_build_dir(address)
    if build_py is not None:
        src, config, _ = load_build_py(build_py)
        if source is not None and source.exists():  # the ledger names the live draft
            src = source
        return Target(src, config, address), None
    if source is not None and source.exists():
        for defs in (source.with_suffix('.defs'),
                     source.parent / ('%x.defs' % address)):
            if defs.exists():
                return Target(source, config_from_defs(address, defs), address), None
        return None, 'no build.py/.defs next to %s' % row['source']
    return None, 'no source or build.py found'


def cmd_batch(args):
    ledgers = [Path(item) for item in args.ledger] or default_ledgers()
    rows = ledger_rows(ledgers)
    selected = []
    for address, row in sorted(rows.items(), key=lambda item: (item[1]['words'] or INF, item[0])):
        if row['words'] is None and not args.include_unknown:
            continue
        if row['words'] is not None and row['words'] > args.max_words:
            continue
        if args.only_address and address not in {wb.parse_int(item) for item in args.only_address}:
            continue
        selected.append(row)
    if args.limit:
        selected = selected[:args.limit]
    print('%d ledger rows, %d selected (max %d words)' % (len(rows), len(selected), args.max_words))
    registered = set(wb.manifest_by_address())
    summary_path = OUT / 'summary.json'
    summary = json.loads(summary_path.read_text(encoding='utf-8')) if summary_path.exists() else {}
    for row in selected:
        if row['address'] in registered:
            print('skip 0x%x: already registered' % row['address'])
            continue
        target, reason = target_for_row(row)
        label = '0x%x %s words' % (row['address'], row['words'])
        if target is None:
            print('skip %s: %s' % (label, reason))
            summary[hex(row['address'])] = {'skipped': reason, 'ledger': row['ledger'],
                                            'words': row['words']}
            continue
        print('\n### %s  %s  (%s)' % (label, target.label, target.source))
        if args.dry_run:
            continue
        result = run_target(target, args)
        result['ledger'] = row['ledger']
        result['ledger_words'] = row['words']
        summary[hex(row['address'])] = result
        OUT.mkdir(parents=True, exist_ok=True)
        summary_path.write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8')
        write_summary_md(summary)
    if not args.dry_run:
        write_summary_md(summary)
    return 0


def write_summary_md(summary):
    lines = ['# Shuffle results', '',
             'Written by tools/shuffle.py batch. A 0 in "best" is an exact build: '
             'register build/shuffle/<addr>/best.cpp with the draft\'s CONFIG.', '',
             '| address | name | ledger words | base | best | builds | first rewrites |',
             '|---|---|---:|---:|---:|---:|---|']
    for address, item in sorted(summary.items(), key=lambda kv: (kv[1].get('best_words', INF), kv[0])):
        if 'skipped' in item:
            continue
        trail = '; '.join(item.get('trail', [])[:3]).replace('|', '/')
        lines.append('| %s | %s | %s | %s | %s | %s | %s |' % (
            address, item.get('name', ''), item.get('ledger_words', ''),
            item.get('base_words', item.get('error', '')), item.get('best_words', ''),
            item.get('builds', ''), trail[:160]))
    skipped = [(address, item) for address, item in summary.items() if 'skipped' in item]
    if skipped:
        lines += ['', '## Skipped (no build configuration)', '']
        lines += ['- %s: %s' % (address, item['skipped']) for address, item in sorted(skipped)]
    (OUT / 'summary.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')


def cmd_run(args):
    if args.source:
        if not args.address:
            raise SystemExit('--source needs --address')
        if args.build_py:
            _, config, _ = load_build_py(args.build_py)
        else:
            config = config_from_defs(args.address, args.defs)
        target = Target(args.source, config, args.address)
    else:
        spec = Path(args.target) if args.target else None
        if spec is not None and spec.is_dir():
            spec = spec / 'build.py'
        if spec is None or not spec.exists():
            found = find_build_dir(args.target)
            if found is None:
                raise SystemExit('no build.py for %s' % args.target)
            spec = found
        source, config, address = load_build_py(spec)
        target = Target(source, config, address)
    print('target %s %s (%d bytes) source %s' % (hex(target.address), target.label,
                                                 target.function['size'], target.source))
    if args.list:
        for kind, label, _ in all_edits(target.text, target.function['name'].split('::')[-1],
                                        list(GENERATORS), not args.no_inlines):
            print('%-11s %s' % (kind, label))
        return 0
    result = run_target(target, args)
    return 0 if result.get('matched') else 1


def cmd_selftest(args):
    """Break a registered match with random rewrites and check the search repairs it."""
    address = wb.parse_int(wb.resolve(args.address, quiet=True)['address'])
    variant = wb.entry_variant(address)
    if not variant:
        raise SystemExit('%s is not registered' % hex(address))
    source = (BUILD / variant['source']).resolve()
    config = {key: variant[key] for key in ('compiler', 'opt', 'flags', 'defsyms', 'gp',
                                            'rodata', 'sdata', 'data')}
    config['compiler'] = str(config['compiler'])
    out = OUT / 'selftest' / ('%x' % address)
    out.mkdir(parents=True, exist_ok=True)
    target = Target(source, config, hex(address))
    target.function['symbol'] = wb.manifest_by_address()[address]['symbol']
    evaluate = Evaluator(target, out / 'work', 1)
    if evaluate(target.text)[0] != 0:
        raise SystemExit('registered source does not rebuild exactly here')
    rng = random.Random(args.seed)
    base = target.function['name'].split('::')[-1]
    kinds = args.perturb_kind or ['decl_move', 'stmt_move', 'commute']
    for attempt in range(200):
        text, trail = target.text, []
        for _ in range(args.perturb):
            edits = all_edits(text, base, kinds)
            if not edits:
                break
            kind, label, parts = rng.choice(edits)
            text = apply_edit(text, parts)
            trail.append(label)
        score = evaluate(text)
        if 0 < score[0] < INF:
            break
    else:
        raise SystemExit('could not find a perturbation that changes the code')
    broken = out / target.source.name
    broken.write_text(text, encoding='utf-8')
    print('perturbed with %s -> %d words' % (trail, score[0]))
    target.source = broken
    target.text = text
    result = run_target(target, args, out=out)
    result['perturbation'] = trail
    (out / 'result.json').write_text(json.dumps(result, indent=1) + '\n', encoding='utf-8')
    return 0 if result.get('matched') else 1


def add_search_args(parser):
    parser.add_argument('--minutes', type=float, default=5.0)
    parser.add_argument('--max-builds', type=int, default=0)
    parser.add_argument('--jobs', type=int, default=6)
    parser.add_argument('--seed', type=int, default=None)
    parser.add_argument('--neighbourhood', type=int, default=600,
                        help='max single rewrites tried per hill-climb step')
    parser.add_argument('--perm-limit', type=int, default=5040)
    parser.add_argument('--skip', action='append', choices=sorted(GENERATORS))
    parser.add_argument('--only', action='append', choices=sorted(GENERATORS))
    parser.add_argument('--preset', choices=('regalloc',),
                        help='regalloc: only the rewrites that move values between registers')
    parser.add_argument('--no-inlines', action='store_true',
                        help='rewrite only the target function, not the static inlines')
    parser.add_argument('--aligned', choices=('auto', 'on', 'off'), default='auto',
                        help='score by difflib-aligned words (auto: when the draft '
                             'size differs from retail)')


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)
    run = sub.add_parser('run', help='shuffle one near miss')
    run.add_argument('target', nargs='?', help='draft dir, build.py or address')
    run.add_argument('--source', type=Path)
    run.add_argument('--address')
    run.add_argument('--defs', type=Path, help='NAME=0xADDR lines (near-miss-group1 style)')
    run.add_argument('--build-py', type=Path, help='take CONFIG from this build.py')
    run.add_argument('--list', action='store_true', help='print the candidate rewrites and exit')
    add_search_args(run)
    batch = sub.add_parser('batch', help='shuffle every near miss in the ledgers')
    batch.add_argument('--ledger', action='append', default=[])
    batch.add_argument('--max-words', type=int, default=40)
    batch.add_argument('--limit', type=int, default=0)
    batch.add_argument('--include-unknown', action='store_true',
                       help='also rows that give no word count')
    batch.add_argument('--only-address', action='append')
    batch.add_argument('--dry-run', action='store_true')
    add_search_args(batch)
    selftest = sub.add_parser('selftest', help='break a registered match and repair it')
    selftest.add_argument('address')
    selftest.add_argument('--perturb', type=int, default=2)
    selftest.add_argument('--perturb-kind', action='append', choices=sorted(GENERATORS))
    add_search_args(selftest)
    args = parser.parse_args(argv)
    if args.command == 'run':
        return cmd_run(args)
    if args.command == 'selftest':
        return cmd_selftest(args)
    return cmd_batch(args)


if __name__ == '__main__':
    raise SystemExit(main())
