"""Emit C++ type declarations from legacy DWARF 1 records.

Reads the `.debug` section of SLES_529.50 and writes a header that reproduces
the recorded class, structure, union and typedef layout: base subobjects
(the nameless tag 0x1C children), members in offset order, arrays with their
recorded bounds, and the gaps between members as explicit padding.

The header is self-describing and each aggregate gets an optional layout
assertion under RECOVERED_TYPES_LAYOUT_CHECKS, so compiling

    #define RECOVERED_TYPES_LAYOUT_CHECKS
    #include "include/recovered_types.h"

fails to compile if a reconstructed size differs from the recorded one.

Usage:

    python decomp/tools/emit_types.py SLES_529.50 \
        --name classEMNPC_EX --name classPLAYER \
        --out decomp/src/include/recovered_types.h

Records are also accepted directly as hex offsets with --root.
"""

import argparse
import json
import re
import struct
import sys
from pathlib import Path

from dwarf1 import FUNDAMENTAL_TYPES, attributes, children, record
from match import Elf
from type_layout import array_details

# Measured with mwccps2 3.0 (see decomp/src/layout_checks.cpp): char 1,
# short 2, int 4, long 8, long long 8, float 4, double 8, pointer 4,
# bool 1, enum 4.
FUND_SIZES = {
    "char": 1, "signed char": 1, "unsigned char": 1,
    "short": 2, "signed short": 2, "unsigned short": 2,
    "integer": 4, "signed integer": 4, "unsigned integer": 4,
    "long": 8, "signed long": 8, "unsigned long": 8,
    "pointer": 4, "float": 4, "double precision float": 8,
    "boolean": 1,
}
FUND_SPELLING = {
    "char": "char", "signed char": "signed char", "unsigned char": "unsigned char",
    "short": "short", "signed short": "short", "unsigned short": "unsigned short",
    "integer": "int", "signed integer": "int", "unsigned integer": "unsigned int",
    "long": "long", "signed long": "long", "unsigned long": "unsigned long",
    "pointer": "void*", "float": "float",
    "double precision float": "double", "boolean": "bool", "void": "void",
}
AGGREGATE_TAGS = {0x02: "class", 0x13: "struct", 0x17: "union"}
IDENTIFIER = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")


def identifier(name, offset):
    """A usable C++ type name for a record.

    CodeWarrior writes placeholder names such as `@class` for some records,
    which cannot be used as C++ identifiers, so those fall back to an
    offset-derived name that is unique per record.
    """
    if name and IDENTIFIER.match(name):
        return name
    return f"_dwarf_anon_{offset:x}"


class EmitError(ValueError):
    pass


