"""Inspect ELF32 LE MIPS files and compare linked function bytes."""

import argparse
from collections import Counter
from difflib import SequenceMatcher
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile
import time

from r5900 import disassemble, difference_kind


class Elf:
    def __init__(self, path):
        self.data = Path(path).read_bytes()
        (ident, self.kind, machine, version, self.entry, phoff, shoff,
         self.flags, ehsize, phsize, phcount, shsize, shcount,
         names_index) = self.unpack("16sHHIIIIIHHHHHH", 0)
        if (ident[:7] != b"\x7fELF\x01\x01\x01" or machine != 8
                or version != 1 or ehsize != 52):
            raise ValueError("expected ELF32 little-endian MIPS")
        if (phcount and phsize != 32) or shsize != 40 or not 0 < names_index < shcount:
            raise ValueError("unsupported ELF table layout")
        self.segments = [self.unpack("8I", phoff + i * phsize) for i in range(phcount)]
        self.sections = [self.unpack("10I", shoff + i * shsize) for i in range(shcount)]
        names = self.section_data(self.sections[names_index])
        self.names = [self.string(names, section[0]) for section in self.sections]

    def unpack(self, fmt, offset):
        return struct.unpack_from("<" + fmt, self.data, offset)

    def read(self, offset, size):
        if offset < 0 or size < 0 or offset + size > len(self.data):
            raise ValueError("ELF range exceeds file bounds")
        return self.data[offset:offset + size]

    def section_data(self, section):
        if section[1] == 8:
            raise ValueError("NOBITS section has no file contents")
        return self.read(section[4], section[5])

    def loaded_bytes(self, address, size):
        offsets = [
            offset + address - virtual
            for kind, offset, virtual, _, file_size, _, _, _ in self.segments
            if kind == 1 and virtual <= address and size > 0
            and address + size <= virtual + file_size
        ]
        if len(offsets) != 1:
            raise ValueError("range lacks a unique file-backed load mapping")
        return self.read(offsets[0], size)

    @staticmethod
    def string(table, offset):
        end = table.find(b"\0", offset)
        if end < 0:
            raise ValueError("invalid ELF string")
        return table[offset:end].decode("ascii", errors="replace")

    @property
    def sha256(self):
        return hashlib.sha256(self.data).hexdigest()

    def function(self, name):
        matches = set()
        for section in self.sections:
            if section[1] != 2:
                continue
            data = self.section_data(section)
            strings = self.section_data(self.sections[section[6]])
            if section[9] != 16:
                raise ValueError("unsupported ELF symbol size")
            for index, address, size, info, _, owner in struct.iter_unpack("<IIIBBH", data):
                if (info & 15 == 2 and 0 < owner < len(self.sections)
                        and self.string(strings, index) == name):
                    target = self.sections[owner]
                    if not (target[2] & 4 and target[3] <= address
                            and address + size <= target[3] + target[5]):
                        raise ValueError("candidate symbol exceeds executable section")
                    matches.add((address, size))
        if len(matches) != 1:
            raise ValueError(f"expected one defined function symbol named {name}")
        return matches.pop()

    def functions_at(self, address):
        """Names of defined function symbols starting at this address."""
        names = []
        for section in self.sections:
            if section[1] != 2:
                continue
            data = self.section_data(section)
            strings = self.section_data(self.sections[section[6]])
            if section[9] != 16:
                raise ValueError("unsupported ELF symbol size")
            for index, target, size, info, _, owner in struct.iter_unpack(
                    "<IIIBBH", data):
                if info & 15 == 2 and target == address:
                    names.append(self.string(strings, index))
        return names

    def code(self, address, size):
        if self.kind != 2 or size <= 0 or address % 4 or size % 4:
            raise ValueError("expected linked ET_EXEC and a positive word-aligned range")
        if any(section[1] in (4, 9, 19) for section in self.sections):
            raise ValueError("ELF contains relocation sections; use a fully resolved link")
        if any(segment[0] in (2, 3) for segment in self.segments):
            raise ValueError("dynamic ELF cannot be used for static verification")
        offsets = [
            offset + address - virtual
            for kind, offset, virtual, _, file_size, _, flags, _ in self.segments
            if kind == 1 and flags & 1 and virtual <= address
            and address + size <= virtual + file_size
        ]
        if len(offsets) != 1:
            raise ValueError("function range lacks an unambiguous executable file mapping")
        return self.read(offsets[0], size)

    def register_info(self):
        register_info = []
        for name, section in zip(self.names, self.sections):
            if name == ".reginfo" and section[1] == 0x70000006 and section[5] == 24:
                gpr_mask, *rest = struct.unpack("<6I", self.section_data(section))
                register_info.append({
                    "gpr_mask": hex(gpr_mask),
                    "coprocessor_masks": [hex(mask) for mask in rest[:4]],
                    "gp_value": hex(rest[4]),
                })
        return register_info

    def inspect(self):
        pattern = re.compile(
            rb"(?i)gcc|gnu c[+]*|metrowerks|codewarrior|pro\s*dg|sn systems|ee-gcc"
        )
        clues = []
        for match in re.finditer(rb"[ -~]{8,}", self.data):
            if pattern.search(match.group()):
                clues.append({"offset": hex(match.start()),
                              "text": match.group()[:200].decode("ascii")})
        return {
            "sha256": self.sha256, "file_size": len(self.data),
            "elf_type": self.kind, "entry": hex(self.entry), "flags": hex(self.flags),
            "mips_register_info": self.register_info(),
            "comment": [
                value.decode("ascii", errors="replace")
                for name, section in zip(self.names, self.sections) if name == ".comment"
                for value in self.section_data(section).split(b"\0") if value
            ],
            "sections": [
                dict(name=name, type=kind, flags=hex(flags), address=hex(address),
                     offset=hex(offset), size=size, entry_size=entry_size)
                for name, (_, kind, flags, address, offset, size, _, _, _, entry_size)
                in zip(self.names, self.sections)
            ],
            "segments": [
                dict(type=kind, offset=hex(offset), address=hex(address),
                     file_size=size, memory_size=memory, flags=flags)
                for kind, offset, address, _, size, memory, flags, _ in self.segments
            ],
            "compiler_string_hits": clues,
        }


