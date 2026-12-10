"""Check src/include/vu0.h for raw line breaks inside asm string literals.

MWCC accepts a string literal that spans lines, but other compilers do not,
and an editor that rewrites the file can turn "\\n\\t" escapes into real
line breaks. That changes nothing in the matched bytes but breaks portable
builds, so the gate refuses it.  Exit status 1 lists each offending line.
"""

import sys
from pathlib import Path

HEADER = Path(__file__).resolve().parent.parent / 'src' / 'include' / 'vu0.h'


def raw_newlines(text):
    """Line numbers where a string literal continues onto the next line."""
    problems = []
    line = 1
    in_string = False
    in_comment = False
    i = 0
    while i < len(text):
        c = text[i]
        if in_comment:
            if c == '\n':
                in_comment = False
                line += 1
            i += 1
            continue
        if in_string:
            if c == '\\':
                i += 2
                continue
            if c == '"':
                in_string = False
            elif c == '\n':
                problems.append(line)
                line += 1
            i += 1
            continue
        if text.startswith('//', i):
            in_comment = True
            i += 2
            continue
        if c == '"':
            in_string = True
        elif c == '\n':
            line += 1
        i += 1
    return problems


def main():
    problems = raw_newlines(HEADER.read_text(encoding='utf-8'))
    for line in problems:
        print('%s:%d: raw line break inside a string literal' % (HEADER, line))
    return 1 if problems else 0


if __name__ == '__main__':
    raise SystemExit(main())