class Emitter:
    def __init__(self, elf):
        self.elf = elf
        self.data = elf.section_data(elf.sections[elf.names.index(".debug")])
        self.by_name = {}        # type name -> canonical record offset
        self.canonical = {}      # record offset -> canonical record offset
        self.defined = set()     # offsets whose definition text was appended
        self.order = []          # definition texts, dependencies first
        self.names = {}          # offset -> emitted type name
        self.kinds = {}          # type name -> class/struct/union
        self.checks = []         # (type name, recorded size)
        self.visiting = set()
        self.pad_index = 0
        self.methods = {}         # class name -> [method declaration signatures]
        self.placeholders = {}     # class name -> [placeholder member arrays]
        self.report = {"pads": [], "overlaps": [], "conflicts": [],
                       "unsupported": [], "bases_skipped": [], "other_children": []}
        self.layout = {}          # type name -> recorded member layout

    # ------------------------------------------------------------------ types

    @staticmethod
    def normalise(values):
        """Accept both raw record attributes and type_attributes() output.

        dwarf1.type_attributes() returns hex strings keyed by hex strings, and
        hands back byte blocks as hex strings too, while record() returns int
        keys with int or bytes values. Array decoding goes through
        type_attributes(), so both shapes reach describe().
        """
        out = {}
        for key, value in values.items():
            if isinstance(key, str):
                try:
                    key = int(key, 16)
                except ValueError:
                    continue        # derived keys such as type_reference
            if isinstance(value, str):
                if key in (0x23, 0x63, 0x83, 0xA3):
                    out[key] = bytes.fromhex(value)
                else:
                    try:
                        out[key] = int(value, 16)
                    except ValueError:
                        continue    # name, producer and other string attributes
            else:
                out[key] = value
        return out

    def describe(self, values):
        """Turn a DWARF attribute dictionary into a type descriptor."""
        values = self.normalise(values)
        quals, pointer, reference = [], False, False
        inner = None
        for key, width in ((0x63, 2), (0x83, 4)):
            if key not in values:
                continue
            encoded = values[key]
            if len(encoded) < width:
                raise EmitError(f"short modifier block {encoded.hex()}")
            for code in encoded[:-width]:
                if code == 1:
                    pointer = True
                elif code == 2:
                    reference = True
                elif code == 3:
                    quals.append("const")
                elif code == 4:
                    quals.append("volatile")
                else:
                    raise EmitError(f"unsupported modifier {code:#x}")
            operand = int.from_bytes(encoded[-width:], "little")
            if key == 0x63:
                # The two-byte form carries a fundamental type code, which is
                # how `void *` is written (pointer to fundamental 0x14).
                name = FUNDAMENTAL_TYPES.get(operand)
                if name is None:
                    raise EmitError(f"unknown fundamental code {operand:#x}")
                inner = {"form": "fund", "name": name}
            else:
                inner = self.derecord(operand)
        if inner is None and 0x72 in values:
            inner = self.derecord(values[0x72])
        if inner is None and 0x55 in values:
            code = values[0x55]
            name = FUNDAMENTAL_TYPES.get(code)
            if name is None:
                raise EmitError(f"unknown fundamental type code {code:#x}")
            inner = {"form": "fund", "name": name}
        if inner is None:
            raise EmitError("type record carries no type attribute")
        desc = inner
        if quals:
            desc = {"form": "cv", "quals": quals, "to": desc}
        if reference:
            desc = {"form": "ref", "to": desc}
        if pointer:
            desc = {"form": "ptr", "to": desc}
        return desc

    def derecord(self, offset):
        """Resolve a record offset into a descriptor, canonicalising names."""
        if not 0 <= offset <= len(self.data) - 6:
            raise EmitError(f"bad record offset {offset:#x}")
        tag, cursor, values = record(self.data, offset)
        name = values.get(0x38)
        if name and IDENTIFIER.match(name):
            existing = self.by_name.get(name)
            if existing is None:
                self.by_name[name] = offset
            elif existing != offset:
                self.canonical.setdefault(offset, existing)
                old = record(self.data, existing)[2].get(0xB6)
                new = values.get(0xB6)
                if old != new:
                    self.report["conflicts"].append(
                        {"name": name, "kept": hex(existing), "kept_size": old,
                         "seen": hex(offset), "seen_size": new})
                offset = existing
                tag, cursor, values = record(self.data, offset)
        if tag == 0x01:
            return self.describe_array(offset, values)
        if tag in AGGREGATE_TAGS:
            return {"form": "agg", "offset": offset, "tag": tag}
        if tag == 0x16:            # typedef
            return {"form": "typedef", "offset": offset}
        if tag in (0x14, 0x15):    # subroutine type (0x15 in this dialect)
            return {"form": "func", "offset": offset}
        if tag == 0x04:            # enumeration
            return {"form": "enum", "offset": offset}
        raise EmitError(f"unsupported record tag {tag:#x} at {offset:#x}")

    def describe_array(self, offset, values):
        details = array_details(self.data, values)
        if "element_type" not in details:
            raise EmitError(f"unreadable array at {offset:#x}")
        dims = []
        for dimension in details["dimensions"]:
            count = dimension.get("element_count")
            if count is None:
                raise EmitError(f"inverted array bounds at {offset:#x}")
            dims.append(count)
        stride = details.get("recorded_stride_bits")
        elem = self.describe(details["element_type"])
        if stride is not None:
            size = self.size_of(elem)
            if size is None or stride != size * 8:
                raise EmitError(f"array stride {stride} bits at {offset:#x} "
                                f"differs from the element size")
        return {"form": "array", "dims": dims, "elem": elem}

    def size_of(self, desc):
        form = desc["form"]
        if form == "fund":
            if desc["name"] == "void":
                return None
            return FUND_SIZES.get(desc["name"])
        if form in ("ptr", "ref", "func"):
            return 4
        if form == "cv":
            return self.size_of(desc["to"])
        if form == "array":
            size = self.size_of(desc["elem"])
            if size is None:
                return None
            for count in desc["dims"]:
                size *= count
            return size
        if form in ("agg", "enum", "typedef"):
            _, _, values = record(self.data, desc["offset"])
            if form == "agg" and values.get(0xB6) is not None:
                return values[0xB6]
            if form == "enum":
                return 4
            return self.size_of(self.describe(values))
        raise EmitError(f"no size for form {form}")

    # ------------------------------------------------------------ declarators

    def spell(self, desc):
        """Base type spelling for a named type (aggregate, typedef, enum)."""
        if desc["form"] in ("agg", "enum", "typedef"):
            offset = desc["offset"]
            name = identifier(record(self.data, offset)[2].get(0x38), offset)
            if desc["form"] == "agg":
                # Only aggregates can be forward declared; typedefs and
                # enumerations are emitted in full before use.
                self.kinds.setdefault(name, AGGREGATE_TAGS[record(self.data, offset)[0]])
            return name
        if desc["form"] == "fund":
            return FUND_SPELLING.get(desc["name"], desc["name"])
        raise EmitError(f"cannot spell form {desc['form']}")

    def declarator(self, desc, name, quals=()):
        form = desc["form"]
        if form == "fund":
            base = " ".join((*quals, FUND_SPELLING.get(desc["name"], desc["name"])))
            return f"{base} {name}".replace("  ", " ").strip()
        if form in ("agg", "enum", "typedef"):
            base = " ".join((*quals, self.spell(desc)))
            return f"{base} {name}".strip()
        if form == "cv":
            return self.declarator(desc["to"], name, (*quals, *desc["quals"]))
        if form in ("ptr", "ref"):
            inner = desc["to"]
            if inner["form"] == "func":
                return self.function_pointer(inner, name)
            mark = "*" if form == "ptr" else "&"
            if "[" in name:
                name = f"({name})"
            return self.declarator(inner, f"{mark}{name}", quals)
        if form == "array":
            suffix = "".join(f"[{count}]" for count in desc["dims"])
            if "*" in name or "&" in name:
                name = f"({name})"
            return self.declarator(desc["elem"], f"{name}{suffix}", quals)
        raise EmitError(f"cannot declare form {form}")

    def function_pointer(self, desc, name):
        try:
            ret, params = self.subroutine(desc["offset"])
            spelling = self.declarator(ret, "")
            args = ", ".join(self.declarator(param, "") for param in params)
        except EmitError as error:
            self.report["unsupported"].append(f"function type: {error}")
            spelling, args = "void", ""
        return f"{spelling} (*{name})({args})"

    def subroutine(self, offset):
        _, cursor, values = record(self.data, offset)
        params = []
        for _, tag, _, child in children(self.data, cursor, values.get(0x12, cursor)):
            if tag == 0x05:
                params.append(self.describe(child))
        if 0x55 in values or 0x72 in values or 0x63 in values or 0x83 in values:
            ret = self.describe(values)
        else:
            ret = {"form": "fund", "name": "void"}
        return ret, params

    # -------------------------------------------------------------- emission

    def prepare_by_value(self, desc):
        form = desc["form"]
        if form in ("agg", "enum", "typedef"):
            self.ensure(desc["offset"])
        elif form == "array":
            self.prepare_by_value(desc["elem"])
        elif form == "cv":
            self.prepare_by_value(desc["to"])

    def forward_name(self, desc):
        if desc["form"] in ("ptr", "ref"):
            self.forward_name(desc["to"])
        elif desc["form"] == "cv":
            self.forward_name(desc["to"])
        elif desc["form"] == "agg":
            self.spell(desc)
        elif form_is_array(desc):
            self.forward_name(desc["elem"])

    def ensure(self, offset):
        # One definition per name. The debug data repeats a class once per
        # compilation unit that sees it, so the same class can be reached from
        # two roots at different record offsets; only the first spelling is
        # emitted, and derecord() reports a size conflict if they disagree.
        _, _, probe = record(self.data, offset)
        declared = probe.get(0x38)
        if declared and IDENTIFIER.match(declared):
            existing = self.by_name.get(declared)
            if existing is None:
                self.by_name[declared] = offset
            elif existing != offset:
                offset = existing
        if offset in self.defined:
            return
        if offset in self.visiting:
            raise EmitError(f"recursive by-value type at {offset:#x}")
        self.visiting.add(offset)
        try:
            tag, cursor, values = record(self.data, offset)
            name = identifier(values.get(0x38), offset)
            if tag == 0x01:
                raise EmitError(f"array record {offset:#x cannot be a definition}")
            if tag == 0x16:
                text = self.build_typedef(offset, name, values)
            elif tag == 0x14:
                raise EmitError(f"subroutine record {offset:#x cannot be a definition}")
            elif tag == 0x04:
                text = self.build_enum(offset, name, values)
            elif tag in AGGREGATE_TAGS:
                text = self.build_aggregate(offset, name, tag, values, cursor)
            else:
                raise EmitError(f"unsupported tag {tag:#x} at {offset:#x}")
        finally:
            self.visiting.discard(offset)
        self.defined.add(offset)
        self.names[offset] = name
        self.order.append(text)
        recorded = values.get(0xB6)
        if recorded is not None:
            self.checks.append((name, recorded))

    def build_typedef(self, offset, name, values):
        target = self.describe(values)
        self.prepare_by_value(target)
        return f"typedef {self.declarator(target, name)};"

    def build_enum(self, offset, name, values):
        raise EmitError(
            f"enumeration record {offset:#x} cannot be emitted; "
            "the retail binary was scanned and carries no DW_TAG_enumeration_type "
            "records with a name, so this path is unreachable in practice")

    def build_aggregate(self, offset, name, tag, values, cursor):
        kind = AGGREGATE_TAGS[tag]
        recorded = values.get(0xB6)
        kids = list(children(self.data, cursor, values.get(0x12, cursor)))
        bases = [kid for kid in kids if kid[1] == 0x1C]
        members = [kid for kid in kids if kid[1] == 0x0D]
        others = [kid for kid in kids if kid[1] not in (0x0D, 0x1C)]
        if others:
            self.report["other_children"].append(
                {"type": name, "tags": sorted({hex(kid[1]) for kid in others})})
        body = []
        cursor_pos = 0
        base_names = []
        layout = {"size": recorded, "bases": [], "members": []}
        for kid in sorted(bases, key=lambda item: member_offset(item[3]) or 0):
            base_offset = member_offset(kid[3]) or 0
            try:
                base_desc = self.describe(kid[3])
                base_size = self.size_of(base_desc)
                self.prepare_by_value(base_desc)
                base_name = self.spell(base_desc)
            except EmitError as error:
                self.report["unsupported"].append(f"{name} base: {error}")
                continue
            if base_offset == cursor_pos and base_size is not None:
                base_names.append(base_name)
                layout["bases"].append({"name": base_name, "offset": base_offset,
                                        "size": base_size})
                cursor_pos += base_size
            else:
                if base_offset > cursor_pos:
                    body.append(self.gap(base_offset - cursor_pos, name))
                    cursor_pos = base_offset
                self.report["bases_skipped"].append(
                    {"type": name, "base": base_name, "offset": base_offset,
                     "cursor": cursor_pos, "size": base_size})

        described = []
        for kid in members:
            member_at = member_offset(kid[3])
            if member_at is None:
                self.report["unsupported"].append(
                    f"{name}.{kid[3].get(0x38)} has no constant offset")
                continue
            try:
                desc = self.describe(kid[3])
            except EmitError as error:
                self.report["unsupported"].append(
                    f"{name}.{kid[3].get(0x38)}: {error}")
                continue
            described.append((member_at, kid[3].get(0x38), desc))
        for item in self.placeholders.get(name, []):
            # A field the debug data does not describe, recovered from an
            # indexed store into a reserved tail. It is emitted as an array so
            # the recovered source can keep the index and the layout is
            # unchanged: `_placeholder_60[i]`.
            described.append((
                int(item["offset"]), item["name"],
                {"form": "array", "dims": [int(item["count"])],
                 "elem": {"form": "fund", "name": item["element"]}}))
        described.sort(key=lambda item: (item[0], self.size_of(item[2]) or 0))

        if tag == 0x17:
            # Union members all start at zero; C++ places them, we only pad
            # the whole union up to its recorded size.
            for _, member_name, desc in described:
                try:
                    self.prepare_by_value(desc)
                    self.forward_name(desc)
                    declaration = self.declarator(desc, member_name)
                    body.append(f"    {declaration};")
                    layout["members"].append({"offset": 0, "name": member_name,
                                              "size": self.size_of(desc),
                                              "declaration": declaration})
                    cursor_pos = max(cursor_pos, self.size_of(desc) or 0)
                except EmitError as error:
                    self.report["unsupported"].append(
                        f"{name}.{member_name}: {error}")
            if recorded and cursor_pos < recorded:
                body.append(self.gap(recorded - cursor_pos, name))
                cursor_pos = recorded
            self.layout[name] = layout
            return self.render_class(kind, name, base_names, body, offset,
                                     self.methods.get(name, []))

        index = 0
        while index < len(described):
            member_at, member_name, desc = described[index]
            size = self.size_of(desc)
            if size is None:
                # Fall back to the span up to the next distinct offset.
                following = [at for at, _, _ in described[index + 1:]
                             if at > member_at]
                size = (following[0] - member_at if following
                        else (recorded - member_at if recorded else None))
                if size is None:
                    self.report["unsupported"].append(
                        f"{name}.{member_name} has unknown size")
                    index += 1
                    continue
            if member_at < cursor_pos:
                self.report["overlaps"].append(
                    {"type": name, "member": member_name, "offset": member_at,
                     "cursor": cursor_pos})
                index += 1
                continue
            if member_at > cursor_pos:
                body.append(self.gap(member_at - cursor_pos, name))
                cursor_pos = member_at
            try:
                self.prepare_by_value(desc)
                self.forward_name(desc)
                declaration = self.declarator(desc, member_name)
                body.append(f"    {declaration};")
                layout["members"].append({"offset": member_at, "name": member_name,
                                          "size": size, "declaration": declaration})
            except EmitError as error:
                self.report["unsupported"].append(
                    f"{name}.{member_name}: {error}")
                index += 1
                continue
            cursor_pos = member_at + size
            index += 1
        if recorded and cursor_pos < recorded:
            body.append(self.gap(recorded - cursor_pos, name))
            cursor_pos = recorded
        self.layout[name] = layout
        return self.render_class(kind, name, base_names, body, offset,
                                     self.methods.get(name, []))

    def pad(self, amount, owner):
        self.pad_index += 1
        return f"    unsigned char _pad{self.pad_index}_{abs(amount)}[{amount}];"

    def gap(self, amount, owner):
        self.report["pads"].append({"type": owner, "bytes": amount})
        return self.pad(amount, owner)

    @staticmethod
    def render_class(kind, name, base_names, body, offset, methods=()):
        bases = ""
        if base_names:
            bases = " : " + ", ".join(f"public {item}" for item in base_names)
        header = (f"// {kind} {name}, DWARF record {offset:#x}")
        if not body and not base_names and not methods:
            # An empty class is ill-formed for some uses, but a class that
            # inherits already takes the base's size; adding a byte there
            # would push it past the recorded size once alignment rounds it.
            body = ["    char _empty[1];"]
        declarations = [f"    {method};" for method in methods]
        return (f"{header}\n{kind} {name}{bases} {{\npublic:\n"
                + "\n".join(body + declarations) + "\n};")

    def render(self, title):
        forwards = sorted(
            (kind, name) for name, kind in self.kinds.items())
        lines = [
            f"// {title}",
            f"// Generated by decomp/tools/emit_types.py from the legacy DWARF 1",
            f"// records of {self.elf.sha256}.",
            "// Padding members marked _pad_ reproduce recorded gaps that no",
            "// recorded member accounts for; they are layout devices, not",
            "// recovered declarations.",
            "",
            "#ifndef RECOVERED_TYPES_H",
            "#define RECOVERED_TYPES_H",
            "",
        ]
        for kind, name in forwards:
            lines.append(f"{kind} {name};")
        if forwards:
            lines.append("")
        lines += self.order
        lines += ["", "#ifdef RECOVERED_TYPES_LAYOUT_CHECKS"]
        for name, size in self.checks:
            lines.append(
                f"typedef char _DwarfLayoutCheck_{name}[sizeof({name}) == {size}];")
        lines += ["#endif", "", "#endif", ""]
        return "\n".join(lines)


