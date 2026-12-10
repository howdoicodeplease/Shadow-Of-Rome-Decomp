"""Test whether a CodeWarrior build performs MIPS tail-call optimisation.

The retail dispatchers end in `jr v0` / `j target`, which CodeWarrior emits only
when C++ exception handling is disabled.  The tail-call pass is guarded by the
`exceptions` option: with exceptions on, the driver skips it even at `-O3`.
`-Cpp_exceptions=off` therefore enables the pass for C++ sources.

This checker compiles a six-line probe with and without the flag, reports
whether the compiler emits a direct tail jump, and prints the compiler's own
version string from the object's `.comment` section.

    python decomp/tools/check_compiler.py path/to/mwccps2.exe [--opt -O3]
"""

import argparse
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(DECOMP / 'build'))

from match import Elf  # noqa: E402

PROBE = """\
extern int g(int);
int tail_int(int x) { return g(x); }
extern void h(int);
void tail_void(int x) { h(x); }
typedef int (*FN)(int);
extern FN table[];
int tail_pointer(int i, int x) { return table[i](x); }
"""


def comment(elf):
    if '.comment' not in elf.names:
        return ''
    index = elf.names.index('.comment')
    return elf.section_data(elf.sections[index]).split(b'\0', 1)[0].decode(
        'ascii', errors='replace')


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('compiler', type=Path)
    parser.add_argument('--opt', default='-O3')
    parser.add_argument('--keep', action='store_true')
    parser.add_argument('--without-flag', action='store_true',
                        help='compile without -Cpp_exceptions=off')
    args = parser.parse_args(argv)
    extra = [] if args.without_flag else ['-Cpp_exceptions=off']
    with tempfile.TemporaryDirectory(prefix='compiler-check-') as folder:
        source = Path(folder) / 'probe.cpp'
        source.write_text(PROBE, encoding='ascii')
        obj = Path(folder) / 'probe.o'
        result = subprocess.run([str(args.compiler), '-c', args.opt, *extra,
                                 '-o', str(obj), str(source)],
                                capture_output=True, text=True)
        if result.returncode:
            print('compile failed')
            print(result.stdout[-800:])
            return 2
        elf = Elf(str(obj))
        text = None
        for index, section in enumerate(elf.sections):
            if section[2] & 4 and section[5] > 0:
                text = elf.section_data(section)
                break
        if text is None:
            print('no text section')
            return 2
        instructions = []
        for offset in range(0, len(text) - 3, 4):
            word = struct.unpack_from('<I', text, offset)[0]
            opcode = word >> 26
            if opcode == 2:                     # j
                target = (word & 0x03ffffff) << 2
                instructions.append(('j', target))
            elif opcode == 3:                   # jal
                target = (word & 0x03ffffff) << 2
                instructions.append(('jal', target))
            elif word == 0x03e00008:
                instructions.append(('jr_ra', 0))
            elif (word & 0x03ffffff) == 0x00000008 and (word >> 21) & 31 == 2:
                instructions.append(('jr_v0', 0))
        jumps = sum(1 for kind, _ in instructions if kind == 'j')
        jr_v0 = sum(1 for kind, _ in instructions if kind == 'jr_v0')
        print('compiler :', args.compiler)
        print('version  :', comment(elf) or '<none>')
        print('flags    :', ' '.join([args.opt, *extra]))
        print('direct j :', jumps, ' jr v0:', jr_v0)
        ok = jumps > 0 or jr_v0 > 0
        print('tail-call codegen:', 'YES' if ok else 'no')
        return 0 if ok else 1


if __name__ == '__main__':
    raise SystemExit(main())
