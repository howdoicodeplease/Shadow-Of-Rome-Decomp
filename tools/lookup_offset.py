"""List every recorded member that covers a given byte offset in a class.

Member resolution is the part of the derivation that can be wrong silently:
CodeWarrior flattens anonymous unions into the enclosing class, so several
members can share an offset, and a base subobject can hold the one that the
store actually targets. This prints all of them, with their recorded types and
byte sizes, walking the base chain.

Usage:

    python decomp/tools/lookup_offset.py SLES_529.50 classOM:20 classMODEL_SCR:288
"""

import argparse
import json
from pathlib import Path
import sys

from dwarf1 import FUNDAMENTAL_TYPES, record
from emit_types import FUND_SIZES, find_by_name
from match import Elf
from type_layout import layout


def describe(data, member):
    """One line describing a member: type spelling and byte size."""
    kind = member.get("type", {})
    modifiers = kind.get("modifiers") or []
    reference = kind.get("type_reference") or {}
    if "pointer" in modifiers or "reference" in modifiers:
        target = reference.get("name") or reference.get("offset")
        base = kind.get("fundamental_type") or target
        size = 4
        spelling = f"{base}{'*' if 'pointer' in modifiers else '&'}"
    elif "fundamental_type" in kind:
        spelling = kind["fundamental_type"]
        size = FUND_SIZES.get(spelling)
    elif reference.get("offset"):
        tag, _, values = record(data, int(reference["offset"], 16))
        name = values.get(0x38) or f"<{tag:#x} at {reference['offset']}>"
        if tag == 0x01:
            from type_layout import array_details
            details = array_details(data, values)
            dims = [d.get("element_count") for d in details.get("dimensions", [])]
            element = (details.get("element_type") or {})
            spelling = (element.get("fundamental_type")
                        or (element.get("type_reference") or {}).get("name")
                        or "?")
            spelling = f"{spelling}[{','.join(str(d) for d in dims)}]"
            size = None
        elif tag == 0x16:
            spelling = f"typedef {name}"
            size = None
        else:
            spelling = name
            size = values.get(0xB6)
    else:
        spelling, size = "<unreadable>", None
    return spelling, size


def walk(data, record_offset, displacement, prefix=(), depth=0):
    """Yield (path, member, offset) for every member covering the offset."""
    if depth > 8:
        return
    aggregate = layout(data, record_offset)
    for base in aggregate.get("base_classes", []):
        reference = base.get("type", {}).get("type_reference", {})
        if not reference.get("offset"):
            continue
        target = int(reference["offset"], 16)
        base_offset = base.get("byte_offset", 0)
        extent = record(data, target)[2].get(0xB6) or 0
        name = reference.get("name") or f"<base {target:#x}>"
        if not (base_offset <= displacement < base_offset + max(extent, 1)):
            yield (prefix + (name,), {"name": f"[covers {base_offset}..{base_offset + extent}]"},
                   base_offset, "outside extent")
            continue
        yield from walk(data, target, displacement - base_offset,
                        prefix + (name,), depth + 1)
    for member in aggregate["direct_members"]:
        offset = member.get("byte_offset")
        if offset is None:
            continue
        spelling, size = describe(data, member)
        inside = (offset <= displacement
                  and (size is None or displacement < offset + size))
        exact = offset == displacement
        if exact or inside:
            yield (prefix + (member["name"],), member, offset,
                   "exact" if exact else
                   f"interior (+{displacement - offset}, size {size})")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("lookups", nargs="+",
                        help="class:offset pairs, e.g. classOM:20")
    args = parser.parse_args()

    elf = Elf(args.elf)
    data = elf.section_data(elf.sections[elf.names.index(".debug")])
    pairs = []
    for item in args.lookups:
        name, _, offset = item.rpartition(":")
        pairs.append((name, int(offset, 0)))

    roots = find_by_name(elf, data, {name for name, _ in pairs})
    for name, offset in pairs:
        if name not in roots:
            print(f"{name}: not found")
            continue
        print(f"== {name} offset {offset}")
        found = list(walk(data, roots[name], offset))
        if not found:
            print("   no recorded member covers this offset")
        for path, member, member_offset, note in found:
            spelling, size = describe(data, member)
            print(f"   {'.'.join(path):48s} @{member_offset:<5} "
                  f"{spelling:<28} size={size}  [{note}]")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, TypeError, IndexError) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