def edit_blocks(expected, actual, address):
    reference = list(struct.iter_unpack("<I", expected))
    candidate = list(struct.iter_unpack("<I", actual))
    if max(len(reference), len(candidate)) > 512:
        return {"status": "skipped", "reason": "range exceeds 512 words"}
    matcher = SequenceMatcher(a=reference, b=candidate, autojunk=False)
    blocks = []
    for kind, left, left_end, right, right_end in matcher.get_opcodes():
        if kind != "equal":
            blocks.append({
                "operation": kind,
                "reference_address": hex(address + 4 * left),
                "candidate_address": hex(address + 4 * right),
                "reference_words": left_end - left,
                "candidate_words": right_end - right,
            })
    return {"status": "complete", "blocks": blocks}


def compare(original, candidate, address, size, symbol, objdump=None, *,
            diagnostic_deadline=None, align=False, max_diffs=None):
    expected = original.code(address, size)
    if candidate.kind != 2:
        raise ValueError("candidate must be a linked ET_EXEC")
    candidate_address, candidate_size = candidate.function(symbol)
    if candidate_address != address:
        raise ValueError("candidate must link at the original function address")
    actual = candidate.code(candidate_address, candidate_size)
    differences = []
    decoded_kinds = Counter()
    for offset in range(0, max(len(expected), len(actual)), 4):
        before, after = expected[offset:offset + 4], actual[offset:offset + 4]
        if before != after:
            differences.append({
                "address": hex(address + offset),
                "expected": hex(int.from_bytes(before, "little")) if before else None,
                "actual": hex(int.from_bytes(after, "little")) if after else None,
            })
    if differences and objdump:
        try:
            with tempfile.TemporaryDirectory(prefix="ps2-diff-") as directory:
                listings = []
                for code in (expected, actual):
                    timeout = 15
                    if diagnostic_deadline is not None:
                        timeout = min(timeout, diagnostic_deadline - time.monotonic())
                        if timeout <= 0:
                            raise TimeoutError("run time budget exhausted before disassembly")
                    listings.append(disassemble(objdump, directory, code, address, timeout=timeout))
                before_lines, after_lines = listings
        except (OSError, ValueError, subprocess.SubprocessError) as error:
            diagnostic = str(error)
        else:
            diagnostic = None
            for item in differences:
                index = (int(item["address"], 16) - address) // 4
                item["expected_instruction"] = before_lines[index] if index < len(before_lines) else None
                item["actual_instruction"] = after_lines[index] if index < len(after_lines) else None
                kind = difference_kind(item["expected_instruction"], item["actual_instruction"])
                item["instruction_difference_kind"] = kind
                decoded_kinds[kind] += 1
    else:
        diagnostic = None
    shown = differences if max_diffs is None else differences[:max_diffs]
    result = {
        "match": expected == actual,
        "original_size": size,
        "candidate_size": candidate_size,
        "original_function_sha256": hashlib.sha256(expected).hexdigest(),
        "candidate_function_sha256": hashlib.sha256(actual).hexdigest(),
        "word_differences": shown,
    }
    if len(shown) != len(differences):
        result["differing_words"] = len(differences)
        result["omitted_word_differences"] = len(differences) - len(shown)
    if diagnostic:
        result["disassembly_error"] = diagnostic
    if decoded_kinds:
        result["instruction_difference_counts"] = dict(decoded_kinds)
    if differences and align:
        if diagnostic_deadline is not None and time.monotonic() >= diagnostic_deadline:
            result["instruction_alignment"] = {"status": "skipped", "reason": "run time budget exhausted"}
        else:
            result["instruction_alignment"] = edit_blocks(expected, actual, address)
    return result


