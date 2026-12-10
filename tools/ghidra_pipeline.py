"""Ghidra-assisted recovery pipeline for Shadow of Rome.

This tool automates the mechanical part of the corpus workflow. It does *not*
try to pretend that Ghidra can reproduce the retail 2.4.1.01 code generator:
it mines shape-friendly functions, batches them through a headless Ghidra
decompiler, drafts self-contained candidate C, searches a small set of source
shapes, and reports only byte-exact results. Nothing is written to ``decomp/src``
or the manifest unless ``apply --apply`` is given.

Stages
------
scan       classify the full 5,456-entry debug table and rank candidates
decompile  run BatchDecompile.java over the ranked candidates
draft      sanitise the decompiled C into self-contained candidate sources
try        compile each candidate/variant and compare against the retail bytes
apply      append only byte-identical results to the manifest and run the gates

Examples
--------
    python decomp/tools/ghidra_pipeline.py scan --limit 300
    python decomp/tools/ghidra_pipeline.py decompile --limit 120
    python decomp/tools/ghidra_pipeline.py draft
    python decomp/tools/ghidra_pipeline.py try --jobs 4
    python decomp/tools/ghidra_pipeline.py apply --apply
"""

from __future__ import annotations

import argparse
import concurrent.futures
import io
import json
import os
import re
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
ROOT = DECOMP.parent
ELF_PATH = ROOT / "SLES_529.50"
RETAIL = DECOMP / "build" / "retail-functions.json"
MANIFEST = DECOMP / "config" / "retail-functions.json"
WORK = DECOMP / "build" / "ghidra-pipeline"
DRAFTS = WORK / "drafts"
MATCHES = WORK / "matches"
GHIDRA = DECOMP / "build" / "toolchains" / "ghidra" / "ghidra_12.1.2_PUBLIC"
SCRIPT_DIR = DECOMP / "build" / "ghidra-scripts"
PROJECT_DIR = DECOMP / "build" / "ghidra-projects"
PROJECT = "ShadowOfRome"
PROGRAM = "SLES_529.50"

sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / "build"))
from match import Elf  # noqa: E402
from decode import decode_word  # noqa: E402
import dwarf1  # noqa: E402
import derive_trivial  # noqa: E402
from build_function import build  # noqa: E402

COMPILER = DECOMP / "build" / "toolchains" / "3.0-011126" / "mwccps2.exe"
MATCHING_CC = COMPILER.parent.parent / "matching-cc" / "mwccps2.exe"
COMPILER_24 = DECOMP / "build" / "toolchains" / "2.4-001213" / "mwccps2.exe"
LINKER = DECOMP / "build" / "toolchains" / "ps2dev" / "ee" / "bin" / "mips64r5900el-ps2-elf-ld.bfd.exe"
LMGR = DECOMP / "build" / "toolchains" / "3.0-011126" / "LMGR326B.dll"
LMGR_24 = DECOMP / "build" / "toolchains" / "2.4-001213" / "LMGR326B.dll"
GCC_DLL = DECOMP / "build" / "toolchains" / "ps2dev" / "ee" / "bin" / "libgcc_s_dw2-1.dll"
ZSTD_DLL = DECOMP / "build" / "toolchains" / "ps2dev" / "ee" / "bin" / "libzstd.dll"

COMMON_INPUTS = [
    "../tools/build_function.py",
    "../build/toolchains/3.0-011126/mwccps2.exe",
    "E:/New folder/decomp/build/toolchains/3.0-011126/LMGR326B.dll",
    "../build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe",
    "../build/toolchains/ps2dev/ee/bin/libgcc_s_dw2-1.dll",
    "../build/toolchains/ps2dev/ee/bin/libzstd.dll",
]


# ---------------------------------------------------------------------------
# scanning

def load_tables():
    reference = json.loads(RETAIL.read_text(encoding="utf-8"))
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    configured = {int(e["address"], 0) for e in manifest["functions"]}
    functions = {int(f["address"], 0): f for f in reference["functions"]}
    return reference, functions, configured


def decode_instructions(elf: Elf, entry):
    address = int(entry["address"], 0)
    size = int(entry["size"])
    raw = bytes.fromhex(elf.code(address, size).hex())
    return [decode_word(int.from_bytes(raw[i:i + 4], "little"))
            for i in range(0, len(raw), 4)]


def is_tail_call(ins):
    if any(t.startswith("jr") and "v0" in t for t in ins):
        return True
    return any(t.startswith("j ") for t in ins[-3:])


def classify(elf: Elf, entry):
    ins = decode_instructions(elf, entry)
    size = int(entry["size"])
    text = " | ".join(ins)
    calls = any("jal" in t or "jalr" in t for t in ins)
    tail = is_tail_call(ins)
    branches = sum(1 for t in ins[:-1] if any(
        t.startswith(k) for k in ("beq", "bne", "b ", "bltz", "bgez", "blez", "bgtz")))
    stores = sum(1 for t in ins if t.startswith(("sw ", "sh ", "sb ", "sd ", "sq ")))
    loads = sum(1 for t in ins if t.startswith(("lw ", "lh ", "lb ", "ld ", "lq ")))
    fpu = any(t.startswith(("op0x11", "op0x31", "op0x39", "op0x3b")) for t in ins)
    cop = any(t.startswith(("op0x10", "op0x12")) for t in ins)
    switch = "jr v0" in text
    reasons = []
    if tail:
        reasons.append("tail-call")
    if calls:
        reasons.append("calls")
    if switch:
        reasons.append("switch-or-tail")
    if branches > 2:
        reasons.append("branches")
    if size > 260:
        reasons.append("large")
    if fpu:
        reasons.append("fpu")
    if cop:
        reasons.append("coprocessor")
    score = 100.0
    score -= 80 if tail else 0
    score -= 35 if calls else 0
    score -= 18 * max(0, branches - 1)
    score -= size / 24.0
    score += 2.0 * stores
    score -= 4.0 * loads
    score -= 20 if fpu else 0
    score -= 20 if cop else 0
    return {
        "address": entry["address"],
        "size": size,
        "name": entry["names"][0],
        "score": round(score, 2),
        "branches": branches,
        "stores": stores,
        "loads": loads,
        "fpu": fpu,
        "reasons": reasons,
        "eligible": not tail and not calls and not fpu and not cop and size <= 260 and branches <= 2,
    }


