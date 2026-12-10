"""Byte-neutral source-shape search for near-miss CodeWarrior PS2 functions.

This is the missing "last mile" tool between a decompiler draft and the
register/scheduler tie. It takes one target config, generates source variants
that should not change semantics (operand order, declaration order, statement
order, scope blocks, plus explicit replacements), compiles each with the
recorded compiler/flags, and ranks them by differing words.

    python -B decomp/tools/regsearch.py --target decomp/config/regsearch/0x2aa590.json --minutes 3 --jobs 4

The target JSON records everything the build needs:

    {
      "address": "0x2aa590",
      "symbol": "ev_work_pull_id__10classEVENTFv",
      "size": 256,
      "source": "decomp/build/near-manual/0x2aa590/best.cpp",
      "include": "decomp/build/near-manual/0x2aa590",
      "compiler": "3.0.1b119-040914",
      "opt": "-O3",
      "extra_flags": ["-Cpp_exceptions=off", "-sdatathreshold=0", "-opt", "full", "-O3"],
      "defsyms": ["retail_malloc__13classWORK_MANFUiUiUiUi=0x16f040"],
      "auto": "all",
      "variants": "decomp/config/regsearch/0x2aa590.variants.json"
    }

`variants` is an optional JSON list of {"name": str, "edits": [[old, new], ...]}.
Edits are applied in order; a variant whose old text is missing is skipped.

The search only *proposes*: the compiler and the retail-byte comparison decide.
Nothing is registered. Exact results are written to the report and best.cpp;
use `register_function.py` after putting the source in its unit.
"""

from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
from hashlib import sha256
import json
import re
import shutil
import sys
from pathlib import Path
from time import monotonic, time

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
ROOT = DECOMP.parent
BUILD = DECOMP / "build"
sys.path.insert(0, str(TOOLS))

import match_lab as lab  # noqa: E402
from build_function import build  # noqa: E402


DEFAULT_FLAGS = ("-Cpp_exceptions=off", "-sdatathreshold=0", "-opt", "full")
HELPERS = (
    "dpadd", "dpsub", "dpmul", "dpdiv", "dpcmp", "dpneg", "dptofp", "dptoli",
    "dptoul", "fptodp", "fptosi", "fptoui", "litodp", "_dpflt", "_dpfle",
    "_dpfeq", "_dpfge", "_dpfgt", "_f_ulltof", "_f_lltof", "_f_ulltod",
    "_f_lltod",
)
DECL = re.compile(
    r"^\s*(?:(?:unsigned|signed|const|volatile|struct|class|void|int|char|short|long|float|double|bool)\b"
    r"|[A-Za-z_]\w*(?:\s*\*+)?\b)[^;{}()]*;\s*$"
)
OPERAND = re.compile(
    r"(?<![+\-*/%&|^=<>!])"
    r"([A-Za-z_]\w*(?:\[[^\]]*\])?(?:->\w+)?)"
    r"\s*([+*|&^])\s*"
    r"([A-Za-z_]\w*(?:\[[^\]]*\])?(?:->\w+)?)"
    r"(?![+\-*/%&|^=])"
)


def resolve(value: str | Path) -> Path:
    path = Path(value)
    return path if path.is_absolute() else ROOT / path


def load_target(path: Path) -> dict:
    target = json.loads(path.read_text(encoding="utf-8"))
    source = resolve(target["source"])
    if not source.is_file():
        raise SystemExit(f"source missing: {source}")
    target["source_path"] = source
    target["address_int"] = int(str(target["address"]), 16)
    target["size_int"] = int(target["size"])
    include = target.get("include")
    target["include_path"] = resolve(include) if include else source.parent
    compiler = str(target.get("compiler", "3.0b38-030307"))
    if "/" in compiler or "\\" in compiler or compiler.lower().endswith(".exe"):
        target["compiler_path"] = resolve(compiler)
    else:
        target["compiler_path"] = BUILD / "toolchains" / compiler / "mwccps2.exe"
    if not target["compiler_path"].is_file():
        raise SystemExit(f"compiler missing: {target['compiler_path']}")
    variants = target.get("variants")
    target["variants_path"] = resolve(variants) if variants else None
    return target


def build_flags(target: dict) -> list[str]:
    opt = str(target.get("opt", "-O3"))
    flags = [str(item) for item in target.get("extra_flags", DEFAULT_FLAGS)]
    if not flags or flags[-1] != opt:
        flags.append(opt)
    include = target["include_path"]
    marker = f"-I{include}"
    if not any(flag.lower() == marker.lower() for flag in flags):
        flags.append(marker)
    return flags


def build_defsyms(target: dict) -> tuple[str, ...]:
    items = [str(item) for item in target.get("defsyms", [])]
    names = {item.split("=", 1)[0] for item in items}
    items += [f"{name}=0x0" for name in HELPERS if name not in names]
    return tuple(items)


def load_spec(path: Path | None):
    if path is None or not path.is_file():
        return []
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except ValueError as error:
        print(f"variant spec unreadable: {error}")
        return []
    return [item for item in data if isinstance(item, dict) and item.get("edits")]