def form_is_array(desc):
    return desc["form"] == "array"


def member_offset(values):
    location = values.get(0x23)
    if location is None or len(location) != 6 or location[0] != 4 or location[5] != 7:
        return None
    return struct.unpack_from("<i", location, 1)[0]


def find_by_name(elf, data, wanted):
    hits = {}
    cursor = 0
    while cursor < len(data):
        size, = struct.unpack_from("<I", data, cursor)
        end = cursor + size
        if size < 4 or end > len(data):
            break
        if size >= 6:
            tag, = struct.unpack_from("<H", data, cursor + 4)
            if tag in AGGREGATE_TAGS:
                try:
                    values = attributes(data, cursor + 6, end)
                except (ValueError, struct.error):
                    values = {}
                name = values.get(0x38)
                if name in wanted and name not in hits:
                    hits[name] = cursor
        cursor = end
    return hits


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--root", action="append", default=[],
                        help="type record offset, e.g. 0x2aebc5")
    parser.add_argument("--name", action="append", default=[],
                        help="type name to emit, e.g. classEMNPC_EX")
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--report", type=Path)
    parser.add_argument("--methods", type=Path,
                        help="JSON object mapping class name to the member "
                             "function declarations to add to its definition")
    parser.add_argument("--members", type=Path,
                        help="JSON object mapping class name to placeholder "
                             "member arrays added at recorded gaps")
    parser.add_argument("--layouts", type=Path,
                        help="write the recorded member layout of every emitted "
                             "aggregate as JSON")
    args = parser.parse_args()

    elf = Elf(args.elf)
    data = elf.section_data(elf.sections[elf.names.index(".debug")])
    roots = [int(item, 16) for item in args.root]
    if args.name:
        wanted = set(args.name)
        found = find_by_name(elf, data, wanted)
        missing = wanted - set(found)
        if missing:
            raise EmitError(f"type names not found: {sorted(missing)}")
        roots += [found[item] for item in sorted(found)]

    emitter = Emitter(elf)
    if args.methods and args.methods.exists():
        emitter.methods = json.loads(args.methods.read_text(encoding="utf-8"))
    if args.members and args.members.exists():
        emitter.placeholders = json.loads(
            args.members.read_text(encoding="utf-8"))
    for offset in roots:
        emitter.ensure(offset)

    args.out.parent.mkdir(parents=True, exist_ok=True)
    title = (f"Recovered types for {', '.join(sorted(found)) if args.name else roots}"
             f" from {args.elf.name}")
    args.out.write_text(emitter.render(title), encoding="utf-8")
    summary = {
        "elf_sha256": elf.sha256,
        "roots": [hex(item) for item in roots],
        "emitted_types": len(emitter.order),
        "layout_assertions": len(emitter.checks),
        "output": str(args.out),
        **emitter.report,
    }
    text = json.dumps(summary, indent=2)
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(text + "\n", encoding="utf-8")
    if args.layouts:
        args.layouts.parent.mkdir(parents=True, exist_ok=True)
        args.layouts.write_text(
            json.dumps(emitter.layout, indent=1, sort_keys=True) + "\n",
            encoding="utf-8")
    print(text)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, TypeError, IndexError, struct.error) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
