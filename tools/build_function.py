"""Compile a recovered source with CodeWarrior for PS2 and link it at its retail address.

The adapter mirrors decomp/probes/build_probe.py, but places the function at
the address it occupies in the retail executable instead of a fixed test
address, so that match.py / run_matches.py can compare it against SLES_529.50.

The include directory of the source file and of its parent are added with -I,
and -cwd include makes quoted includes resolve relative to the file that
contains them, so a header can include its neighbours and a source in
decomp/src/<translation unit>/ can still reach decomp/src/include/. mwccps2.exe
otherwise resolves quoted includes against the current working directory and
fails with "the file ... cannot be opened".
"""

import argparse
from pathlib import Path
import subprocess
import tempfile


def build(compiler, linker, source, output, address, entry, optimisation,
          extra_flags=(), diagnostics=None, defsyms=(), gp=None, rodata=None,
          sdata=None, data=None):
    with tempfile.TemporaryDirectory(prefix="retail-function-") as folder:
        obj = Path(folder) / "function.o"
        subprocess.run(
            [str(compiler), "-c", optimisation, "-cwd", "include",
             f"-I{source.parent}", f"-I{source.parent.parent}",
             # decomp/src last, so a draft outside src/ (scaffold, staging)
             # can still include "include/vu0.h" and the other headers.
             f"-I{Path(__file__).resolve().parent.parent / 'src'}", *extra_flags,
             "-o", str(obj), str(source)],
            check=True, timeout=60, stdout=diagnostics, stderr=diagnostics,
        )
        placement = ["-Ttext", address]
        if gp is not None or rodata is not None or sdata is not None or data is not None:
            # GNU ld derives _gp from the linked small-data section and will
            # reject R_MIPS_GPREL16 against the retail symbols. A script that
            # pins _gp to the retail .reginfo value makes those relocations
            # resolve to the retail displacements. The other output sections
            # are only here to keep the script self-contained.
            #
            # `rodata` pins the section that holds compiler-generated jump
            # tables, so a switch can reproduce the retail table address.
            # `sdata` pins the small-data section (constant pools emitted when
            # -sdatathreshold is nonzero), so gp-relative pool loads reproduce
            # retail displacements.
            script = Path(folder) / "layout.ld"
            body = (
                "SECTIONS\n"
                "{\n"
                f"  . = {address};\n"
                "  .text : { *(.text) }\n"
            )
            if rodata is not None:
                body += (
                    f"  . = {rodata};\n"
                    "  .rodata : { *(.rodata) }\n"
                )
            else:
                body += "  .rodata : { *(.rodata) }\n"
            if sdata is not None:
                body += f"  . = {sdata};\n"
            body += "  .sdata : { *(.sdata) }\n"
            if data is not None:
                # `data` pins .data, where CodeWarrior puts the initializer
                # of a local aggregate that holds addresses (for example a
                # table of function pointers), so its lui/addiu matches.
                body += f"  . = {data};\n"
            body += (
                "  .data : { *(.data) }\n"
                "  .bss : { *(.bss) }\n"
            )
            if gp is not None:
                body += f"  _gp = {gp};\n"
            body += "}\n"
            script.write_text(body, encoding="ascii")
            placement = ["-T", str(script)]
        subprocess.run(
            [str(linker), "-m", "elf32lr5900", *placement,
             "-e", entry, *[f"--defsym={item}" for item in defsyms],
             "-o", str(output), str(obj)],
            check=True, timeout=60, stdout=diagnostics, stderr=diagnostics,
        )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("compiler", type=Path)
    parser.add_argument("linker", type=Path)
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--address", required=True, help="retail virtual address, e.g. 0x13d0c0")
    parser.add_argument("--entry", required=True, help="linked function symbol name")
    parser.add_argument("--opt", required=True, help="optimisation flag, e.g. -O3")
    parser.add_argument("--flag", action="append", default=[],
                        help="extra compiler flag, repeatable")
    parser.add_argument("--defsym", action="append", default=[],
                        help="linker symbol definition NAME=VALUE, repeatable")
    parser.add_argument("--gp", default=None,
                        help="pin _gp to this retail address for gp-relative sources")
    parser.add_argument("--rodata", default=None,
                        help="pin .rodata (jump tables) to this retail address")
    parser.add_argument("--sdata", default=None,
                        help="pin .sdata (gp-relative constant pools) to this retail address")
    parser.add_argument("--data", default=None,
                        help="pin .data (local aggregate initializers) to this retail address")
    args = parser.parse_args()
    build(args.compiler.resolve(), args.linker.resolve(), args.source.resolve(),
          args.output.resolve(), args.address, args.entry, args.opt, args.flag,
          defsyms=args.defsym, gp=args.gp, rodata=args.rodata,
          sdata=args.sdata, data=args.data)
