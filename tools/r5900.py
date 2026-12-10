"""Disassemble an exact R5900 byte range with GNU objdump."""

from pathlib import Path
import re
import subprocess


def disassemble(objdump, directory, code, start, *, timeout=15):
    binary = Path(directory) / "function.bin"
    binary.write_bytes(code)
    result = subprocess.run(
        [str(objdump), "-D", "-z", "-b", "binary", "-m", "mips:5900", "-EL",
         f"--adjust-vma={start:#x}", str(binary)],
        check=True, capture_output=True, text=True, timeout=timeout,
    )
    lines = re.findall(r"^\s*([0-9a-f]+):\s+([^\n]+)", result.stdout, re.M)
    addresses = [int(address, 16) for address, _ in lines]
    if addresses != list(range(start, start + len(code), 4)):
        raise ValueError(f"objdump output does not cover all words at {start:#x}")
    return [f"{address}: {instruction}" for address, instruction in lines]


def difference_kind(before, after):
    if before is None or after is None:
        return "missing-word"
    # A listing line contains the address, raw word, mnemonic and optional operands.
    left = before.split(maxsplit=3)
    right = after.split(maxsplit=3)
    if len(left) < 3 or len(right) < 3 or left[2] == ".word" or right[2] == ".word":
        return "undecoded"
    if left[2] != right[2]:
        return "mnemonic"
    if left[3:] == right[3:]:
        return "same-disassembly"
    if len(left) == len(right) == 4:
        form = r"^(.*?)(-?(?:0x[0-9a-f]+|[0-9]+))\((\$?[a-z0-9]+)\)$"
        a, b = re.fullmatch(form, left[3]), re.fullmatch(form, right[3])
        if a and b and (a[1], a[3]) == (b[1], b[3]) and a[2] != b[2]:
            return "stack-displacement" if a[3].lstrip("$") == "sp" else "memory-displacement"
    return "operands"
