"""Build one recovered source with every available CodeWarrior PS2 compiler.

The default target is all local mwccps2.exe builds under
decomp/build/toolchains. A build that fails its licence check is reported as a
toolchain result, not as a source failure, so the matrix stays useful when a
retail compiler build cannot run on this host.

Usage:

    python decomp/tools/compiler_matrix.py \
        --address 0x29fb20 --jobs 4

    python decomp/tools/compiler_matrix.py \
        --address 0x29fb20 \
        --compiler decomp/build/toolchains/3.0-011126/mwccps2.exe
"""

import argparse
import concurrent.futures
import json
from pathlib import Path
import subprocess
import sys
import tempfile

from build_function import build
from match import Elf, compare


def find_compilers(pattern):
    return sorted(Path("decomp/build/toolchains").glob(pattern))


def run_one(job):
    entry, compiler, source, address, opt, retail, objdump = job
    with tempfile.TemporaryDirectory(prefix="compiler-matrix-") as folder:
        output = Path(folder) / "candidate.elf"
        try:
            build(compiler.resolve(), Path("decomp/build/toolchains/ps2dev/ee/"
                                           "bin/mips64r5900el-ps2-elf-ld.bfd.exe").resolve(),
                  source.resolve(), output, f"{address:#x}", entry["symbol"], opt,
                  diagnostics=subprocess.PIPE)
        except subprocess.CalledProcessError as error:
            detail = error.stdout or error.stderr or b""
            if isinstance(detail, bytes):
                detail = detail.decode(errors="replace")
            first = [line for line in detail.splitlines()
                     if "Error" in line or "FLEXlm" in line or "license" in line
                     or "License" in line]
            return {
                "compiler": compiler.name + f" ({compiler.parent.name})",
                "status": "toolchain",
                "detail": first[:2] or ["build failed"],
            }
        except (OSError, subprocess.SubprocessError, ValueError) as error:
            return {"compiler": compiler.parent.name, "status": "error",
                    "detail": [str(error)]}
        try:
            result = compare(retail, Elf(output), address, int(entry["size"]),
                             entry["symbol"], objdump)
        except (OSError, ValueError, IndexError) as error:
            return {"compiler": compiler.parent.name, "status": "error",
                    "detail": [str(error)]}
        return {
            "compiler": compiler.parent.name,
            "status": "match" if result["match"] else "diff",
            "differing_words": result.get("differing_words",
                                          len(result.get("word_differences") or [])),
            "candidate_size": result.get("candidate_size"),
        }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("manifest", type=Path,
                        default=Path("decomp/config/retail-functions.json"),
                        nargs="?")
    parser.add_argument("--address", action="append", default=[])
    parser.add_argument("--compiler", action="append", default=[],
                        help="mwccps2.exe path; repeatable")
    parser.add_argument("--opt", default="-O3")
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--objdump", type=Path,
                        default=Path("decomp/build/toolchains/ps2dev/ee/bin/"
                                     "mips64r5900el-ps2-elf-objdump.exe"))
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()

    manifest_dir = args.manifest.resolve().parent
    config = json.loads(args.manifest.read_text(encoding="utf-8"))
    retail = Elf((manifest_dir / config["original"]).resolve())
    selected = {int(item, 0) for item in args.address}
    entries = [entry for entry in config["functions"]
               if not selected or int(entry["address"], 0) in selected]
    if not entries:
        parser.error("no matching manifest entries")

    compilers = ([Path(item) for item in args.compiler]
                 if args.compiler else find_compilers("*/mwccps2.exe"))
    if not compilers:
        parser.error("no mwccps2.exe found under decomp/build/toolchains")

    jobs = []
    for entry in entries:
        address = int(entry["address"], 0)
        source = (manifest_dir / entry["variants"][0]["source"]).resolve()
        for compiler in compilers:
            jobs.append((entry, compiler, source, address, args.opt, retail,
                         args.objdump.resolve()))

    results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = list(pool.map(run_one, jobs))

    if args.json:
        print(json.dumps(results, indent=2))
    else:
        print(f"{'address':<12} {'compiler':<28} {'result':<10} detail")
        for entry, result in zip((job[0] for job in jobs), results):
            detail = result.get("detail", [""])
            print(f"{entry['address']:<12} {result['compiler']:<28} "
                  f"{result['status']:<10} "
                  f"{result.get('differing_words', '') or ''} "
                  f"{detail[0] if detail else ''}")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, TypeError) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
