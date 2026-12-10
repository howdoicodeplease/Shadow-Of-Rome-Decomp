"""Derive layout-independent retail functions from their instruction pattern.

The candidates in decomp/build/next-signatures.json are two-word leaves of the
shape

    jr ra          03e00008
    <delay slot>   00000000 | 0000102d | 24020001 | ...

whose delay slot needs no class layout: an empty body, a constant zero return
or a constant one return. For each one this script

  1. reads the DWARF linkage name and return type (dwarf1.subprogram),
  2. demangles the Metrowerks name into a C++ declaration for the small
     subset the retail binary actually uses (see DEMANGLE notes below),
  3. writes one recovered source file per original translation unit,
  4. appends a manifest entry to a retail manifest so run_matches.py can
     build, link and byte-compare it.

Bodies are INFERRED from the delay-slot instruction, not recovered from
source: the retail source of `Pl_check_die` may well have been an expression
that constant-folded to zero. Every generated file records that.

Metrowerks mangling subset observed in SLES_529.50:

    name '__' [digits class-name] 'F' params
    params := 'v' | param*
    param  := 'P' type | 'U' letter | single-letter fundamental | digits name

so `Pl_check_die__FP11classPLAYER` is a free function taking
`classPLAYER *`, and `set__16classMOTION_BASEFUiPf` is a member of
classMOTION_BASE taking `(unsigned int, float *)`.
"""

import argparse
import json
from pathlib import Path
import re
import struct
import sys

from match import Elf
from dwarf1 import inventory, line_rows, subprogram

struct_error = struct.error

# Delay-slot words that need no member offsets.
EMPTY_BODY = 0x00000000
RETURN_ZERO = 0x0000102D
RETURN_ONE = 0x24020001
RETURN_JR = 0x03E00008

UNSIGNED = {
    "c": "unsigned char", "s": "unsigned short", "i": "unsigned int",
    "l": "unsigned long", "f": "float", "d": "double",
}
SIGNED = {
    "c": "signed char", "s": "short", "i": "int", "l": "long",
}
FUNDAMENTAL = {
    "c": "char", "s": "short", "i": "int", "l": "long", "f": "float",
    "d": "double", "b": "bool", "v": "void",
}
RETURN_SPELLING = {
    "void": "void",
    "char": "char", "signed char": "signed char", "unsigned char": "unsigned char",
    "short": "short", "signed short": "short", "unsigned short": "unsigned short",
    "integer": "int", "signed integer": "int", "unsigned integer": "unsigned int",
    "long": "long", "signed long": "long", "unsigned long": "unsigned long",
    "boolean": "bool", "float": "float", "double precision float": "double",
}
FORWARD_POINTER_ONLY = True


class DemangleError(ValueError):
    pass


def split_class_name(text, start):
    match = re.match(r"(\d+)", text[start:])
    if not match:
        raise DemangleError(f"expected length-prefixed name at {text[start:]!r}")
    length = int(match.group(1))
    begin = start + len(match.group(1))
    name = text[begin:begin + length]
    if len(name) != length:
        raise DemangleError(f"truncated name in {text!r}")
    return name, begin + length


def parse_type(text, cursor, refs=None):
    """Return (spelling, next cursor, referenced class names) for one type."""
    if refs is None:
        refs = set()
    if cursor >= len(text):
        raise DemangleError(f"truncated type in {text!r}")
    code = text[cursor]
    if code == "P":
        inner, cursor, refs = parse_type(text, cursor + 1, refs)
        return f"{inner}*", cursor, refs
    if code == "R":
        inner, cursor, refs = parse_type(text, cursor + 1, refs)
        return f"{inner}&", cursor, refs
    if code == "U":
        if cursor + 1 >= len(text) or text[cursor + 1] not in UNSIGNED:
            raise DemangleError(f"unsupported unsigned type in {text!r}")
        return UNSIGNED[text[cursor + 1]], cursor + 2, refs
    if code == "S":
        if cursor + 1 >= len(text) or text[cursor + 1] not in SIGNED:
            raise DemangleError(f"unsupported signed type in {text!r}")
        return SIGNED[text[cursor + 1]], cursor + 2, refs
    if code == "A":
        # An array parameter, `A4_f` for float[4]. In a parameter position an
        # array decays to a pointer, which is what the ABI passes, so spell it
        # that way; the element type is kept for the reference set.
        separator = text.find("_", cursor)
        if separator < 0 or not text[cursor + 1:separator].isdigit():
            raise DemangleError(f"malformed array type in {text!r}")
        inner, cursor, refs = parse_type(text, separator + 1, refs)
        return f"{inner}*", cursor, refs
    if code in FUNDAMENTAL:
        return FUNDAMENTAL[code], cursor + 1, refs
    if code.isdigit():
        name, cursor = split_class_name(text, cursor)
        refs.add(name)
        return name, cursor, refs
    raise DemangleError(f"unsupported type code {code!r} in {text!r}")


