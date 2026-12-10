"""Rebuild the standalone PS2 relocation probes and verify their byte deltas."""

import argparse
import json
from pathlib import Path
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from match import Elf, compare


PROBES = (
    ("relocation.c", "probe_read_external", "probe_external", 0x108100, 8,
     {"address": "0x100004", "expected": "0x8f820080", "actual": "0x8f820084"}),
    ("call_relocation.c", "probe_call_external", "probe_callee", 0x101000, 32,
     {"address": "0x100008", "expected": "0xc040400", "actual": "0xc040401"}),
)
ADDRESS = 0x100000


def check(compiler, linker, directory, probe):
    source, function, external, address, size, delta = probe
    obj = directory / "probe.o"
    source_path = Path(__file__).with_name(source).resolve()
    subprocess.run(
        [str(compiler), "-c", "-O3", "-o", str(obj), str(source_path)],
        check=True, stdout=sys.stderr, timeout=30,
    )
    outputs = []
    for index, target in enumerate((address, address, address + 4)):
        output = directory / f"linked-{index}.elf"
        subprocess.run(
            [str(linker), "-m", "elf32lr5900", "-Ttext", hex(ADDRESS),
             "-e", function, f"--defsym={external}={target:#x}",
             "-o", str(output), str(obj)],
            check=True, stdout=sys.stderr, timeout=30,
        )
        outputs.append(Elf(output))
    reference, repeat, shifted = outputs
    exact = compare(reference, repeat, ADDRESS, size, function)
    different = compare(reference, shifted, ADDRESS, size, function)
    if not exact["match"] or different["match"] or different["word_differences"] != [delta]:
        raise ValueError(f"unexpected byte comparison result for {function}")
    return {"function": function, "verified_bytes": size,
            "function_sha256": exact["original_function_sha256"], "shifted_word": delta}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("compiler", type=Path)
    parser.add_argument("linker", type=Path)
    args = parser.parse_args()
    try:
        with tempfile.TemporaryDirectory(prefix="ps2-relocations-") as directory:
            results = [
                check(args.compiler.resolve(), args.linker.resolve(), Path(directory), probe)
                for probe in PROBES
            ]
        print(json.dumps({"verified_functions": len(results),
                          "verified_bytes": sum(item["verified_bytes"] for item in results),
                          "functions": results}, indent=2))
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        parser.exit(2, f"error: {error}\n")
