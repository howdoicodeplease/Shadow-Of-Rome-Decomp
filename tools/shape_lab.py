"""Try many source spellings of one recovered function and rank the results.

The manual loop in this project is: edit the generated source, rebuild, compare
the words, repeat. shape_lab automates that loop for the remaining partials and
for new candidates. It applies a catalogue of source-shape transforms to the
current source, compiles them in parallel with the manifest's own toolchain and
command, and reports the variants with the fewest differing words.

Transforms deliberately stay close to the shapes this project has already
proven are source-controlled:

  early return      if/else with returns -> inverted guard + early return
  local result      if/else with returns -> one local result and a shared return
  swapped arms      if/else -> inverted guard with the arms exchanged
  signed/unsigned   widen casts in either direction
  add order         `(char *)base + index + off` -> `(char *)(index + base) + off`
  pads              remove the alignment pad, or place it at other arm ends
  conditions        `> 0`/`!= 0`/`== 0` spellings

Usage:

    python decomp/tools/shape_lab.py decomp/config/retail-functions.json \
        --partials --jobs 8

    python decomp/tools/shape_lab.py decomp/config/retail-functions.json \
        --address 0x29fb20 --depth 2

The tool never edits decomp/src and never changes the manifest. Variants live
under decomp/build/shape-lab.
"""

import argparse
import collections
import concurrent.futures
import hashlib
import itertools
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile

from match import Elf, compare


def brace_end(text, start):
    """Index of the `}` matching the `{` at `start`, or None."""
    depth = 0
    for index in range(start, len(text)):
        if text[index] == "{":
            depth += 1
        elif text[index] == "}":
            depth -= 1
            if depth == 0:
                return index
    return None


def paren_end(text, start):
    """Index of the `)` matching the `(` at `start`, or None."""
    depth = 0
    for index in range(start, len(text)):
        if text[index] == "(":
            depth += 1
        elif text[index] == ")":
            depth -= 1
            if depth == 0:
                return index
    return None


def find_if_else(text):
    """(indent, condition, then body, else body, end) for the first if/else."""
    match = re.search(r"(?m)^([ \t]*)if\s*\(", text)
    if not match:
        return None
    indent = match.group(1)
    open_paren = text.index("(", match.start())
    close_paren = paren_end(text, open_paren)
    if close_paren is None:
        return None
    condition = text[open_paren + 1:close_paren].strip()
    then_open = text.find("{", close_paren)
    if then_open < 0:
        return None
    then_close = brace_end(text, then_open)
    if then_close is None:
        return None
    then_body = text[then_open + 1:then_close]
    position = then_close + 1
    while position < len(text) and text[position].isspace():
        position += 1
    if not text.startswith("else", position):
        return None
    else_open = text.find("{", position + 4)
    if else_open < 0:
        return None
    else_close = brace_end(text, else_open)
    if else_close is None:
        return None
    return (match.start(), indent, condition, then_body,
            text[else_open + 1:else_close], else_close + 1)


def final_return(body):
    """(body without its last return, return expression) or None."""
    match = re.search(r"(?m)^[ \t]*return\s+(.+?);\s*$", body)
    if not match:
        return None
    expression = match.group(1)
    before = body[:match.start()].rstrip()
    return before, expression


def negate(condition):
    """A readable negation of a simple condition."""
    condition = condition.strip()
    while condition.startswith("(") and condition.endswith(")"):
        inner = condition[1:-1].strip()
        if paren_end(condition, 0) != len(condition) - 1:
            break
        condition = inner
    pairs = [("!=", "=="), ("==", "!="), (">=", "<"), ("<=", ">"),
             (">", "<="), ("<", ">=")]
    for old, new in pairs:
        if old in condition:
            return condition.replace(old, new, 1)
    return f"!({condition})"