def demangle(linkage):
    """Split a Metrowerks linkage name into (class, params, name, class refs)."""
    if "__" not in linkage:
        raise DemangleError(f"no __ separator in {linkage!r}")
    name, rest = linkage.split("__", 1)
    class_name = None
    if rest[:1].isdigit():
        class_name, cursor = split_class_name(rest, 0)
        rest = rest[cursor:]
    if not rest.startswith("F"):
        raise DemangleError(f"expected F after class name in {linkage!r}")
    rest = rest[1:]
    refs = set()
    if rest == "v":
        return class_name, [], name, refs
    params = []
    cursor = 0
    while cursor < len(rest):
        spelling, cursor, refs = parse_type(rest, cursor, refs)
        params.append(spelling)
    return class_name, params, name, refs


def return_spelling(return_type):
    name = (return_type or {}).get("fundamental_type")
    if name not in RETURN_SPELLING:
        raise DemangleError(f"unsupported return type {name!r}")
    return RETURN_SPELLING[name]


def classify(words):
    if len(words) != 2 or words[0] != RETURN_JR:
        return None
    slot = words[1]
    if slot == EMPTY_BODY:
        return "empty", "{}"
    if slot == RETURN_ZERO:
        return "zero", "return 0;"
    if slot == RETURN_ONE:
        return "one", "return 1;"
    return None


