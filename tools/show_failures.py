"""Show retail code beside the recovered source for functions that did not verify.

Reads a results ledger, finds every range whose best attempt is not an exact
match, and prints the retail disassembly over the recovered statements so the
difference can be attributed to the source, the member resolution or the
compiler.

Usage:

    python decomp/tools/show_failures.py SLES_529.50 \
        --manifest decomp/config/retail-functions.json \
        --state decomp/build/retail-functions.results.json \
        --objdump decomp/build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-objdump.exe
"""

import argparse
import json
from pathlib import Path
import sys
import tempfile

from match import Elf
from r5900 import disassemble
from shape_lab import suggestion


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--manifest", type=Path, required=True)
    parser.add_argument("--state", type=Path, required=True)
    parser.add_argument("--objdump", type=Path, required=True)
    args = parser.parse_args()

    elf = Elf(args.elf)
    manifest = json.loads(args.manifest.read_text(encoding="utf-8"))
    state = json.loads(args.state.read_text(encoding="utf-8"))
    if state.get("original_sha256") != elf.sha256:
        raise ValueError("results ledger SHA-256 differs from the executable")

    entries = {entry["id"]: entry for entry in state["functions"]}
    functions = {f"{int(f['address'], 0):#x}:{f['size']}": f
                 for f in manifest["functions"]}
    failures = [identifier for identifier, entry in entries.items()
                if not (entry.get("best") or {}).get("match")]
    if not failures:
        print("all recorded functions verify")
        return 0

    printed = 0
    with tempfile.TemporaryDirectory(prefix="show-failures-") as folder:
        for identifier in sorted(failures):
            entry = functions.get(identifier)
            if entry is None:
                print(f"== {identifier} no longer in the manifest")
                continue
            address_text, size_text = identifier.split(":")
            address, size = int(address_text, 16), int(size_text, 10)
            print(f"== {identifier} {entry['symbol']}")
            for line in disassemble(args.objdump, folder,
                                    elf.loaded_bytes(address, size), address):
                print(f"   retail  {line}")
            best = entries[identifier].get("best") or {}
            words = best.get("word_differences") or []
            for word in words[:12]:
                print(f"   differs {word.get('address')} "
                      f"{word.get('expected_instruction')} != "
                      f"{word.get('actual_instruction')}")
            if not words and best.get("differing_words"):
                print(f"   differs {best['differing_words']} words "
                      f"(details not retained in the compact ledger)")
            print(f"   next     {suggestion(best)}")
            print(f"   lab      python decomp/tools/shape_lab.py "
                  f"{args.manifest} --address {identifier.split(':')[0]}")
            source = Path("decomp/src").joinpath(
                *Path(entry["variants"][0]["source"]).parts[2:])
            if source.is_dir():
                files = sorted(source.glob("*.cpp"))
                source = files[0] if len(files) == 1 else source
            if source.is_file():
                for line in source.read_text(encoding="utf-8").splitlines():
                    stripped = line.strip()
                    if stripped and not stripped.startswith(("//", "#")):
                        print(f"   source  {stripped}")
            elif source.exists():
                for file in sorted(source.glob("*.cpp")):
                    for line in file.read_text(encoding="utf-8").splitlines():
                        stripped = line.strip()
                        if stripped and not stripped.startswith(("//", "#")):
                            print(f"   source  {stripped}")
            print()
            printed += 1
    print(f"{printed} failing ranges")
    return 1


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, TypeError, IndexError) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