def early_return(source):
    shape = find_if_else(source)
    if shape is None:
        return None
    indent, condition, then_body, else_body, end = shape[1:]
    then = final_return(then_body)
    other = final_return(else_body)
    if then is None or other is None:
        return None
    then_code, then_value = then
    else_code, else_value = other
    block = (f"{indent}if ({negate(condition)}) {{\n"
             f"{else_code}\n{indent}    return {else_value};\n"
             f"{indent}}}\n{then_code}\n"
             f"{indent}return {then_value};")
    return source[:shape[0]] + block + source[end:]


def local_result(source):
    shape = find_if_else(source)
    if shape is None:
        return None
    indent, condition, then_body, else_body, end = shape[1:]
    then = final_return(then_body)
    other = final_return(else_body)
    if then is None or other is None:
        return None
    then_code, then_value = then
    else_code, else_value = other
    signature = re.search(r"(?m)^([A-Za-z_][\w \t\*]*?)\s+[\w:~]+\s*\(", source)
    return_type = signature.group(1).strip() if signature else "unsigned int"
    block = (f"{indent}{return_type} result;\n"
             f"{indent}if ({condition}) {{\n{then_code}\n"
             f"{indent}    result = {then_value};\n{indent}}}\n"
             f"{indent}else {{\n{else_code}\n"
             f"{indent}    result = {else_value};\n{indent}}}\n"
             f"{indent}return result;")
    return source[:shape[0]] + block + source[end:]


def swapped_arms(source):
    shape = find_if_else(source)
    if shape is None:
        return None
    indent, condition, then_body, else_body, end = shape[1:]
    block = (f"{indent}if ({negate(condition)}) {{\n{else_body}\n{indent}}}\n"
             f"{indent}else {{\n{then_body}\n{indent}}}")
    return source[:shape[0]] + block + source[end:]


def replace_casts(source, old, new):
    return source.replace(f"*({old}*)", f"*({new}*)")


def signed_short(source):
    return replace_casts(source, "unsigned short", "short")


def unsigned_short(source):
    return replace_casts(source, "short", "unsigned short")


def signed_char(source):
    return replace_casts(source, "unsigned char", "signed char")


def unsigned_char(source):
    return replace_casts(source, "signed char", "unsigned char")


def unsigned_int(source):
    return replace_casts(source, "int", "unsigned int")


def add_order(source):
    pattern = re.compile(
        r"\(char \*\)([A-Za-z_][A-Za-z0-9_]*) \+ (.+?) \+ ([0-9]+)")

    def swap(match):
        base, index, offset = match.groups()
        return f"(char *)({index} + (unsigned int){base}) + {offset}"

    return pattern.sub(swap, source)


def remove_pads(source):
    return re.sub(r"(?m)^[ \t]*asm\(\"nop\"\);.*\n", "", source)


def pad_arms(source):
    lines = source.splitlines()
    output = []
    for line in lines:
        if re.fullmatch(r"[ \t]*}", line):
            output.append('    asm("nop");   // shape-lab pad')
        output.append(line)
    return "\n".join(output) + ("\n" if source.endswith("\n") else "")


def pad_before_return(source):
    lines = source.splitlines()
    output = []
    for line in lines:
        if re.match(r"[ \t]*return\b", line):
            output.append('    asm("nop");   // shape-lab pad')
        output.append(line)
    return "\n".join(output) + ("\n" if source.endswith("\n") else "")


def condition_more(source):
    return re.sub(r"(\S+)\s*>\s*0\b", r"\1 != 0", source)


def condition_equal(source):
    return re.sub(r"(\S+)\s*==\s*0\b", r"!\1", source)


def drop_zero_compare(source):
    # `(x != 0)` -> `(x)`, `(x == 0)` -> `!(x)` in conditions.
    source = re.sub(r"\(([^()]+)\s*!=\s*0\)", r"(\1)", source)
    return re.sub(r"\(([^()]+)\s*==\s*0\)", r"!(\1)", source)