def cmd_scan(args):
    reference, functions, configured = load_tables()
    elf = Elf(str(ELF_PATH))
    rows = []
    for address, entry in functions.items():
        if address in configured:
            continue
        info = classify(elf, entry)
        blocked = {"tail-call", "switch-or-tail", "fpu", "coprocessor"}
        if not getattr(args, "allow_calls", False):
            blocked.add("calls")
        info["eligible"] = (
            not any(r in blocked for r in info["reasons"])
            and info["branches"] <= args.branches
            and info["size"] <= args.max_size
        )
        info["unit"] = entry.get("compilation_units", [{}])[0].get("source", "")
        rows.append(info)
    rows.sort(key=lambda r: (-r["score"], r["size"], int(r["address"], 0)))
    eligible = [r for r in rows if r["eligible"]]
    WORK.mkdir(parents=True, exist_ok=True)
    payload = {
        "total_unverified": len(rows),
        "eligible": len(eligible),
        "candidates": rows,
    }
    (WORK / "candidates.json").write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    print(f"unverified={len(rows)} eligible={len(eligible)} -> {WORK / 'candidates.json'}")
    for row in eligible[:args.limit]:
        print(f"  {row['address']:>10} {row['size']:>4}  {row['score']:>6}  {row['name']}")
    if len(eligible) > args.limit:
        print(f"  ... {len(eligible) - args.limit} more eligible")


# ---------------------------------------------------------------------------
# decompile

def cmd_decompile(args):
    payload = json.loads((WORK / "candidates.json").read_text(encoding="utf-8"))
    rows = [r for r in payload["candidates"] if r["eligible"]][:args.limit]
    if args.addresses:
        rows = [r for r in payload["candidates"]
                if int(r["address"], 16) in {int(a, 0) for a in args.addresses}]
    addresses = [r["address"] for r in rows]
    WORK.mkdir(parents=True, exist_ok=True)
    addr_file = WORK / "addresses.txt"
    addr_file.write_text("\n".join(addresses) + "\n", encoding="ascii")
    out_file = WORK / "drafts.txt"
    env = os.environ.copy()
    env["JAVA_HOME"] = str(Path(os.environ.get("JAVA_HOME", r"C:\Program Files\Java\jdk-22")))
    command = [
        str(GHIDRA / "support" / "analyzeHeadless.bat"),
        str(PROJECT_DIR), PROJECT, "-process", PROGRAM, "-noanalysis",
        "-scriptPath", str(SCRIPT_DIR), "-postScript", "BatchDecompile.java",
        str(addr_file), str(out_file),
    ]
    print("running:", " ".join(command[:6]), "...")
    result = subprocess.run(command, env=env, capture_output=True, text=True,
                            timeout=args.timeout)
    tail = "\n".join((result.stdout or "").splitlines()[-8:])
    if tail:
        print(tail)
    if result.returncode != 0:
        print((result.stderr or "")[-2000:])
        raise SystemExit(f"headless failed with {result.returncode}")
    print(f"wrote {out_file} for {len(addresses)} addresses")


# ---------------------------------------------------------------------------
# draft sanitising

GHIDRA_TYPES = {
    "undefined1": "unsigned char",
    "undefined2": "unsigned short",
    "undefined4": "unsigned int",
    "undefined8": "unsigned long",
    "undefined": "int",
    "uint": "unsigned int",
    "ushort": "unsigned short",
    "ulong": "unsigned long",
    "byte": "unsigned char",
    "code": "void",
}

SCALAR_TYPES = {
    "char", "signed char", "unsigned char", "short", "unsigned short",
    "int", "unsigned int", "long", "unsigned long", "float", "double",
    "bool", "void",
}

HARD_MARKERS = ("CONCAT44", "ZEXT48", "SUB84", "SEXT", "__int128", "SYNC(", "EI()",
                "DI()", "FUN_", "(code *)", "switch", "caseD_", "in_zero",
                "in_t0", "in_register")


