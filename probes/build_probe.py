"""Compile an independent PS2 probe with CodeWarrior and link it with GNU ld."""

import argparse
from pathlib import Path
import subprocess
import tempfile


def build(compiler, linker, source, output, optimisation, entry, *, extra_flags=(), diagnostics=None):
    with tempfile.TemporaryDirectory(prefix="ps2-probe-") as temporary:
        obj = Path(temporary) / "probe.o"
        subprocess.run(
            [str(compiler), "-c", optimisation, *extra_flags, "-o", str(obj), str(source)],
            check=True, timeout=30, stdout=diagnostics,
        )
        subprocess.run(
            [str(linker), "-m", "elf32lr5900", "-Ttext", "0x100000",
             "-e", entry, "-o", str(output), str(obj)],
            check=True, timeout=30, stdout=diagnostics,
        )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("compiler", type=Path)
    parser.add_argument("linker", type=Path)
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--opt", choices=["-O2", "-O3"], required=True)
    parser.add_argument("--entry", default="probe_value")
    args = parser.parse_args()
    build(args.compiler.resolve(), args.linker.resolve(), args.source.resolve(),
          args.output.resolve(), args.opt, args.entry)