def add_zero_compare(source):
    # `(x)` -> `(x != 0)` inside `if (...)`; leaves other calls alone.
    return re.sub(r"if\s*\(\(([^()]+)\)\)", r"if ((\1 != 0))", source)


def fold_minus_one(source):
    return re.sub(r"\+\s*-(?=\d)", "- ", source)


def fold_plus_one(source):
    return re.sub(r"-\s*-(?=\d)", "+ ", source)


TRANSFORMS = [
    ("early-return", early_return),
    ("local-result", local_result),
    ("swap-arms", swapped_arms),
    ("signed-short", signed_short),
    ("unsigned-short", unsigned_short),
    ("signed-char", signed_char),
    ("unsigned-char", unsigned_char),
    ("unsigned-int", unsigned_int),
    ("add-order", add_order),
    ("remove-pads", remove_pads),
    ("pad-arms", pad_arms),
    ("pad-return", pad_before_return),
    ("condition-!=0", condition_more),
    ("condition-!x", condition_equal),
    ("drop-zero-compare", drop_zero_compare),
    ("add-zero-compare", add_zero_compare),
    ("fold-minus-one", fold_minus_one),
    ("fold-plus-one", fold_plus_one),
]


def rewrite_includes(source, include_root):
    """Make quoted project includes absolute so a variant can live anywhere."""
    def replace(match):
        target = include_root / match.group(1)
        return f'#include "{target.as_posix()}"'

    return re.sub(r'#include "((?:\.\./)*include/[^"]+)"', replace, source)


def variant_sources(source, depth=2):
    """Base, single transforms, then pairs, deduplicated by text hash."""
    found = {"base": source}
    singles = []
    for name, transform in TRANSFORMS:
        try:
            candidate = transform(source)
        except (ValueError, IndexError, KeyError, TypeError):
            continue
        if not candidate or candidate == source:
            continue
        singles.append((name, candidate))
        found.setdefault(name, candidate)
    if depth < 2:
        unique = {}
        for name, text in found.items():
            digest = hashlib.sha256(text.encode("utf-8")).hexdigest()[:16]
            unique.setdefault(digest, (name, text))
        return list(unique.values())
    for (name_a, text_a), (name_b, transform) in itertools.product(
            singles, TRANSFORMS):
        try:
            candidate = transform(text_a)
        except (ValueError, IndexError, KeyError, TypeError):
            continue
        if not candidate or candidate == source:
            continue
        found.setdefault(f"{name_a}+{name_b}", candidate)
    unique = {}
    for name, text in found.items():
        digest = hashlib.sha256(text.encode("utf-8")).hexdigest()[:16]
        unique.setdefault(digest, (name, text))
    return list(unique.values())


def suggestion(best):
    """A likely next transform from the instruction differences."""
    differences = best.get("word_differences") or []
    expected = " ".join(item.get("expected_instruction") or ""
                        for item in differences)
    actual = " ".join(item.get("actual_instruction") or ""
                      for item in differences)
    if "addu" in expected and "addu" in actual:
        return "try add-order / index-first"
    if ("lh" in expected and "lhu" in actual) or (
            "lbu" in expected and "lb " in actual):
        return "try signed-short / signed-char"
    if "sltiu" in expected and "slti" in actual:
        return "try an unsigned comparison"
    if "nop" in expected and "nop" not in actual:
        return "try pad-arms / pad-return"
    if expected.count("lw ") > actual.count("lw "):
        return "try hoisting the repeated pointer load"
    if "addiu" in expected and "ori" in actual:
        return "try a different constant/address expression"
    return "likely scheduling or register allocation"