def parse_drafts(path: Path):
    records = {}
    if not path.exists():
        return records
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    current = None
    section = None
    for line in lines:
        if line.startswith("@@ADDR "):
            raw = line.split()[1]
            addr = f"0x{int(raw, 16):x}"
            current = {"address": addr, "asm": [], "c": [], "locals": []}
            records[addr] = current
            section = None
        elif line.startswith("@@NAME ") and current is not None:
            current["name"] = line.split(None, 1)[1]
        elif line.startswith("@@BYTES ") and current is not None:
            current["bytes"] = line.split(None, 1)[1]
        elif line == "@@ASM":
            section = "asm"
        elif line == "@@C":
            section = "c"
        elif line == "@@LOCALS":
            section = "locals"
        elif line == "@@END":
            section = None
        elif current is not None and section == "asm":
            current["asm"].append(line)
        elif current is not None and section == "c":
            current["c"].append(line)
        elif current is not None and section == "locals":
            parts = line.split("\t")
            if len(parts) >= 2:
                current["locals"].append({
                    "name": parts[0],
                    "storage": parts[1],
                    "type": parts[2] if len(parts) > 2 else "",
                })
    return records


def balanced_block(text, start):
    depth = 0
    for i in range(start, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return i
    return None


def function_body(c_text):
    start = c_text.find("{")
    if start < 0:
        return None
    end = balanced_block(c_text, start)
    if end is None:
        return None
    return c_text[start + 1:end]


def type_is_pointer(spelling):
    return spelling.endswith("*")


def sanitize_type(spelling):
    for gh, c in GHIDRA_TYPES.items():
        spelling = re.sub(rf"\b{gh}\b", c, spelling)
    return spelling


def signature(entry, data):
    offsets = entry.get("subprogram_offsets") or []
    if not offsets:
        return None
    try:
        sub = dwarf1.subprogram(data, int(offsets[0], 16), codewarrior=True, include_locals=True)
    except Exception:
        return None
    linkage = sub.get("linkage_name") or ""
    if not linkage:
        return None
    try:
        cls, dem_params, name, _ = derive_trivial.demangle(linkage)
    except Exception:
        return None
    ret_kind = sub.get("return_type", {})
    ret = derive_trivial.RETURN_SPELLING.get(ret_kind.get("fundamental_type"), None)
    if ret is None:
        ref = ret_kind.get("type_reference", {})
        if ref.get("name") and type_is_pointer(f"{ref['name']}*"):
            ret = f"{ref['name']}*"
        else:
            ret = "int"
    formals = sub.get("formal_parameters") or []
    if cls:
        formals = [p for p in formals if p.get("name") != "this"]
    names = [p.get("name") or f"p{i}" for i, p in enumerate(formals)]
    if len(names) != len(dem_params):
        return None
    params = [f"{sanitize_type(t)} {n}" for t, n in zip(dem_params, names)]
    for p in params:
        base = p.split()[-2].replace("*", "")
        if base in SCALAR_TYPES or base in ("classEMNPC_CORE", "classCHARACTER", "classOM"):
            continue
        if not type_is_pointer(p.split()[-2]):
            # by-value aggregate: too risky for a self-contained TU
            if not p.split()[-2].startswith("class"):
                continue
    return {
        "linkage": linkage,
        "class": cls,
        "name": name,
        "return": ret,
        "params": params,
        "names": names,
    }


def synthesize_signature(record):
    """Build a signature from the Ghidra C when DWARF has no linkage name.

    Some retail functions have a DWARF range but no linkage name (static or
    stripped records).  Ghidra still decompiled them with a usable prototype,
    so the draft can be built from that prototype instead.
    """
    text = "\n".join(record.get("c", []))
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    match = re.search(
        r"^[ \t]*([A-Za-z_][\w \t\*]*?)\s+([A-Za-z_]\w*)\s*\(([^)]*)\)\s*$",
        text, re.MULTILINE)
    if not match:
        return None
    ret = " ".join(match.group(1).split())
    name = match.group(2)
    raw = match.group(3).strip()
    params = []
    names = []
    if raw and raw != "void":
        for index, part in enumerate(p.strip() for p in raw.split(",")):
            if not part:
                continue
            if " " not in part:
                part = "int " + part
            spelling, param = part.rsplit(" ", 1)
            spelling = sanitize_type(spelling.strip())
            if not param or param.startswith("param_"):
                param = "param_%d" % (index + 1)
            params.append("%s %s" % (spelling, param))
            names.append(param)
    return {
        "linkage": name,
        "class": None,
        "name": name,
        "return": sanitize_type(ret),
        "params": params,
        "names": names,
    }


GP_BASE = 0x4b8a70


def rewrite_globals(body):
    # Ghidra names fixed-address data uRam005039e1 / iRam... / bRam... etc.
    def repl(match):
        kind, digits = match.group(1), match.group(2)
        address = int(digits, 16)
        if kind.startswith('p'):
            ctype = {
                "pi": "int *", "pu": "unsigned int *", "pf": "float *",
                "ps": "short *", "pb": "unsigned char *", "pc": "signed char *",
                "pd": "double *",
            }.get(kind, "void *")
        else:
            ctype = {
                "u": "unsigned int",
                "i": "int",
                "b": "unsigned char",
                "s": "unsigned short",
                "c": "signed char",
                "l": "unsigned long",
                "f": "float",
                "d": "double",
            }.get(kind, "unsigned int")
        return f"*(%s*)0x%x" % (ctype, address)
    body = re.sub(r"\b(p[iubscfdv]?|[uibscfd])Ram([0-9a-fA-F]{8})\b", repl, body)

    def gp_replacement(match):
        kind, digits = match.group(1), match.group(2)
        offset = int.from_bytes(bytes.fromhex(digits), 'little', signed=True)
        address = (GP_BASE + offset) & 0xffffffff
        ctype = {
            "i": "int",
            "u": "unsigned int",
            "b": "unsigned char",
            "s": "unsigned short",
            "c": "signed char",
            "l": "unsigned long",
            "p": "int *",
            "pi": "int *",
            "pu": "unsigned int *",
            "pf": "float *",
            "ps": "short *",
            "pb": "unsigned char *",
            "pc": "signed char *",
            "pd": "double *",
            "pv": "void *",
            "f": "float",
            "d": "double",
        }.get(kind, "unsigned int")
        return "*(%s*)0x%x" % (ctype, address)
    body = re.sub(r"\b(p?[iubscfdv])Gp([0-9a-fA-F]{8})\b", gp_replacement, body)

    def gp_offset(match):
        offset = int.from_bytes(bytes.fromhex(match.group(1)), 'little', signed=True)
        return "((unsigned char*)0x%x)" % ((GP_BASE + offset) & 0xffffffff)
    body = re.sub(r"&\s*gp0x([0-9a-fA-F]{8})\b", gp_offset, body)
    body = re.sub(r"\bgp0x([0-9a-fA-F]{8})\b", gp_offset, body)
    body = re.sub(r"\bDAT_([0-9a-fA-F]{8})\b",
                  lambda m: f"*(unsigned int*)0x{int(m.group(1), 16):x}", body)
    body = re.sub(r"\b_DAT_([0-9a-fA-F]{8})\b",
                  lambda m: f"*(unsigned int*)0x{int(m.group(1), 16):x}", body)
    # Ghidra code labels used as values: a bare label is the address.
    body = re.sub(r"&\s*LAB_([0-9a-fA-F]{8})\b",
                  lambda m: f"((unsigned int)0x{int(m.group(1), 16):x})", body)

    def label_repl(match):
        start = match.start()
        prefix = body[body.rfind('\n', 0, start) + 1:start]
        if 'goto' in prefix or body[match.end():match.end() + 1] == ':':
            return match.group(0)
        return '((int)0x%x)' % int(match.group(1), 16)
    body = re.sub(r"\bLAB_([0-9a-fA-F]{8})\b", label_repl, body)
    # Named pointer data: PTR_DAT_00451fe0 is the pointer stored at that
    # address.  `&PTR_DAT_x` is the address of the slot, `PTR_DAT_x` its value.
    body = re.sub(
        r"&\s*PTR_[A-Z]+_([0-9a-fA-F]{8})\b",
        lambda m: f"((unsigned int*)0x{int(m.group(1), 16):x})", body)
    body = re.sub(
        r"\bPTR_[A-Z]+_([0-9a-fA-F]{8})\b",
        lambda m: f"(*(unsigned int*)0x{int(m.group(1), 16):x})", body)
    # Ghidra's underscore-prefixed pointer data marks a slot whose value is a
    # function address; the expression itself is the address of that slot.
    body = re.sub(
        r"&\s*_PTR_[A-Z]+_([0-9a-fA-F]{8})\b",
        lambda m: f"((void*)0x{int(m.group(1), 16):x})", body)
    body = re.sub(
        r"\b_PTR_[A-Z]+_([0-9a-fA-F]{8})\b",
        lambda m: f"((int)0x{int(m.group(1), 16):x})", body)
    # `&*(T*)addr` is just the address; keeping it makes the assignment a
    # pointer-to-integer conversion in the draft.
    body = re.sub(r"&\s*\*\s*\(\s*([A-Za-z_][\w ]*?\*)\s*\)", r"(\1)", body)
    return body


def cast_for_type(spelling):
    spelling = spelling.strip()
    if "float" in spelling:
        return "float"
    if "double" in spelling:
        return "double"
    if "unsigned char" in spelling or "signed char" in spelling or "char" in spelling:
        return "unsigned char"
    if "unsigned short" in spelling:
        return "unsigned short"
    if "short" in spelling:
        return "short"
    if "unsigned long" in spelling:
        return "unsigned long"
    if "long" in spelling:
        return "long"
    if "unsigned" in spelling:
        return "unsigned int"
    if "int" in spelling:
        return "int"
    return "unsigned int"


PTR_VALUE = re.compile(
    r'^\(+\s*(?:\*\s*)?\(\s*unsigned int\s*\*\s*\)\s*0x[0-9a-fA-F]+\s*\)+'
    r'(?:\[[^\]]+\])?$')
POINTER_DECL = re.compile(
    r'(?m)^[ \t]*([A-Za-z_][\w ]*?)\s*\*\s*([A-Za-z_]\w*)\s*(?:=[^;]*)?;')
POINTER_ASSIGN = re.compile(r'^([ \t]*)([A-Za-z_]\w*)\s*=\s*(.+);[ \t]*$', re.MULTILINE)
POINTER_INIT = re.compile(
    r'^([ \t]*)([A-Za-z_][\w ]*?)\s*\*\s*([A-Za-z_]\w*)\s*=\s*(.+);[ \t]*$',
    re.MULTILINE)


def cast_pointer_assignments(body):
    """Give pointer locals the type their declaration promises.

    `int *p; p = (*(unsigned int*)0x451fe0);` is a type error in C++ even
    though the value is an address.  A cast to the declared pointee keeps the
    assignment legal without changing the emitted load.
    """
    types = {}
    for match in POINTER_DECL.finditer(body):
        types[match.group(2)] = ' '.join(match.group(1).split())
    # The class-method `self` declaration is added after the body is rewritten.
    types.setdefault('self', 'unsigned int')

    def repl(match):
        name = match.group(2)
        if name not in types:
            return match.group(0)
        expression = match.group(3).strip()
        pointer_cast = re.match(r'^\(\s*[A-Za-z_][\w ]*\*\s*\)', expression)
        call_expression = re.match(r'^(?:retail_|ext_)[A-Za-z0-9_]+\s*\(', expression)
        if not (PTR_VALUE.match(expression) or pointer_cast or call_expression):
            return match.group(0)
        return '%s%s = (%s*)(%s);' % (match.group(1), name, types[name], expression)

    body = POINTER_ASSIGN.sub(repl, body)

    def init_repl(match):
        base = ' '.join(match.group(2).split())
        expression = match.group(4).strip()
        if not expression.startswith('(void'):
            return match.group(0)
        return '%s%s *%s = (%s*)(%s);' % (match.group(1), base, match.group(3),
                                          base, expression)

    return POINTER_INIT.sub(init_repl, body)


STORE_CAST = re.compile(r'\*\(\s*([A-Za-z_][\w ]*?)\s*\*\*\s*\)\s*\(')


def matching_paren(text, open_index):
    depth = 0
    for index in range(open_index, len(text)):
        if text[index] == '(':
            depth += 1
        elif text[index] == ')':
            depth -= 1
            if depth == 0:
                return index
    return -1


def cast_store_targets(body):
    """Cast a store through a pointer-to-pointer target.

    `*(int **)(expr) = numeric;` is a type error when the right-hand side is an
    integer or a differently typed pointer.  The target's pointee tells us the
    intended type, so cast the value to it.  Statements may span several lines,
    which is why the scan is over the whole body rather than per line.
    """
    edits = []
    for match in STORE_CAST.finditer(body):
        open_index = match.end() - 1
        close = matching_paren(body, open_index)
        if close < 0:
            continue
        rest = re.match(r'\s*=\s*', body[close + 1:])
        if not rest:
            continue
        rhs_start = close + 1 + rest.end()
        depth = 0
        index = rhs_start
        while index < len(body):
            char = body[index]
            if char in '([{':
                depth += 1
            elif char in ')]}':
                if depth == 0:
                    break
                depth -= 1
            elif char == ';' and depth == 0:
                break
            index += 1
        if index >= len(body) or body[index] != ';':
            continue
        rhs = body[rhs_start:index].strip()
        if not rhs or not re.search(r'0x[0-9a-fA-F]+', rhs):
            continue
        base = ' '.join(match.group(1).split())
        edits.append((rhs_start, index, base, rhs))
    for rhs_start, index, base, rhs in reversed(edits):
        body = body[:rhs_start] + '(%s*)(%s)' % (base, rhs) + body[index:]
    return body


def rewrite_body(body, sig, param_names):
    body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    body = re.sub(r"//[^\n]*", "", body)
    body = rewrite_globals(body)
    # Ghidra param_N -> source names
    for index, source in param_names.items():
        body = re.sub(rf"\bparam_{index}\b", source, body)
    body = sanitize_type(body)
    # Force pointer arithmetic through char* for parameter-based offsets.
    for source in set(param_names.values()):
        body = re.sub(
            rf"\(\s*{re.escape(source)}\s*\+\s*(-?0x[0-9a-fA-F]+|-?\d+)\s*\)",
            rf"((char*){source} + \1)",
            body,
        )
        body = re.sub(
            rf"\(\s*{re.escape(source)}\s*\+\s*([A-Za-z_]\w*)\s*\)",
            rf"((char*){source} + \1)",
            body,
        )
    body = body.replace("(char*)(char*)", "(char*)")
    body = re.sub(r"\*this\b", "*(unsigned int*)this", body)
    # Ghidra often treats pointer parameters as int arrays: param_1[9].
    type_by_name = {}
    for spec in sig["params"]:
        bits = spec.rsplit(" ", 1)
        if len(bits) == 2:
            type_by_name[bits[1]] = bits[0]
    if sig["class"]:
        type_by_name["self"] = "unsigned int*"
    for name, spelling in type_by_name.items():
        cast = cast_for_type(spelling)
        body = re.sub(rf"\b{re.escape(name)}\[", rf"(({cast}*){name})[", body)
    # Cast assignments into Ghidra locals to the local's declared type.
    local_types = {}
    for match in re.finditer(r"(?m)^\s*([A-Za-z_][\w ]*?)\s*\*\s*(\w+)\s*;", body):
        local_types[match.group(2)] = match.group(1).strip()
    for name, spelling in local_types.items():
        for source in set(param_names.values()) | {"self"}:
            body = re.sub(
                rf"\b{re.escape(name)}\s*=\s*{re.escape(source)}\s*;",
                rf"{name} = ({spelling}*){source};",
                body,
            )
    pointer_names = set(local_types)
    for spec in sig["params"]:
        bits = spec.rsplit(" ", 1)
        if len(bits) == 2 and "*" in bits[0]:
            pointer_names.add(bits[1])
    if sig["class"]:
        pointer_names.add("self")
    for name in pointer_names:
        body = re.sub(
            rf"\(int\)\s*{re.escape(name)}\s*\+\s*(-?0x[0-9a-fA-F]+|-?\d+)",
            rf"((char*){name} + \1)",
            body,
        )
        body = re.sub(
            rf"(\*\(\s*unsigned int\s*\*\)\([^;]+\))\s*=\s*{re.escape(name)}\s*;",
            rf"\1 = (unsigned int){name};",
            body,
        )
    return cast_store_targets(cast_pointer_assignments(body))


def make_source(record, entry, data, allow=(), sig=None):
    if sig is None:
        sig = signature(entry, data)
    if sig is None:
        return None, "no-signature"
    c_text = "\n".join(record.get("c", []))
    body = function_body(c_text)
    if body is None:
        return None, "no-body"
    markers = [m for m in HARD_MARKERS if m not in allow]
    if any(marker in body for marker in markers):
        return None, "hard-marker"

    params = sig["params"]
    if sig["class"]:
        param_names = {1: "self"}
        for i, name in enumerate(sig["names"], start=2):
            param_names[i] = name
        header = f"class {sig['class']};" if False else ""
        # self-contained placeholder class, no recovered_types.h
        lines = []
        # forward declare any class used in pointer params or return
        all_types = " ".join(params) + " " + sig["return"]
        for clsname in sorted(set(re.findall(r"\b(class[A-Za-z_]\w*|struct[A-Za-z_]\w*)", all_types))):
            if clsname != sig["class"]:
                if clsname.startswith("class"):
                    lines.append(f"class {clsname};")
                else:
                    lines.append(f"struct {clsname};")
        lines.append(f"class {sig['class']} {{")
        lines.append("public:")
        lines.append(f"    {sig['return']} {sig['name']}({', '.join(params)});")
        lines.append("};")
        lines.append("")
        qualifier = f"{sig['return']} {sig['class']}::{sig['name']}({', '.join(params)})"
    else:
        param_names = {i + 1: name for i, name in enumerate(sig["names"])}
        lines = []
        all_types = " ".join(params) + " " + sig["return"]
        for clsname in sorted(set(re.findall(r"\b(class[A-Za-z_]\w*|struct[A-Za-z_]\w*)", all_types))):
            if clsname.startswith("class"):
                lines.append(f"class {clsname};")
            else:
                lines.append(f"struct {clsname};")
        qualifier = f"{sig['return']} {sig['name']}({', '.join(params)})"

    body = rewrite_body(body, sig, param_names)
    if re.search(r"\bparam_\d+\b", body):
        return None, "unmapped-param"
    if sig["class"]:
        body = "    unsigned int* self = (unsigned int*)this;\n" + body
    source = "\n".join(lines + [qualifier, "{", body, "}"]) + "\n"
    return source, None


def invert_if(text):
    match = re.search(r"if\s*\(", text)
    if not match:
        return text
    open_paren = text.index("(", match.start())
    close_paren = None
    depth = 0
    for i in range(open_paren, len(text)):
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                close_paren = i
                break
    if close_paren is None:
        return text
    cond = text[open_paren + 1:close_paren]
    brace = text.find("{", close_paren)
    if brace < 0:
        return text
    end = balanced_block(text, brace)
    if end is None:
        return text
    then_body = text[brace:end + 1]
    rest = text[end + 1:]
    m = re.match(r"\s*else\s*\{", rest)
    if m:
        else_brace = end + 1 + m.end() - 1
        else_end = balanced_block(text, else_brace)
        if else_end is None:
            return text
        else_body = text[else_brace:else_end + 1]
        return (text[:match.start()] + f"if (!({cond})) " + else_body +
                " else " + then_body + text[else_end + 1:])
    return (text[:match.start()] + f"if (!({cond}))" + text[close_paren + 1:])


def invert_early_return(text):
    pattern = re.compile(
        r"if\s*\((?P<cond>[^\n]+)\)\s*\n\s*return\s+(?P<a>[^;]+);\s*\n\s*return\s+(?P<b>[^;]+);",
        re.S)
    m = pattern.search(text)
    if not m:
        return text
    return (text[:m.start()] +
            f"if (!({m.group('cond')})) return {m.group('b')};\n    return {m.group('a')};" +
            text[m.end():])


def cast_returns(text, kind):
    return re.sub(r"return\s+([^;]+);", lambda m: f"return ({kind})({m.group(1)});", text)


def cmd_draft(args):
    reference, functions, configured = load_tables()
    elf = Elf(str(ELF_PATH))
    data = elf.section_data(elf.sections[elf.names.index(".debug")])
    payload = json.loads((WORK / "candidates.json").read_text(encoding="utf-8"))
    eligible = {r["address"]: r for r in payload["candidates"] if r["eligible"]}
    records = parse_drafts(WORK / "drafts.txt")
    DRAFTS.mkdir(parents=True, exist_ok=True)
    made = 0
    skipped = []
    for address, record in records.items():
        entry = functions.get(int(address, 16))
        if entry is None or address not in eligible:
            continue
        source, reason = make_source(record, entry, data)
        if source is None:
            skipped.append({"address": address, "reason": reason})
            continue
        address_hex = f"0x{int(address, 16):x}"
        base = DRAFTS / f"{address_hex}.cpp"
        variants = {"base": source}
        variants["invert-if"] = invert_if(source)
        variants["invert-return"] = invert_early_return(source)
        for name, text in variants.items():
            path = DRAFTS / f"{address_hex}.{name}.cpp"
            path.write_text(text, encoding="utf-8")
        made += 1
    (WORK / "draft-report.json").write_text(json.dumps({"made": made, "skipped": skipped}, indent=2) + "\n", encoding="utf-8")
    print(f"drafted {made} functions; skipped {len(skipped)}")
    for item in skipped[:20]:
        print(f"  {item['address']} {item['reason']}")


# ---------------------------------------------------------------------------
# try

def compile_and_compare(source_path, entry, opt, out_path, compiler, expected=None, flags=()):
    address = int(entry["address"], 0)
    size = int(entry["size"])
    try:
        with open(os.devnull, "w") as devnull:
            build(compiler, LINKER, Path(source_path), Path(out_path),
                  f"0x{address:x}", "candidate_entry", opt, extra_flags=flags, diagnostics=devnull)
        cand = Elf(str(out_path))
        symbol, = cand.functions_at(address)
        _, length = cand.function(symbol)
        actual = cand.code(address, length)
        if expected is None:
            expected = Elf(str(ELF_PATH)).code(address, size)
    except Exception as exc:
        return {"ok": False, "error": str(exc)[:300], "diff": 10**9, "length": 0}
    diffs = sum(actual[i:i + 4] != expected[i:i + 4]
                for i in range(0, max(length, size), 4))
    return {"ok": actual == expected, "error": None, "diff": diffs,
            "length": length, "symbol": symbol}


ATTEMPTS = (
    ("3.0-011126", COMPILER, LMGR, "-O3"),
    ("matching-cc", MATCHING_CC, LMGR, "-O3"),
    ("matching-cc", MATCHING_CC, LMGR, "-O2"),
    ("3.0b38-030307", DECOMP / "build" / "toolchains" / "3.0b38-030307" / "mwccps2.exe",
     DECOMP / "build" / "toolchains" / "3.0b38-030307" / "LMGR326B.dll", "-O3"),
    ("3.0.1b119-040914", DECOMP / "build" / "toolchains" / "3.0.1b119-040914" / "mwccps2.exe",
     DECOMP / "build" / "toolchains" / "3.0.1b119-040914" / "LMGR326B.dll", "-O3"),
    ("2.4-001213", COMPILER_24, LMGR_24, "-O3"),
    ("2.4-001213", COMPILER_24, LMGR_24, "-O2"),
    ("3.0-011126", COMPILER, LMGR, "-O2"),
    ("matching-cc", MATCHING_CC, LMGR, "-O3", "-mexplicit-branches"),
    ("matching-cc", MATCHING_CC, LMGR, "-O2", "-mexplicit-branches"),
    ("matching-cc", MATCHING_CC, LMGR, "-O3", "-mexplicit-branches", "-msigned-byte-tests"),
    ("matching-cc", MATCHING_CC, LMGR, "-O3", "-mindex-first"),
    ("matching-cc", MATCHING_CC, LMGR, "-O3", "-mlate-immediates"),
)


def cmd_try(args):
    reference, functions, configured = load_tables()
    WORK.mkdir(parents=True, exist_ok=True)
    MATCHES.mkdir(parents=True, exist_ok=True)
    results = []
    tasks = []
    seen_drafts = set()
    retail = Elf(ELF_PATH)
    for path in sorted(DRAFTS.glob("*.cpp")):
        m = re.match(r"(0x[0-9a-f]+)\.", path.name)
        if not m:
            continue
        address_hex = m.group(1)
        entry = functions.get(int(address_hex, 16))
        if entry is None or int(address_hex, 16) in configured:
            continue
        draft_key = (address_hex, path.read_bytes())
        if draft_key in seen_drafts:
            continue
        seen_drafts.add(draft_key)
        tasks.append((path, entry, address_hex, retail.code(int(address_hex, 16), entry["size"])))

    def run(task):
        path, entry, address_hex, expected = task
        best = None
        for toolchain, compiler, lmgr, opt, *flags in ATTEMPTS:
            out = Path(build_dir) / (path.name + ".elf")
            result = compile_and_compare(path, entry, opt, out, compiler, expected, flags)
            result.update({
                "opt": opt,
                "flags": flags,
                "toolchain": toolchain,
                "compiler": str(compiler),
                "lmgr": str(lmgr),
                "source": str(path),
            })
            if best is None or result["diff"] < best["diff"]:
                best = result
            if result["ok"]:
                best = result
                break
        best["address"] = address_hex
        best["name"] = entry["names"][0]
        best["size"] = entry["size"]
        return best

    with tempfile.TemporaryDirectory(dir=WORK) as build_dir:
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
            results.extend(pool.map(run, tasks))
    results.sort(key=lambda r: (not r["ok"], r["diff"], int(r["address"], 16)))
    (WORK / "try-report.json").write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")
    matches = {r["address"]: r for r in results if r["ok"]}
    for address, result in matches.items():
        (MATCHES / f"{address}.cpp").write_bytes(Path(result["source"]).read_bytes())
    (WORK / "matches.json").write_text(json.dumps(matches, indent=2) + "\n", encoding="utf-8")
    print(f"tried {len(results)} variants; exact matches {len(matches)}")
    for r in results[:30]:
        state = "MATCH" if r["ok"] else f"diff={r['diff']}"
        print(f"  {r['address']:>10} {r['size']:>4} {state:>12} {r['toolchain']:>9} {r['opt']:>3} {r['name']}")
    if matches:
        print("matches copied to", MATCHES)


# ---------------------------------------------------------------------------
# apply

def cmd_apply(args):
    if not args.apply:
        print("refusing to write; pass --apply to append verified matches")
        return
    reference, functions, configured = load_tables()
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    meta_path = WORK / "matches.json"
    metadata = json.loads(meta_path.read_text(encoding="utf-8")) if meta_path.exists() else {}
    added = []
    for path in sorted(MATCHES.glob("*.cpp")):
        address_hex = path.stem
        address = int(address_hex, 16)
        if address in configured:
            continue
        entry = functions.get(address)
        if entry is None:
            continue
        if address_hex not in metadata:
            continue
        meta = metadata[address_hex]
        toolchain = meta.get("toolchain", "3.0-011126")
        opt = meta.get("opt", "-O3")
        unit = entry.get("compilation_units", [{}])[0].get("source") or "c_recovered.cpp"
        unit_dir = DECOMP / "src" / Path(unit).stem
        unit_dir.mkdir(parents=True, exist_ok=True)
        target = unit_dir / f"{path.stem}_{entry['names'][0].replace(' ', '_')}.cpp"
        target.write_text(path.read_text(encoding="utf-8"), encoding="utf-8")
        symbol = entry.get("names", [None])[0]
        # The manifest needs the exact linkage symbol, which the retail table
        # does not store. Recover it from DWARF.
        try:
            elf = Elf(str(ELF_PATH))
            data = elf.section_data(elf.sections[elf.names.index(".debug")])
            sub = dwarf1.subprogram(data, int(entry["subprogram_offsets"][0], 16),
                                    codewarrior=True, include_locals=True)
            symbol = sub.get("linkage_name") or symbol
        except Exception:
            pass
        symbol = meta.get("symbol") or symbol
        if not symbol:
            continue
        command = [
            "python", "-B", "../tools/build_function.py",
            f"../build/toolchains/{toolchain}/mwccps2.exe",
            "../build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe",
            "{source}", "{output}", "--address", address_hex,
            "--entry", symbol, f"--opt={opt}",
            *(f"--flag={flag}" for flag in meta.get("flags", [])),
        ]
        rel_source = f"../src/{Path(unit).stem}/{target.name}"
        inputs = [c for c in COMMON_INPUTS
                  if "3.0-011126/mwccps2.exe" not in c and "LMGR326B.dll" not in c]
        inputs += [
            f"../build/toolchains/{toolchain}/mwccps2.exe",
            f"../build/toolchains/{'3.0-011126' if toolchain == 'matching-cc' else toolchain}/LMGR326B.dll",
            rel_source,
        ]
        if toolchain == "matching-cc":
            inputs.append("../build/toolchains/3.0-011126/mwccps2.exe")
        manifest["functions"].append({
            "address": address_hex,
            "size": entry["size"],
            "symbol": symbol,
            "store_offsets": [],
            "variants": [{
                "source": rel_source,
                "command": command,
                "inputs": inputs,
            }],
            "handwritten": True,
        })
        added.append((address_hex, entry["names"][0], entry["size"], target))
    if not added:
        print("no new matches to apply")
        return
    manifest["functions"].sort(key=lambda e: int(e["address"], 0))
    MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"applied {len(added)} sources")
    for address_hex, name, size, target in added:
        print(f"  {address_hex} {size:>4} {name} -> {target}")
    ledger = DECOMP / "build" / "retail-functions.results.json"
    def verified_ids(report):
        return {row["id"] for row in report["functions"]
                if (row.get("retained_best") or row.get("best") or {}).get("match")}

    required = verified_ids(json.loads(ledger.read_bytes())) if ledger.exists() else set()
    required.update(f"{address}:{size}" for address, name, size, target in added)
    for command in (
        [sys.executable, str(TOOLS / "run_matches.py"), str(MANIFEST),
         "--state", str(DECOMP / "build" / "retail-functions.results.json"), "--jobs", str(args.jobs)],
        [sys.executable, str(TOOLS / "metrics.py"), str(ELF_PATH), "--verify",
         "--jobs", str(args.jobs), "--output", str(DECOMP / "build" / "retail-metrics.json")],
        [sys.executable, str(TOOLS / "compile_all.py"), "--jobs", str(args.jobs)],
    ):
        print("running:", Path(command[1]).name)
        result = subprocess.run(command, cwd=ROOT)
        if Path(command[1]).name == "run_matches.py" and result.returncode in (0, 1):
            # Discovery exits 1 when the manifest also contains known partials.
            report = json.loads(ledger.read_bytes())
            if required <= verified_ids(report) and all(row.get("best") for row in report["functions"]):
                continue
            raise SystemExit("discovery failed to reproduce a required match or build a candidate")
        if result.returncode != 0:
            raise SystemExit(f"{Path(command[1]).name} failed with {result.returncode}")


# ---------------------------------------------------------------------------

def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)

    p = sub.add_parser("scan")
    p.add_argument("--limit", type=int, default=40)
    p.add_argument("--branches", type=int, default=2)
    p.add_argument("--max-size", type=int, default=260)
    p.add_argument("--allow-calls", action="store_true")
    p.set_defaults(func=cmd_scan)

    p = sub.add_parser("decompile")
    p.add_argument("--limit", type=int, default=80)
    p.add_argument("--timeout", type=int, default=1800)
    p.add_argument("--addresses", nargs="*")
    p.set_defaults(func=cmd_decompile)

    p = sub.add_parser("draft")
    p.set_defaults(func=cmd_draft)

    p = sub.add_parser("try")
    p.add_argument("--jobs", type=int, default=4)
    p.set_defaults(func=cmd_try)

    p = sub.add_parser("apply")
    p.add_argument("--apply", action="store_true")
    p.add_argument("--jobs", type=int, default=8)
    p.set_defaults(func=cmd_apply)

    args = parser.parse_args(argv)
    args.func(args)


if __name__ == "__main__":
    main()
