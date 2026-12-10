"""Report DWARF array bounds or direct aggregate members at a debug record offset."""

import argparse
import json
from pathlib import Path
import struct

from dwarf1 import attributes, children, record, type_attributes
from match import Elf


def array_details(data, values):
    encoded = values.get(0xA3, b"")
    result = {"subscript_encoding": encoded.hex(), "ordering": values.get(0x95)}
    if 0x2E6 in values:
        result["recorded_stride_bits"] = values[0x2E6]
    dimensions = []
    cursor = 0
    while cursor < len(encoded):
        form = encoded[cursor]
        cursor += 1
        if form == 8 and dimensions:
            info = attributes(encoded, cursor, len(encoded), keep_metadata_blocks=True)
            element = type_attributes(data, info)
            if element:
                result.update(dimensions=dimensions, element_type=element)
                return result
            break
        if form not in (0, 4):
            break
        fmt = "<Hii" if form == 0 else "<Iii"
        if cursor + struct.calcsize(fmt) > len(encoded):
            break
        index, lower, upper = struct.unpack_from(fmt, encoded, cursor)
        cursor += struct.calcsize(fmt)
        dimensions.append({
            "index_type": type_attributes(data, {0x55 if form == 0 else 0x72: index}),
            "lower": lower, "upper": upper,
            "element_count": upper - lower + 1 if upper >= lower else None,
        })
    result["decode_status"] = "unsupported subscript encoding"
    return result


def layout(data, offset):
    tag, cursor, values = record(data, offset)
    if tag == 1:
        return {"offset": hex(offset), "tag": hex(tag), "name": values.get(0x38),
                "recorded_byte_size": values.get(0xB6), "array": array_details(data, values)}
    if tag not in (0x02, 0x13, 0x17):
        raise ValueError(f"DWARF record at {offset:#x} is not an array, class, structure or union")
    members = []
    base_classes = []
    for _, child_tag, _, child in children(data, cursor, values.get(0x12, cursor)):
        if child_tag != 0x0D:
            # CodeWarrior records an inherited or embedded base subobject as a
            # nameless child carrying a type reference and a location, most
            # often at offset zero. tag 0x1C is the observed value; member
            # records are tag 0x0D. These children carry the layout of the
            # bytes before the first named member, so they must not be dropped.
            base = {"record_tag": hex(child_tag), "name": child.get(0x38)}
            reference = type_attributes(data, child)
            if reference:
                base["type"] = reference
            location = child.get(0x23)
            if location is not None:
                base["location_encoding"] = location.hex()
                if len(location) == 6 and location[0] == 4 and location[5] == 7:
                    base["byte_offset"] = struct.unpack_from("<i", location, 1)[0]
            if 0x288 in child:
                base["vendor_attribute_0x288"] = child[0x288]
            base_classes.append(base)
            continue
        member = {"name": child.get(0x38), "type": type_attributes(data, child)}
        for attribute, field in ((0xB6, "byte_size"), (0xC5, "bit_offset"), (0xD6, "bit_size")):
            if attribute in child:
                member[field] = child[attribute]
        location = child.get(0x23)
        if location is not None:
            member["location_encoding"] = location.hex()
            if len(location) == 6 and location[0] == 4 and location[5] == 7:
                member["byte_offset"] = struct.unpack_from("<i", location, 1)[0]
        members.append(member)
    return {"offset": hex(offset), "tag": hex(tag), "name": values.get(0x38),
            "recorded_byte_size": values.get(0xB6), "direct_members": members,
            "base_classes": base_classes}


def member_paths(data, aggregate, displacement, ancestors=()):
    paths = []
    # Base subobjects carry the bytes before the first named member, so the
    # lookup descends through them as well.
    entries = [
        {
            "name": (base.get("type", {}).get("type_reference", {}) or {}).get("name")
                    or f"<{base.get('record_tag')} record>",
            "type": base.get("type", {}),
            "byte_offset": base.get("byte_offset", 0),
        }
        for base in aggregate.get("base_classes", [])
        if base.get("type") or base.get("byte_offset") is not None
    ] + aggregate["direct_members"]
    for member in entries:
        offset = member.get("byte_offset")
        if offset is None or not 0 <= offset <= displacement:
            continue
        relative = displacement - offset
        name = member["name"]
        if relative == 0:
            paths.append([name])
        member_type = member["type"]
        target = member_type.get("type_reference", {})
        if member_type.get("modifiers") or target.get("tag") not in ("0x1", "0x2", "0x13", "0x17"):
            continue
        target_offset = target["offset"]
        if target_offset in ancestors or target_offset == aggregate["offset"]:
            continue
        nested = layout(data, int(target_offset, 16))
        if "array" in nested:
            index = array_index(nested["array"], relative)
            if index is not None:
                paths.append([f"{name}[{index}]"])
            continue
        if relative < (nested["recorded_byte_size"] or 0):
            paths.extend(
                [name, *path] for path in member_paths(
                    data, nested, relative, (*ancestors, aggregate["offset"])
                )
            )
    return paths


def array_index(array, displacement):
    dimensions = array.get("dimensions", [])
    if len(dimensions) != 1:
        return None
    dimension = dimensions[0]
    count = dimension["element_count"]
    if count is None:
        return None
    element = array["element_type"]
    stride_bits = array.get("recorded_stride_bits")
    if stride_bits is None:
        if element.get("modifiers") or element.get("fundamental_type") not in (
            "char", "signed char", "unsigned char"
        ):
            return None
        stride_bits = 8
    if stride_bits <= 0 or stride_bits % 8:
        return None
    index, remainder = divmod(displacement, stride_bits // 8)
    return dimension["lower"] + index if not remainder and 0 <= index < count else None


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("offsets", nargs="+", type=lambda value: int(value, 0))
    parser.add_argument("--member-offset", type=lambda value: int(value, 0))
    args = parser.parse_args()
    try:
        elf = Elf(args.elf)
        data = elf.section_data(elf.sections[elf.names.index(".debug")])
        layouts = [layout(data, offset) for offset in args.offsets]
        if args.member_offset is not None:
            for aggregate in layouts:
                if "direct_members" not in aggregate:
                    raise ValueError("--member-offset requires a class, structure or union")
                aggregate["member_lookup"] = {
                    "byte_offset": args.member_offset,
                    "paths": member_paths(data, aggregate, args.member_offset),
                }
        print(json.dumps({"sha256": elf.sha256, "types": layouts}, indent=2))
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