def run_variant(job):
    name, source, entry, manifest_dir, source_dir, output, retail, objdump = job
    path = output / f"{name}.cpp"
    path.write_text(source, encoding="utf-8")
    candidate_path = output / f"{name}.elf"
    command = [str(part).replace("{source}", str(path))
               .replace("{output}", str(candidate_path))
               for part in entry["variants"][0]["command"]]
    try:
        completed = subprocess.run(
            command, cwd=manifest_dir, capture_output=True, text=True,
            timeout=60, errors="replace")
    except (OSError, subprocess.SubprocessError) as error:
        return {"variant": name, "error": str(error),
                "address": entry["address"]}
    if completed.returncode:
        detail = (completed.stderr or completed.stdout or "").strip().splitlines()
        return {"variant": name,
                "error": "\n".join(detail[-3:]) or "build failed",
                "address": entry["address"]}
    try:
        candidate = Elf(candidate_path)
        result = compare(retail, candidate, int(entry["address"], 0),
                         int(entry["size"]), entry["symbol"], objdump)
    except (OSError, ValueError) as error:
        return {"variant": name, "error": str(error),
                "address": entry["address"]}
    result["variant"] = name
    result["source"] = str(path)
    result["address"] = entry["address"]
    result["difference_count"] = len(result.get("word_differences") or [])
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("manifest", type=Path)
    parser.add_argument("--address", action="append", default=[])
    parser.add_argument("--partials", action="store_true",
                        help="select every partial from the ledger")
    parser.add_argument("--jobs", type=int, default=8)
    parser.add_argument("--depth", type=int, default=2,
                        help="1 for single transforms, 2 to include pairs")
    parser.add_argument("--out", type=Path, default=Path("decomp/build/shape-lab"))
    args = parser.parse_args()

    manifest = json.loads(args.manifest.read_text(encoding="utf-8"))
    manifest_dir = args.manifest.resolve().parent
    retail_path = (manifest_dir / manifest["original"]).resolve()
    retail = Elf(retail_path)
    include_root = (manifest_dir / "../src").resolve()
    objdump = Path("decomp/build/toolchains/ps2dev/ee/bin/"
                   "mips64r5900el-ps2-elf-objdump.exe").resolve()

    selected = {int(item, 0) for item in args.address}
    if args.partials:
        state = Path("decomp/build/retail-functions.results.json")
        if state.exists():
            saved = json.loads(state.read_text(encoding="utf-8"))
            for entry in saved.get("functions", []):
                best = entry.get("best") or {}
                if best and not best.get("match"):
                    selected.add(int(entry["id"].split(":")[0], 0))
    if not selected:
        parser.error("select at least one function with --address or --partials")

    entries = [entry for entry in manifest["functions"]
               if int(entry["address"], 0) in selected]
    jobs = []
    for entry in entries:
        address = int(entry["address"], 0)
        original = (manifest_dir / entry["variants"][0]["source"]).resolve()
        source = original.read_text(encoding="utf-8")
        source = rewrite_includes(source, include_root)
        output = (args.out / f"{address:#x}").resolve()
        output.mkdir(parents=True, exist_ok=True)
        for name, text in variant_sources(source, args.depth):
            jobs.append((name, text, entry, manifest_dir, original.parent,
                         output, retail, objdump))

    results = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = [pool.submit(run_variant, job) for job in jobs]
        for future in concurrent.futures.as_completed(futures):
            result = future.result()
            results.setdefault(result.get("address", "?"), []).append(result)

    summary = {}
    for address, items in results.items():
        items.sort(key=lambda item: (
            item.get("error") is not None,
            item.get("difference_count", 10 ** 9)))
        best = items[0]
        summary[address] = {"best": best, "attempts": items}
        status = "ERROR" if best.get("error") else (
            "MATCH" if best.get("match")
            else f"diff {best.get('difference_count')}")
        print(f"{address}  {status:<12} {best.get('variant')}")
        if best.get("error"):
            print(f"    {best['error'].splitlines()[-1]}")
        elif not best.get("match"):
            print(f"    {suggestion(best)}")
    report = Path(args.out) / "report.json"
    report.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(f"\nvariants built: {len(jobs)}   report: {report}")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, TypeError, IndexError) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