def apply_spec(text: str, item: dict):
    value = text
    for edit in item.get("edits", []):
        old, new = str(edit[0]), str(edit[1])
        if old not in value:
            return None
        value = value.replace(old, new)
    return value


def spec_variants(text: str, spec, combine: int):
    for item in spec:
        value = apply_spec(text, item)
        if value is not None and value != text:
            yield str(item.get("name") or "spec"), value
    if combine < 2:
        return
    import itertools
    for size in range(2, min(combine, len(spec)) + 1):
        for group in itertools.combinations(spec, size):
            value = text
            for item in group:
                value = apply_spec(value, item)
                if value is None:
                    break
            if value is not None and value != text:
                yield "+".join(str(item.get("name") or "spec") for item in group), value


def auto_variants(text: str, mode: str):
    if mode == "none":
        return
    lines = text.split("\n")
    all_lines = mode == "all"

    if all_lines or mode == "decl":
        indices = [i for i, line in enumerate(lines)
                   if DECL.match(line) and not line.lstrip().startswith(("#", "//"))]
        for left, right in zip(indices, indices[1:]):
            if right == left + 1:
                copy = lines[:]
                copy[left], copy[right] = copy[right], copy[left]
                yield f"decl-adj-{left}", "\n".join(copy)
        for offset, left in enumerate(indices):
            for right in indices[offset + 1:]:
                if right - left > 8:
                    continue
                copy = lines[:]
                copy[left], copy[right] = copy[right], copy[left]
                yield f"decl-{left}-{right}", "\n".join(copy)

    if all_lines or mode == "operand":
        for index, line in enumerate(lines):
            stripped = line.lstrip()
            if stripped.startswith(("#", "//", "asm")) or '"' in line or "'" in line:
                continue
            for match in OPERAND.finditer(line):
                left, op, right = match.groups()
                if left == right:
                    continue
                changed = line[:match.start()] + f"{right} {op} {left}" + line[match.end():]
                copy = lines[:]
                copy[index] = changed
                yield f"operand-{index}-{match.start()}", "\n".join(copy)

    if all_lines or mode == "block":
        for index, line in enumerate(lines):
            stripped = line.lstrip()
            if not stripped.endswith(";") or stripped.startswith(("#", "//", "asm")):
                continue
            if any(word in stripped for word in ("return ", "break", "continue", "goto ")):
                continue
            indent = line[:len(line) - len(stripped)]
            copy = lines[:]
            copy[index] = f"{indent}{{ {stripped} }}"
            yield f"block-{index}", "\n".join(copy)

    if all_lines or mode == "lines":
        for index in range(len(lines) - 1):
            left, right = lines[index], lines[index + 1]
            if not left.strip() or not right.strip():
                continue
            if left.lstrip().startswith(("#", "//")) or right.lstrip().startswith(("#", "//")):
                continue
            copy = lines[:]
            copy[index], copy[index + 1] = copy[index + 1], copy[index]
            yield f"lines-{index}", "\n".join(copy)


def generate(target: dict, max_variants: int, mode: str, combine: int = 1,
             base_text: str | None = None):
    base = base_text if base_text is not None else target["source_path"].read_text(encoding="utf-8")
    seen = {sha256(base.encode("utf-8")).digest()}
    variants = [("base", base)]
    spec = load_spec(target.get("variants_path"))
    candidates = list(spec_variants(base, spec, combine))
    candidates += list(auto_variants(base, mode))
    for name, text in candidates:
        digest = sha256(text.encode("utf-8")).digest()
        if digest in seen:
            continue
        seen.add(digest)
        variants.append((name, text))
        if len(variants) >= max_variants:
            break
    return variants


def measure(elf_path: Path, target: dict, expected: bytes):
    elf = lab.Elf(str(elf_path))
    start, length = elf.function(target["symbol"])
    if start != target["address_int"]:
        raise ValueError(f"address {start:#x} != {target['address_int']:#x}")
    code = elf.loaded_bytes(start, length)
    size = target["size_int"]
    count = min(len(code), size) & ~3
    diff = sum(1 for offset in range(0, count, 4)
               if code[offset:offset + 4] != expected[offset:offset + 4])
    diff += abs(len(code) - size) // 4
    return diff, len(code), len(code) == size and diff == 0


