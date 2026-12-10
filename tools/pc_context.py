"""Look up DWARF source and lexical metadata at instruction addresses."""

import argparse
import json
from pathlib import Path
import struct

from dwarf1 import inventory, line_rows, subprogram
from match import Elf


def covers_pc(variable, address):
    return all(
        "low_pc" in scope and "high_pc" in scope
        and int(scope["low_pc"], 16) <= address < int(scope["high_pc"], 16)
        for scope in variable["lexical_scopes"]
    )


def lookup(elf, addresses):
    report = inventory(elf)
    debug = elf.section_data(elf.sections[elf.names.index(".debug")])
    lines = elf.section_data(elf.sections[elf.names.index(".line")]) if ".line" in elf.names else None
    ranges = [(int(item["address"], 16), item) for item in report["functions"]]
    results = []
    for address in addresses:
        if not 0 <= address <= 0xFFFFFFFF or address % 4:
            raise ValueError(f"instruction address {address:#x} is not an aligned 32-bit address")
        matches = []
        for start, function in ranges:
            if not start <= address < start + function["size"]:
                continue
            units = function["compilation_units"]
            codewarrior = any(unit["producer"] == "MW MIPS C Compiler" for unit in units)
            statements = []
            if lines is not None:
                for unit in units:
                    offset = unit["line_offset"]
                    if offset is None:
                        continue
                    rows = [(pc, line, column) for pc, line, column in line_rows(lines, offset)
                            if start <= pc <= address]
                    if rows:
                        nearest = max(row[0] for row in rows)
                        statements.extend({
                            "address": hex(pc), "line": line, "column": column,
                            "source": unit["source"], "exact_address": pc == address,
                        } for pc, line, column in rows if pc == nearest)
            signatures = []
            for offset in function["subprogram_offsets"]:
                signature = subprogram(debug, int(offset, 16), codewarrior=codewarrior,
                                       include_locals=True)
                locals_ = signature.pop("local_variables")
                signature["locals_in_recorded_scope"] = [
                    item for item in locals_ if covers_pc(item, address)
                ]
                signatures.append(signature)
            matches.append({
                "address": function["address"], "size": function["size"],
                "names": function["names"], "nearest_line_rows": statements,
                "subprograms": signatures,
            })
        results.append({"pc": hex(address), "matches": matches})
    return {"sha256": report["sha256"], "queries": results}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("pcs", nargs="+", type=lambda value: int(value, 0))
    args = parser.parse_args()
    try:
        print(json.dumps(lookup(Elf(args.elf), args.pcs), indent=2))
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
