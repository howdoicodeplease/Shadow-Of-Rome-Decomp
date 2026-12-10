"""Run decomp-permuter against a near-miss function, with the retail gate.

The permuter works on a single C function and a relocatable target object. Our
targets are linked functions in SLES_529.50, so this wrapper:

1. compiles the supplied C base with the recorded CodeWarrior build;
2. builds the exact target object by patching the base object's differing
   words with the retail words;
3. writes the permuter work directory (`base.c`, `target.o`, `compile.sh`,
   `settings.toml`) and runs the real decomp-permuter;
4. re-verifies every better permuter output with `build_function` against
   retail, not with the permuter's score;
5. optionally feeds the best source into another round.

    python -B decomp/tools/permute.py --target decomp/config/permuter/0x2aa590.json --minutes 3 --rounds 2 --jobs 8

The target JSON:

    {
      "address": "0x2aa590",
      "function": "ev_work_pull_id",
      "size": 256,
      "source": "decomp/build/permuter/0x2aa590/base.c",
      "compiler": "3.0.1b119-040914",
      "opt": "-O3",
      "extra_flags": ["-Cpp_exceptions=off", "-sdatathreshold=0", "-opt", "full", "-O3"],
      "defsyms": ["retail_malloc__13classWORK_MANFUiUiUiUi=0x16f040", "g_addr_4e69e0=0x4e69e0"]
    }

`source` must be C (not C++): the permuter's parser and compile script need a
single C function. `function` is both the link symbol and the permuter's
`func_name`; it need not be the retail mangled name.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
ROOT = DECOMP.parent
BUILD = DECOMP / "build"
PERMUTER = TOOLS / "ext" / "decomp-permuter" / "permuter.py"
OBJDUMP = BUILD / "toolchains" / "ps2dev" / "ee" / "bin" / "mips64r5900el-ps2-elf-objdump.exe"
GIT_BIN = Path(r"C:\Program Files\Git\bin")
STRAWBERRY_BIN = Path(r"C:\Strawberry\c\bin")

sys.path.insert(0, str(TOOLS))


def resolve(value: str | Path) -> Path:
    path = Path(value)
    return path if path.is_absolute() else ROOT / path


def read_json(path: Path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def write_compile_script(path: Path, target: dict):
    compiler = str(target["compiler_path"]).replace("\\", "/")
    flags = [str(item) for item in target.get("extra_flags", ())]
    if target["opt"] not in flags:
        flags.append(target["opt"])
    include = target.get("include_path")
    if include:
        flags.append(f"-I{str(include).replace(chr(92), '/')}")
    body = "#!/bin/bash\n"
    body += f'MWCC="{compiler}"\n'
    strip = str(TOOLS / "perm_strip.py").replace("\\", "/")
    body += f'python -B "{strip}" "$1" "$1.perm.c"\n'
    body += '"$MWCC" -c ' + target["opt"] + ' ' + " ".join(f'"{item}"' if " " in item else item for item in flags)
    body += ' -o "$3" "$1.perm.c"\n'
    path.write_bytes(body.encode("utf-8"))


def compile_object(target: dict, source: Path, output: Path):
    compiler = target["compiler_path"]
    flags = [str(item) for item in target.get("extra_flags", ())]
    if target["opt"] not in flags:
        flags.append(target["opt"])
    include = target.get("include_path")
    command = [str(compiler), "-c", target["opt"], *flags]
    if include:
        command += [f"-I{include}"]
    command += ["-o", str(output), str(source)]
    with output.with_suffix(".log").open("w", encoding="utf-8") as log:
        subprocess.run(command, stdout=log, stderr=log, stdin=subprocess.DEVNULL,
                       timeout=120, check=True)


def text_section(data: bytearray):
    if data[:4] != b"\x7fELF" or data[4] != 1:
        raise ValueError("not an ELF32 little-endian object")
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    shentsize = struct.unpack_from("<H", data, 0x2e)[0]
    shnum = struct.unpack_from("<H", data, 0x30)[0]
    shstrndx = struct.unpack_from("<H", data, 0x32)[0]
    sections = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize)
                for i in range(shnum)]
    strtab = sections[shstrndx]
    base = strtab[4]

    def name(section):
        start = base + section[0]
        end = data.index(0, start)
        return bytes(data[start:end]).decode()

    for section in sections:
        if name(section) == ".text":
            return section[4], section[5]
    raise ValueError("no .text section")


def patch_target_object(target: dict, base_source: Path, work: Path, diff_pcs):
    obj = work / "target.o"
    compile_object(target, base_source, obj)
    data = bytearray(obj.read_bytes())
    section_offset, section_size = text_section(data)
    expected = target["expected"]
    address = target["address_int"]
    for pc in diff_pcs:
        relative = pc - address
        if relative < 0 or relative + 4 > section_size:
            raise ValueError(f"diff {pc:#x} outside .text")
        data[section_offset + relative:section_offset + relative + 4] = \
            expected[relative:relative + 4]
    obj.write_bytes(data)
    return obj


def measure(target: dict, elf_path: Path):
    sys.path.insert(0, str(TOOLS))
    import match_lab as lab
    elf = lab.Elf(str(elf_path))
    start, length = elf.function(target["function"])
    if start != target["address_int"]:
        raise ValueError(f"function at {start:#x}, expected {target['address_int']:#x}")
    code = elf.loaded_bytes(start, length)
    expected = target["expected"]
    size = target["size_int"]
    diff_pcs = [target["address_int"] + offset
                for offset in range(0, min(len(code), size), 4)
                if code[offset:offset + 4] != expected[offset:offset + 4]]
    if len(code) != size:
        diff_pcs.append(-1)
    return len(diff_pcs), length, diff_pcs


def build_source(target: dict, source: Path, out: Path):
    sys.path.insert(0, str(TOOLS))
    from build_function import build
    from perm_strip import strip
    import match_lab as lab
    prepared = out.with_name(out.stem + ".perm.c")
    prepared.write_text(strip(source.read_text(encoding="utf-8", errors="replace")),
                        encoding="utf-8")
    with (out.with_suffix(".log")).open("w", encoding="utf-8") as log:
        build(target["compiler_path"], lab.LINKER, prepared, out,
              hex(target["address_int"]), target["function"], target["opt"],
              extra_flags=target["flags"], defsyms=target["defsyms"],
              diagnostics=log, gp=target.get("gp"), rodata=target.get("rodata"),
              sdata=target.get("sdata"))


def output_candidates(work: Path):
    candidates = []
    for folder in work.glob("output-*"):
        score_file = folder / "score.txt"
        source = folder / "source.c"
        if not score_file.is_file() or not source.is_file():
            continue
        try:
            score = int(score_file.read_text(encoding="utf-8").strip())
        except ValueError:
            continue
        candidates.append((score, folder, source))
    candidates.sort(key=lambda item: (item[0], item[1].name))
    return candidates


def run_permuter(target: dict, work: Path, minutes: float, jobs: int, round_number: int):
    env = os.environ.copy()
    prefix = [str(GIT_BIN), str(STRAWBERRY_BIN)]
    env["PATH"] = os.pathsep.join(prefix + [env.get("PATH", "")])
    log = work / f"run-{round_number}.log"
    command = [sys.executable, "-B", str(PERMUTER), str(work),
               "-j", str(jobs), "--stop-on-zero"]
    print(f"round {round_number}: permuter for {minutes:g} min, log {log}", flush=True)
    try:
        with log.open("w", encoding="utf-8") as stream:
            process = subprocess.Popen(
                command, cwd=ROOT, env=env, stdout=stream, stderr=stream,
                stdin=subprocess.DEVNULL,
            )
        try:
            process.wait(timeout=minutes * 60)
        except subprocess.TimeoutExpired:
            print("  time budget reached; stopping the permuter tree", flush=True)
            subprocess.run(["taskkill", "/PID", str(process.pid), "/T", "/F"],
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            process.wait(timeout=30)
    except OSError as error:
        raise SystemExit(f"permuter failed: {error}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--target", type=Path, required=True)
    parser.add_argument("--minutes", type=float, default=5,
                        help="permuter minutes per round")
    parser.add_argument("--rounds", type=int, default=2)
    parser.add_argument("--jobs", type=int, default=8)
    parser.add_argument("--out", type=Path, default=None)
    args = parser.parse_args()
    if args.minutes <= 0 or args.rounds < 1 or args.jobs < 1:
        parser.error("minutes, rounds and jobs must be positive")
    if not PERMUTER.is_file():
        raise SystemExit(f"decomp-permuter missing at {PERMUTER}")

    sys.path.insert(0, str(TOOLS))
    import match_lab as lab

    target = read_json(resolve(args.target))
    source = resolve(target["source"])
    if not source.is_file():
        raise SystemExit(f"base source missing: {source}")
    compile_source = resolve(target.get("compile_source") or target["source"])
    if not compile_source.is_file():
        raise SystemExit(f"compile source missing: {compile_source}")
    target["address_int"] = int(str(target["address"]), 16)
    target["size_int"] = int(target["size"])
    target["function"] = str(target["function"] or target.get("symbol"))
    target["expected"] = lab.Elf(lab.ELF_PATH).loaded_bytes(target["address_int"], target["size_int"])
    compiler = str(target.get("compiler", "3.0.1b119-040914"))
    target["compiler_path"] = (resolve(compiler) if ("/" in compiler or "\\" in compiler)
                               else BUILD / "toolchains" / compiler / "mwccps2.exe")
    if not target["compiler_path"].is_file():
        raise SystemExit(f"compiler missing: {target['compiler_path']}")
    target["flags"] = [str(item) for item in target.get("extra_flags", ())]
    if target["opt"] not in target["flags"]:
        target["flags"].append(target["opt"])
    include = target.get("include")
    target["include_path"] = resolve(include) if include else None
    target["defsyms"] = tuple(str(item) for item in target.get("defsyms", []))

    work = resolve(args.out) if args.out else BUILD / "permuter-run" / target["address"]
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True, exist_ok=True)

    check = work / "base-check.elf"
    build_source(target, compile_source, check)
    words, length, diff_pcs = measure(target, check)
    print(f"base: {words} word(s) off, length {length}/{target['size_int']}, "
          f"diffs {[hex(pc) for pc in diff_pcs[:8]]}", flush=True)
    if length != target["size_int"]:
        raise SystemExit("base length differs from retail; patch target needs a same-size near miss")
    if not diff_pcs:
        print("base already exact")
        return

    patch_target_object(target, compile_source, work, diff_pcs)
    shutil.copyfile(source, work / "base.c")
    write_compile_script(work / "compile.sh", target)
    objdump = str(OBJDUMP).replace("\\", "/")
    settings = (
        'compiler_type = "mwcc"\n'
        f'func_name = "{target.get("source_function") or target["function"]}"\n'
        f'objdump_command = \'"{objdump}" -drz -m mips:4300\'\n'
    )
    (work / "settings.toml").write_text(settings, encoding="utf-8")

    best_words = words
    best_source = source
    best_elf = check
    for round_number in range(1, args.rounds + 1):
        run_permuter(target, work, args.minutes, args.jobs, round_number)
        candidates = output_candidates(work)
        if not candidates:
            print("  no improved permuter output", flush=True)
            break
        improved = False
        for score, folder, candidate in candidates:
            out = work / f"checked-{folder.name}.elf"
            try:
                build_source(target, candidate, out)
                candidate_words, candidate_length, _ = measure(target, out)
            except Exception as error:
                print(f"  {folder.name}: verification failed: {error}", flush=True)
                continue
            print(f"  {folder.name} score={score} -> {candidate_words} words, "
                  f"length {candidate_length}", flush=True)
            if candidate_words < best_words:
                best_words = candidate_words
                best_source = candidate
                best_elf = out
                improved = True
            if candidate_words == 0:
                break
        if best_words == 0:
            break
        if not improved:
            print("  no candidate improved the retail word count", flush=True)
            break
        shutil.copyfile(best_source, work / "base.c")
        check = work / f"round-{round_number}.elf"
        build_source(target, best_source, check)
        print(f"  new base: {best_words} word(s) off", flush=True)

    shutil.copyfile(best_source, work / "best.c")
    if best_elf and Path(best_elf).is_file():
        shutil.copyfile(best_elf, work / "best.elf")
    report = dict(
        address=target["address"], function=target["function"],
        size=target["size_int"], base_words=words, best_words=best_words,
        best_source=str(work / "best.c"), best_elf=str(work / "best.elf"),
        exact=best_words == 0, log=str(work / "run-1.log"),
    )
    (work / "report.json").write_text(json.dumps(report, indent=2) + "\n",
                                      encoding="utf-8")
    print(f"best: {best_words} word(s) off; {work / 'best.c'}")
    if best_words == 0:
        print("EXACT: verify in the unit and register with register_function.py")


if __name__ == "__main__":
    main()
