"""Summarise legacy DWARF 1 records. Usage: python dwarf1.py ELF."""

from collections import Counter
import json
import struct
import sys

from match import Elf


def attributes(data, start, end, *, keep_metadata_blocks=False):
    values = {}
    cursor = start
    while cursor < end:
        key, = struct.unpack_from("<H", data, cursor)
        cursor += 2
        form = key & 15
        if form == 8:
            stop = data.index(b"\0", cursor, end)
            value = data[cursor:stop].decode("utf-8", errors="replace")
            cursor = stop + 1
        elif form in (3, 4):
            width = 2 if form == 3 else 4
            length = int.from_bytes(data[cursor:cursor + width], "little")
            value = (data[cursor + width:cursor + width + length]
                     if keep_metadata_blocks and key in (0x23, 0x63, 0x83, 0xA3) else None)
            cursor += width + length
        elif form in (1, 2, 5, 6, 7):
            width = {1: 4, 2: 4, 5: 2, 6: 4, 7: 8}[form]
            value = int.from_bytes(data[cursor:cursor + width], "little")
            cursor += width
        else:
            raise ValueError(f"unsupported attribute form {form}")
        if cursor > end:
            raise ValueError("attribute overruns record")
        values[key] = value
    return values


def inventory(elf):
    data = elf.section_data(elf.sections[elf.names.index(".debug")])
    producers = Counter()
    languages = Counter()
    suffixes = Counter()
    tags = Counter()
    skipped = Counter()
    functions = {}
    unit = None
    unit_links = Counter()
    cursor = 0
    while cursor < len(data):
        size, = struct.unpack_from("<I", data, cursor)
        end = cursor + size
        if size < 4 or end > len(data):
            raise ValueError(f"invalid DWARF record at {cursor:#x}")
        if size >= 6:
            tag, = struct.unpack_from("<H", data, cursor + 4)
            tags[hex(tag)] += 1
            if tag in (0x06, 0x11, 0x14):
                try:
                    values = attributes(data, cursor + 6, end)
                except (ValueError, struct.error) as error:
                    skipped[str(error)] += 1
                else:
                    if tag == 0x11:
                        if unit is not None:
                            unit_links["valid" if cursor == unit["end"] else "unexpected"] += 1
                        producer = values.get(0x258, "<absent>")
                        language = values.get(0x136)
                        name = values.get(0x38, "").replace("\\", "/").rsplit("/", 1)[-1]
                        suffix = name.rpartition(".")[2].lower() if "." in name else "<absent>"
                        producers[producer] += 1
                        languages[hex(language) if language is not None else "<absent>"] += 1
                        suffixes[suffix] += 1
                        unit = {"offset": hex(cursor), "source": name, "producer": producer,
                                "language": language, "line_offset": values.get(0x106),
                                "end": values.get(0x12, 0)}
                    else:
                        low, high = values.get(0x111), values.get(0x121)
                        if low is not None and high is not None and high > low:
                            entry = functions.setdefault(
                                (low, high), {"names": set(), "units": {}, "records": []}
                            )
                            entry["names"].add(values.get(0x38, "<unnamed>"))
                            entry["records"].append(hex(cursor))
                            if unit is not None and cursor < unit["end"]:
                                entry["units"][unit["offset"]] = {
                                    key: value for key, value in unit.items() if key != "end"
                                }
        cursor = end
    valid = []
    unmapped = 0
    for (low, high), entry in sorted(functions.items()):
        try:
            elf.code(low, high - low)
        except ValueError:
            unmapped += 1
            continue
        valid.append({"address": hex(low), "size": high - low,
                      "names": sorted(entry["names"]),
                      "subprogram_offsets": entry["records"],
                      "compilation_units": list(entry["units"].values())})
    covered = end = 0
    for function in valid:
        low = int(function["address"], 16)
        high = low + function["size"]
        covered += max(0, high - max(low, end))
        end = max(end, high)
    return {"sha256": elf.sha256, "compilation_unit_producers": dict(producers),
            "compilation_unit_languages": dict(languages),
            "compilation_unit_source_extensions": dict(suffixes),
            "compilation_unit_sibling_links": dict(unit_links),
            "ranges_with_compilation_unit": sum(bool(item["compilation_units"]) for item in valid),
            "record_tags": dict(tags), "skipped_records": dict(skipped),
            "unmapped_function_ranges": unmapped, "function_ranges": len(valid),
            "function_range_bytes": covered, "functions": valid}


def line_rows(data, offset):
    """Read one legacy statement table with a length-inclusive header."""
    if not 0 <= offset <= len(data) - 8:
        raise ValueError("invalid legacy line table offset")
    size, base = struct.unpack_from("<II", data, offset)
    end = offset + size
    if size < 18 or end > len(data) or (size - 8) % 10:
        raise ValueError(f"invalid legacy line table length at {offset:#x}")
    rows = []
    for line, column, delta in struct.iter_unpack("<IHI", data[offset + 8:end]):
        if line:
            rows.append((base + delta, line, None if column == 0xFFFF else column))
    return rows


FUNDAMENTAL_TYPES = {
    1: "char", 2: "signed char", 3: "unsigned char", 4: "short",
    5: "signed short", 6: "unsigned short", 7: "integer", 8: "signed integer",
    9: "unsigned integer", 10: "long", 11: "signed long", 12: "unsigned long",
    13: "pointer", 14: "float", 15: "double precision float",
    16: "extended precision float", 20: "void", 21: "boolean",
}
MODIFIERS = {1: "pointer", 2: "reference", 3: "const", 4: "volatile"}