def evaluate(target: dict, flags, defsyms, expected, root: Path, name: str, text: str):
    safe = re.sub(r"[^A-Za-z0-9_.-]+", "_", name)[:80]
    folder = root / safe
    folder.mkdir(parents=True, exist_ok=True)
    source = folder / "candidate.cpp"
    source.write_text(text, encoding="utf-8")
    elf = folder / "candidate.elf"
    log = folder / "build.log"
    try:
        with log.open("w", encoding="utf-8") as diagnostics:
            build(target["compiler_path"], lab.LINKER, source, elf,
                  hex(target["address_int"]), target["symbol"], target["opt"],
                  extra_flags=flags, defsyms=defsyms, diagnostics=diagnostics,
                  gp=target.get("gp"), rodata=target.get("rodata"),
                  sdata=target.get("sdata"))
        diff, length, exact = measure(elf, target, expected)
        return dict(name=name, exact=exact, diff=diff, length=length,
                    source=str(source), elf=str(elf))
    except Exception as error:  # compiler, linker and symbol errors all mean "no form"
        return dict(name=name, exact=False, diff=10 ** 9, length=0,
                    source=str(source), error=f"{type(error).__name__}: {error}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--target", type=Path, required=True,
                        help="target JSON (see module docstring)")
    parser.add_argument("--minutes", type=float, default=5)
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--max-variants", type=int, default=200)
    parser.add_argument("--auto", default=None,
                        choices=("none", "decl", "operand", "block", "lines", "all"))
    parser.add_argument("--combine", type=int, default=1,
                        help="combine up to N explicit spec forms (2+ for pairs)")
    parser.add_argument("--rounds", type=int, default=1,
                        help="beam rounds: feed a neutral best form into the next round")
    parser.add_argument("--out", type=Path, default=None)
    args = parser.parse_args()
    if args.minutes <= 0 or args.jobs < 1 or args.max_variants < 1 or args.rounds < 1:
        parser.error("minutes, jobs, rounds and max-variants must be positive")

    target = load_target(resolve(args.target))
    mode = args.auto or str(target.get("auto", "all"))
    root = resolve(args.out) if args.out else BUILD / "regsearch" / target["address"]
    root.mkdir(parents=True, exist_ok=True)
    flags = build_flags(target)
    defsyms = build_defsyms(target)
    retail = lab.Elf(lab.ELF_PATH)
    expected = retail.loaded_bytes(target["address_int"], target["size_int"])
    print(f"compiler {target['compiler_path'].name}, opt {target['opt']}, out {root}",
          flush=True)
    results = []
    seen = set()
    deadline = monotonic() + args.minutes * 60
    started = time()
    current = target["source_path"].read_text(encoding="utf-8")
    for round_number in range(1, args.rounds + 1):
        if monotonic() >= deadline:
            print("deadline reached before round", round_number, flush=True)
            break
        variants = generate(target, args.max_variants, mode, args.combine,
                            base_text=current)
        tasks = []
        for name, text in variants:
            digest = sha256(text.encode("utf-8")).digest()
            if digest in seen:
                continue
            seen.add(digest)
            tasks.append((f"r{round_number}-{name}", text))
        if not tasks:
            print(f"round {round_number}: no new forms", flush=True)
            break
        print(f"round {round_number}: {len(tasks)} variants", flush=True)
        round_results = []
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            pending = {
                pool.submit(evaluate, target, flags, defsyms, expected, root, name, text): name
                for name, text in tasks
            }
            for index, future in enumerate(as_completed(pending), 1):
                result = future.result()
                round_results.append(result)
                results.append(result)
                if index % 10 == 0 or result.get("exact"):
                    print(f"  {index}/{len(pending)}: {result['name']} "
                          f"diff={result['diff']} len={result['length']}", flush=True)
                if monotonic() >= deadline and index < len(pending):
                    print("  deadline reached; keeping completed forms", flush=True)
                    break
        if any(result.get("exact") for result in round_results):
            break
        best_diff = min(result["diff"] for result in round_results)
        seeds = [result for result in round_results
                 if result["diff"] == best_diff and not result["exact"]
                 and not result["name"].endswith("base")
                 and result.get("source") and Path(result["source"]).is_file()]
        if not seeds or round_number >= args.rounds:
            break
        seeds.sort(key=lambda result: (len(result["name"]), result["name"]))
        current = Path(seeds[0]["source"]).read_text(encoding="utf-8")
        print(f"round seed: {seeds[0]['name']} diff={best_diff}", flush=True)

    results.sort(key=lambda item: (not item["exact"], item["diff"],
                                   abs(item["length"] - target["size_int"]),
                                   item["name"]))
    best = results[0]
    if best.get("source") and Path(best["source"]).is_file():
        shutil.copyfile(best["source"], root / "best.cpp")
        if best.get("elf") and Path(best["elf"]).is_file():
            shutil.copyfile(best["elf"], root / "best.elf")
    report = dict(
        address=target["address"], symbol=target["symbol"], size=target["size_int"],
        source=str(target["source_path"]), compiler=str(target["compiler_path"]),
        opt=target["opt"], elapsed=round(time() - started, 1),
        variants=results, best=best,
    )
    (root / "report.json").write_text(json.dumps(report, indent=2) + "\n",
                                      encoding="utf-8")
    print("best:", best["name"], "exact" if best["exact"] else f"diff={best['diff']}",
          "len", best["length"])
    for result in results[:10]:
        print(f"  {result['name']:<32} diff={result['diff']:<3} len={result['length']}")
    if best["exact"]:
        print("EXACT source:", root / "best.cpp")
        print("Next: place it in its unit and register with register_function.py.")
    print("report:", root / "report.json")


if __name__ == "__main__":
    main()
