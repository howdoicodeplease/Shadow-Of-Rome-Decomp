"""Expand PERM_IGNORE(...) wrappers for compiling a permuter candidate.

The permuter parser uses PERM_IGNORE to skip non-C text (our CodeWarrior inline
asm), but the compiler still needs that text. This removes the wrapper while
preserving the inner code, parentheses included.
"""

from __future__ import annotations

import sys
from pathlib import Path


def strip(text: str) -> str:
    marker = "PERM_IGNORE("
    while marker in text:
        start = text.index(marker)
        index = start + len(marker)
        depth = 1
        while index < len(text) and depth:
            char = text[index]
            if char == "(":
                depth += 1
            elif char == ")":
                depth -= 1
            index += 1
        if depth:
            raise ValueError("unbalanced PERM_IGNORE")
        text = text[:start] + text[start + len(marker):index - 1] + text[index:]
    return text


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: perm_strip.py INPUT OUTPUT")
    source = Path(sys.argv[1]).read_text(encoding="utf-8", errors="replace")
    Path(sys.argv[2]).write_text(strip(source), encoding="utf-8")


if __name__ == "__main__":
    main()