def integer(value):
    return int(value, 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    inspect = commands.add_parser("inspect")
    inspect.add_argument("elf")
    verify = commands.add_parser("verify")
    verify.add_argument("original")
    verify.add_argument("candidate")
    verify.add_argument("--sha256", required=True)
    verify.add_argument("--address", type=integer, required=True)
    verify.add_argument("--size", type=integer, required=True)
    verify.add_argument("--symbol", required=True)
    verify.add_argument("--objdump", type=Path, help="annotate differing instructions")
    verify.add_argument("--align", action="store_true", help="group inserted, deleted and replaced words")
    verify.add_argument("--max-diffs", type=int, help="limit listed word differences")
    args = parser.parse_args()
    if args.command == "inspect":
        print(json.dumps(Elf(args.elf).inspect(), indent=2))
        return 0
    if args.max_diffs is not None and args.max_diffs < 0:
        parser.error("--max-diffs must be nonnegative")
    original = Elf(args.original)
    if original.sha256 != args.sha256.lower():
        raise ValueError("original ELF SHA-256 differs from the expected revision")
    if ".debug" in original.names:
        from dwarf1 import inventory

        ranges = inventory(original)["functions"]
        if not any(int(item["address"], 16) == args.address and item["size"] == args.size
                   for item in ranges):
            raise ValueError("original range does not match a mapped DWARF 1 function record")
    result = compare(original, Elf(args.candidate), args.address, args.size, args.symbol,
                     args.objdump.resolve() if args.objdump else None, align=args.align,
                     max_diffs=args.max_diffs)
    print(json.dumps(result, indent=2))
    return 0 if result["match"] else 1


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, IndexError, struct.error) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