def render_file(header, payload):
    """Assemble one recovered translation unit.

    Free functions and member functions share the file. Classes that host a
    recovered member function are declared exactly once, with only the member
    functions found so far; classes that are only ever pointed at are forward
    declared.
    """
    lines = [header]
    forwards = sorted(payload["forwards"] - set(payload["classes"]))
    if forwards:
        lines += [f"class {name};" for name in forwards]
        lines.append("")
    for class_name in sorted(payload["classes"]):
        methods = payload["classes"][class_name]
        lines += [
            f"// Partial declaration: the recovered member functions only. The",
            f"// retail data members of {class_name} are not reconstructed here,",
            f"// because none of these functions touches one.",
            f"class {class_name} {{",
            "public:",
        ]
        for method in methods:
            lines.append(f"    {method['signature']};")
        lines += ["};", ""]
    for entry in payload["free"]:
        lines += [entry["evidence"], "", entry["signature"]]
        lines += ["{", "}"] if entry["body"] == "{}" else ["{", f"    {entry['body']}", "}"]
        lines.append("")
    for class_name in sorted(payload["classes"]):
        for method in payload["classes"][class_name]:
            definition = method["signature"].replace(
                method["name"] + "(", class_name + "::" + method["name"] + "(", 1)
            lines += [method["evidence"], "", definition]
            lines += ["{", "}"] if method["body"] == "{}" else [
                "{", f"    {method['body']}", "}"]
            lines.append("")
    return "\n".join(lines).rstrip() + "\n\n#endif\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("signatures", type=Path,
                        help="JSON written by the candidate survey")
    parser.add_argument("manifest", type=Path)
    parser.add_argument("--src-dir", type=Path, default=Path("decomp/src"))
    parser.add_argument("--state-dir", type=Path, default=Path("decomp/build"))
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()

    elf = Elf(args.elf)
    reference = inventory(elf)
    functions = {int(item["address"], 16): item for item in reference["functions"]}
    data = elf.section_data(elf.sections[elf.names.index(".debug")])
    lines_by_offset = {}

    manifest = json.loads(args.manifest.read_text(encoding="utf-8"))
    configured = {int(entry["address"], 0) for entry in manifest["functions"]}

    generated = {}
    used_paths = set()
    entries = []
    skipped = []
    payload = json.loads(args.signatures.read_text(encoding="utf-8"))
    if isinstance(payload, dict):
        if payload.get("sha256") not in (None, elf.sha256):
            raise ValueError("signature report SHA-256 differs from the executable")
        rows = payload.get("signatures", [])
    else:
        rows = payload

    for row in rows:
        address = int(row["address"], 0)
        if address in configured:
            skipped.append({"address": row["address"], "reason": "already in manifest"})
            continue
        words = [int(word, 16) for word in row["words"]]
        shape = classify(words)
        if shape is None:
            skipped.append({"address": row["address"],
                            "reason": "delay slot needs member offsets"})
            continue
        _, body = shape
        function = functions[address]
        record = int(function["subprogram_offsets"][0], 16)
        try:
            info = subprogram(data, record, codewarrior=True)
            class_name, params, name, refs = demangle(info["linkage_name"])
            return_type = return_spelling(info["return_type"])
            if body != "{}" and return_type == "void":
                raise DemangleError("constant return from a void function")
        except DemangleError as error:
            skipped.append({"address": row["address"], "reason": str(error)})
            continue

        if body != "{}" and return_type in ("float", "double"):
            skipped.append({"address": row["address"], "reason": "floating return"})
            continue
        source = row["source"]

        line = None
        unit = function["compilation_units"][0] if function["compilation_units"] else None
        if unit and unit.get("line_offset") is not None:
            try:
                if unit["line_offset"] not in lines_by_offset:
                    lines_by_offset[unit["line_offset"]] = line_rows(
                        data, unit["line_offset"])
            except (ValueError, IndexError, struct_error):
                # Some compilation units carry a line table this decoder cannot
                # read; the address, size and linkage name are enough evidence.
                lines_by_offset[unit["line_offset"]] = []
            for row_address, row_line, _ in lines_by_offset[unit["line_offset"]]:
                if row_address == address:
                    line = row_line
                    break

        if body == "{}":
            note = (
                "// The retail function produced no code beyond the return, so\n"
                "// the body is recorded as empty."
            )
        else:
            note = (
                "// The body is INFERRED from that delay slot, not recovered from\n"
                "// source: the retail statement may have been an expression that\n"
                "// constant-folded."
            )
        evidence = (
            f"// Recovered from {source}"
            + (f" line {line}" if line else "")
            + f": {name} at {address:#x}, {row['size']} bytes, linkage "
            f"{info['linkage_name']}, return {return_type}.\n"
            f"//\n"
            f"// Retail code: jr ra; delay slot {words[1]:08x}.\n"
            f"{note}\n"
            f"// Class data members are deliberately not declared, because this\n"
            f"// function touches none of them."
        )
        # One function per file: GNU ld lays a translation unit's functions
        # out contiguously from -Ttext, so only the first would land at its
        # retail address. Keeping each recovered function alone lets every
        # manifest entry link at the exact original address, which the
        # verifier requires.
        stem = Path(source).stem
        rel = Path(stem) / f"{name}.cpp"
        if rel in used_paths or (args.src_dir / rel).exists():
            rel = Path(stem) / f"{name}-{row['address'].replace('0x', '')}.cpp"
        used_paths.add(rel)

        guard = "RECOVERED_" + re.sub(r"[^A-Za-z0-9]", "_", str(rel)).upper()
        header = f"#ifndef {guard}\n#define {guard}\n"
        payload = generated.setdefault(
            rel, {"header": header, "forwards": set(), "classes": {}, "free": []})
        payload["forwards"] |= refs
        entry = {
            "signature": f"{return_type} {name}({', '.join(params)})",
            "name": name,
            "body": body,
            "evidence": evidence,
        }
        if class_name:
            payload["classes"].setdefault(class_name, []).append(entry)
        else:
            payload["free"].append(entry)

        entries.append({
            "address": row["address"],
            "size": row["size"],
            "symbol": info["linkage_name"],
            "source": f"../src/{rel.as_posix()}",
            "rel": rel.as_posix(),
            "body_kind": shape[0],
        })

    if args.dry_run:
        print(json.dumps({"generated": sorted(generated), "entries": entries,
                          "skipped": skipped}, indent=2))
        return 0

    written = set()
    for rel, payload in sorted(generated.items(), key=lambda item: str(item[0])):
        path = args.src_dir / rel
        if path.exists():
            skipped.append({"source": str(rel),
                            "reason": "recovered source already exists"})
            continue
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(render_file(payload["header"], payload), encoding="utf-8")
        written.add(rel.as_posix())
        count = len(payload["free"]) + sum(len(v) for v in payload["classes"].values())
        print(f"wrote {path} ({count} functions)")

    added = [entry for entry in entries if entry["rel"] in written]
    for entry in added:
        source = entry.pop("source")
        command_base = [
            "python", "-B", "../tools/build_function.py",
            "../build/toolchains/3.0-011126/mwccps2.exe",
            "../build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe",
            "{source}", "{output}",
            "--address", entry["address"],
            "--entry", entry["symbol"],
        ]
        inputs = [
            "../tools/build_function.py",
            "../build/toolchains/3.0-011126/mwccps2.exe",
            "../build/toolchains/3.0-011126/LMGR326B.dll",
            "../build/toolchains/ps2dev/ee/bin/mips64r5900el-ps2-elf-ld.bfd.exe",
            "../build/toolchains/ps2dev/ee/bin/libgcc_s_dw2-1.dll",
            "../build/toolchains/ps2dev/ee/bin/libzstd.dll",
        ]
        manifest["functions"].append({
            "address": entry["address"],
            "size": entry["size"],
            "symbol": entry["symbol"],
            "variants": [
                {"source": source,
                 "command": [*command_base, f"--opt={opt}"],
                 "inputs": inputs}
                for opt in ("-O3", "-O4", "-O2")
            ],
        })
    args.manifest.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    report = {"added": len(added), "skipped": skipped,
              "state_dir": str(args.state_dir)}
    args.state_dir.mkdir(parents=True, exist_ok=True)
    print(json.dumps(report, indent=2))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, TypeError, IndexError) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