def type_reference(data, offset):
    result = {"offset": hex(offset)}
    if not 0 <= offset <= len(data) - 6:
        return result
    size, tag = struct.unpack_from("<IH", data, offset)
    if size < 6 or offset + size > len(data):
        return result
    result["tag"] = hex(tag)
    try:
        values = attributes(data, offset + 6, offset + size)
    except (ValueError, struct.error):
        return result
    if 0x38 in values:
        result["name"] = values[0x38]
    return result


def type_attributes(data, values):
    result = {}
    for key in (0x55, 0x63, 0x72, 0x83):
        if key not in values:
            continue
        value = values[key]
        result[hex(key)] = value.hex() if isinstance(value, bytes) else hex(value)
    if 0x55 in values and values[0x55] in FUNDAMENTAL_TYPES:
        result["fundamental_type"] = FUNDAMENTAL_TYPES[values[0x55]]
    if 0x72 in values:
        result["type_reference"] = type_reference(data, values[0x72])
    for key, width in ((0x63, 2), (0x83, 4)):
        encoded = values.get(key, b"")
        if len(encoded) < width:
            continue
        result["modifiers"] = [MODIFIERS.get(code, hex(code)) for code in encoded[:-width]]
        operand = int.from_bytes(encoded[-width:], "little")
        if key == 0x63:
            result["fundamental_type"] = FUNDAMENTAL_TYPES.get(operand, hex(operand))
        else:
            result["type_reference"] = type_reference(data, operand)
    return result


def record(data, offset):
    if not 0 <= offset <= len(data) - 6:
        raise ValueError(f"invalid DWARF record offset {offset:#x}")
    size, tag = struct.unpack_from("<IH", data, offset)
    cursor = offset + size
    if size < 6 or cursor > len(data):
        raise ValueError(f"invalid DWARF record at {offset:#x}")
    return tag, cursor, attributes(data, offset + 6, cursor, keep_metadata_blocks=True)


def children(data, cursor, limit):
    while cursor < limit:
        size, = struct.unpack_from("<I", data, cursor)
        if size < 6:
            break
        tag, end, child = record(data, cursor)
        sibling = child.get(0x12, end)
        if not end <= sibling <= limit:
            raise ValueError(f"invalid DWARF child sibling at {cursor:#x}")
        yield cursor, tag, end, child
        cursor = sibling


def location_description(encoded, *, codewarrior_float=False):
    result = {"encoding": encoded.hex()}
    if not encoded:
        result["kind"] = "empty"
    elif len(encoded) == 5:
        operand, = struct.unpack_from("<I", encoded, 1)
        if encoded[0] == 1:
            result.update(kind="register", register=operand)
        elif encoded[0] == 2:
            result.update(kind="register-relative", register=operand, displacement=0)
        elif encoded[0] == 3:
            result.update(kind="absolute", address=hex(operand))
        elif encoded[0] == 0x80 and codewarrior_float and operand < 32:
            result.update(kind="floating-register", register=operand)
    elif (len(encoded) == 11 and encoded[0] == 2
          and encoded[5] == 4 and encoded[10] == 7):
        register, = struct.unpack_from("<I", encoded, 1)
        displacement, = struct.unpack_from("<i", encoded, 6)
        result.update(kind="register-relative", register=register, displacement=displacement)
    if "kind" not in result:
        result["kind"] = "unsupported"
    return result


def variable_metadata(data, values, codewarrior):
    variable_type = type_attributes(data, values)
    result = {"name": values.get(0x38), "type": variable_type}
    if 0x23 in values:
        result["location"] = location_description(
            values[0x23], codewarrior_float=codewarrior
            and variable_type.get("fundamental_type") == "float"
            and not variable_type.get("modifiers"),
        )
    return result


def local_variables(data, cursor, limit, codewarrior, scopes=()):
    for offset, tag, end, child in children(data, cursor, limit):
        if tag == 0x0C:
            yield {"record_offset": hex(offset), "lexical_scopes": list(scopes),
                   **variable_metadata(data, child, codewarrior)}
        elif tag == 0x0B:
            scope = {"record_offset": hex(offset)}
            for key, label in ((0x111, "low_pc"), (0x121, "high_pc")):
                if key in child:
                    scope[label] = hex(child[key])
            yield from local_variables(
                data, end, child.get(0x12, end), codewarrior, (*scopes, scope)
            )


def subprogram(data, offset, *, codewarrior=False, include_locals=False):
    _, cursor, values = record(data, offset)
    limit = values.get(0x12, cursor)
    parameters = [
        variable_metadata(data, child, codewarrior)
        for _, tag, _, child in children(data, cursor, limit) if tag == 5
    ]
    result = {"record_offset": hex(offset), "name": values.get(0x38),
              "linkage_name": values.get(0x2008),
              "return_type": type_attributes(data, values), "formal_parameters": parameters}
    if include_locals:
        result["local_variables"] = list(local_variables(data, cursor, limit, codewarrior))
    return result


def absolute_variables(data, addresses=None):
    """Yield named variable records with one absolute-address location atom."""
    offset = 0
    while offset < len(data):
        size, = struct.unpack_from("<I", data, offset)
        end = offset + size
        if size < 4 or end > len(data):
            raise ValueError(f"invalid DWARF record at {offset:#x}")
        if size >= 6:
            tag, = struct.unpack_from("<H", data, offset + 4)
            if tag in (7, 12):
                values = attributes(data, offset + 6, end, keep_metadata_blocks=True)
                location = values.get(0x23)
                name = values.get(0x38)
                if name and location and len(location) == 5 and location[0] == 3:
                    address, = struct.unpack_from("<I", location, 1)
                    if address and (addresses is None or address in addresses):
                        yield address, {
                            "record_offset": hex(offset), "name": name, "tag": hex(tag),
                            "type": type_attributes(data, values),
                        }
        offset = end


if __name__ == "__main__":
    print(json.dumps(inventory(Elf(sys.argv[1])), indent=2))
