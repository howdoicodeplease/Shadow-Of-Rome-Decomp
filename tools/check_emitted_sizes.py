"""Compare the sizes of emitted types against the recorded DWARF sizes.

Compiles a probe that declares one array per emitted type, reads the array
symbol sizes back out of the object, and reports every mismatch. This is the
fast loop for diagnosing emit_types.py layout errors: the assertions in the
generated header fail at compile time, but they only report one failure at a
time.
"""

import json
import pathlib
import re
import struct
import subprocess
import sys

sys.path.insert(0, "decomp/tools")
from match import Elf

HEADER = pathlib.Path("decomp/src/include/recovered_types.h")
PROBE = pathlib.Path("decomp/build/sizes-probe.cpp")
OBJECT = pathlib.Path("decomp/build/sizes-probe.o")
COMPILER = pathlib.Path("decomp/build/toolchains/3.0-011126/mwccps2.exe")

text = HEADER.read_text(encoding="utf-8")
pairs = re.findall(
    r"typedef char _DwarfLayoutCheck_(\w+)\[sizeof\((\w+)\) == (\d+)\];", text)

lines = ['#include "include/recovered_types.h"']
for name, type_name, _ in pairs:
    lines.append(f"char s_{name}[sizeof({type_name})];")
PROBE.write_text("\n".join(lines) + "\n", encoding="ascii")

result = subprocess.run(
    [str(COMPILER), "-c", "-O3", "-cwd", "include", "-Idecomp/src",
     "-o", str(OBJECT), str(PROBE)],
    capture_output=True, text=True, errors="replace")
if result.returncode:
    print(result.stdout + result.stderr)
    sys.exit(1)

elf = Elf(OBJECT)
got = {}
for section, name in zip(elf.sections, elf.names):
    if section[1] != 2:
        continue
    data = elf.section_data(section)
    strings = elf.section_data(elf.sections[section[6]])
    for index, _, size, info, _, _ in struct.iter_unpack("<IIIBBH", data):
        symbol = elf.string(strings, index)
        if symbol.startswith("s_"):
            got[symbol[2:]] = size

expected = {name: int(size) for name, _, size in pairs}
mismatched = [(key, expected[key], got.get(key)) for key in expected
              if got.get(key) != expected[key]]
print(f"types: {len(expected)}  mismatches: {len(mismatched)}")
for key, want, have in sorted(mismatched):
    delta = None if have is None else have - want
    print(f"  {key:30s} recorded={want:<7} computed={have}  delta={delta}")
