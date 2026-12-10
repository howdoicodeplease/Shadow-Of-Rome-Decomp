"""Compile PS2 objects with MWCC 3.0 and schedule and align branches in simple leaves.

Build the Windows compiler driver with: python decomp/tools/matching_cc.py --build-driver
It accepts the project's normal MWCC compile-only command with an explicit -o.
"""

import io
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import zipfile

from match import Elf


def overwrites_before_read(words, register):
    """Check a straight-line sequence of the scalar instructions accepted below."""
    for word in words:
        op, rs, rt = word >> 26, word >> 21 & 31, word >> 16 & 31
        if rs == register or (op in (0, 0x28, 0x29, 0x2b) and rt == register):
            return False
        if op == 0:
            if word >> 11 & 31 == register:
                return True
        elif op not in (0x28, 0x29, 0x2b, 0x31, 0x39) and rt == register:
            return True
    return False


def explicit_guard(words, index, signed_tests):
    """Give each arm of a single guarded leaf its own path to a shared return."""
    guard, slot = words[index:index + 2]
    body = words[index + 2:-2]
    if not body or words[-1] != 0 or guard >> 16 & 31 or not (guard >> 21 & 31):
        return None
    prefix = words[:index]
    if slot == 0:
        # Branch to the body on the inverse condition. The empty arm jumps
        # over it. All original memory operations stay on their original path.
        return [*prefix, (guard ^ (1 << 26)) & 0xffff0000 | 3, 0,
                0x10000000 | (len(body) + 1), 0, *body, *words[-2:]]

    # MWCC often sets the return register to zero in the guard's delay slot.
    # Sink that assignment to the taken path only if the other arm kills it.
    if slot != 0x0000102d or not overwrites_before_read(body, 2):
        return None
    if (signed_tests and prefix and guard >> 21 & 31 == 2
            and prefix[-1] >> 26 == 0x24 and prefix[-1] >> 16 & 31 == 2):
        # lb and lbu have the same zero predicate, and both paths kill v0.
        prefix[-1] ^= 4 << 26
    delay = 0
    if body[0] >> 16 == 0x2402:  # li v0, immediate, overwritten on the taken path
        delay, body = body[0], body[1:]
    return [*prefix, (guard & 0xffff0000) | (len(body) + 3), delay,
            *body, 0x10000002, 0, slot, *words[-2:]]


def order_store_operands(words, targets, delay_slots, index_first, late_immediates):
    moved_to = None
    for index in range(len(words) - 1):
        word, following = words[index:index + 2]
        if (index_first and word & 0xffe0003f == 0 and 1 <= (word >> 6 & 31) <= 3
                and following & 0xfc0007ff == 0x21):  # sll ; addu
            scaled = word >> 11 & 31
            left, right = following >> 21 & 31, following >> 16 & 31
            if scaled and scaled == right:
                swap = left ^ right
                words[index + 1] ^= (swap << 21) | (swap << 16)
        if (late_immediates and index != moved_to and word >> 16 & 0xffe0 == 0x2400
                and following >> 26 in (0x28, 0x29, 0x2b)
                and index not in targets and index + 1 not in targets
                and index not in delay_slots and index + 1 not in delay_slots):
            reg = word >> 16 & 31
            if reg not in (following >> 21 & 31, following >> 16 & 31):
                words[index:index + 2] = [following, word]
                # Move the constant one instruction later, leaving time for
                # its consumer. Do not keep sliding it through the store run.
                moved_to = index + 1


def aligned_body(code, explicit=False, signed_tests=False, index_first=False,
                 late_immediates=False, guard_delay=False):
    """Lay out local labels again, preserving branch destinations and delay slots."""
    if len(code) < 8 or len(code) % 4:
        return None
    words = list(struct.unpack(f"<{len(code) // 4}I", code))
    if words[-2] != 0x03E00008:  # jr ra
        return None
    branches = {}
    delay_slots = {len(words) - 1}
    # Only accept known position-independent instructions. Calls, jump tables,
    # embedded data and instructions that can observe the PC are outside this pass.
    memory_ops = {0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2b, 0x31, 0x39}
    alu_special = {0, 2, 3, 4, 6, 7, 0x21, 0x23, 0x24, 0x25, 0x26, 0x27,
                   0x2a, 0x2b, 0x2d, 0x2f}
    for index, word in enumerate(words):
        opcode = word >> 26
        if opcode in (4, 5):  # beq / bne (includes b, beqz and bnez)
            if index in delay_slots or index + 1 >= len(words):
                return None
            offset = struct.unpack("<h", struct.pack("<H", word & 0xffff))[0]
            branches[index] = index + 1 + offset
            delay_slots.add(index + 1)
        elif index == len(words) - 2 and index not in delay_slots:
            continue  # already checked the return
        elif not (opcode in memory_ops or 9 <= opcode <= 15 or opcode == 0x19
                  or (opcode == 0 and word & 63 in alu_special)):
            return None
    targets = set(branches.values())
    if targets & delay_slots or any(i < 0 or i >= len(words) for i in targets):
        return None
    order_store_operands(words, targets, delay_slots, index_first, late_immediates)
    if explicit and len(branches) == 1:
        index, target = next(iter(branches.items()))
        if target == len(words) - 2:
            expanded = explicit_guard(words, index, signed_tests)
            if expanded is not None:
                raw = struct.pack(f"<{len(expanded)}I", *expanded)
                return aligned_body(raw) or raw

    # Move an instruction into an empty branch delay slot without crossing a
    # label or moving an instruction out of another delay slot.
    removed = set()
    for index, target in list(branches.items()):
        if (index == 0 or words[index + 1] or index in targets
                or index - 1 in delay_slots):
            continue
        branch, prior = words[index], words[index - 1]
        opcode = prior >> 26
        dest = prior >> 16 & 31
        store = branch >> 16 == 0x1000 and opcode in (0x28, 0x29, 0x2b, 0x39)
        # These immediate instructions cannot trap. Both paths execute the
        # delay slot, provided the branch does not read the value being moved.
        immediate = (guard_delay and opcode in (9, 12, 13, 14, 15, 0x19)
                     and dest not in (branch >> 21 & 31, branch >> 16 & 31))
        if store or immediate:
            words[index - 1], words[index] = words[index], words[index - 1]
            del branches[index]
            branches[index - 1] = target
            removed.add(index + 1)

    positions = []
    result = []
    for index, word in enumerate(words):
        if index in targets and len(result) % 2:
            result.append(0)
        positions.append(len(result))
        if index not in removed:
            result.append(word)
    for index, target in branches.items():
        distance = positions[target] - positions[index] - 1
        if not -32768 <= distance <= 32767:
            return None
        result[positions[index]] = (words[index] & 0xffff0000) | (distance & 0xffff)
    body = struct.pack(f"<{len(result)}I", *result)
    return body if body != code else None


def align_object(path, **options):
    obj = Elf(path)
    # MWCC's stripped single-function layout. Other layouts can contain
    # additional code offsets (debug lines, exception tables, relocations).
    layout = ["", ".symtab", ".strtab", ".shstrtab", ".comment", ".text",
              ".mwcats", ".rel.mwcats"]
    if obj.kind != 1 or obj.segments or obj.names != layout:
        return
    symbols, text, cats, rel = (obj.sections[i] for i in (1, 5, 6, 7))
    if (symbols[1] != 2 or symbols[5] != 48 or symbols[9] != 16
            or text[1:4] != (1, 6, 0) or text[8] < 8 or cats[5] != 8
            or rel[6:8] != (1, 6) or obj.section_data(rel) != struct.pack("<II", 4, 0x202)):
        return
    syms = list(struct.iter_unpack("<IIIBBH", obj.section_data(symbols)))
    if (syms[0] != (0,) * 6 or syms[1][3:] != (3, 0, 6)
            or syms[2][1:] != (0, text[5], 0x12, 0, 5)):
        return
    if text[5] > 65535 or obj.section_data(cats) != struct.pack("<HHI", 2, text[5], 0):
        return
    body = aligned_body(obj.section_data(text), **options)
    if body is None or len(body) > 65535:
        return

    # Preserve file alignment of all subsequent sections and the section table.
    old_end = text[4] + text[5]
    section_table, = obj.unpack("I", 32)
    alignment = max(4, *(s[8] for s in obj.sections))
    if section_table < old_end or alignment & (alignment - 1):
        return
    growth = (max(0, len(body) - text[5]) + alignment - 1) & -alignment
    data = bytearray(obj.data)
    struct.pack_into("<I", data, symbols[4] + 2 * 16 + 8, len(body))
    struct.pack_into("<H", data, cats[4] + 2, len(body))
    struct.pack_into("<I", data, 32, section_table + growth)
    for index, section in enumerate(obj.sections):
        if section[4] >= old_end:
            struct.pack_into("<I", data, section_table + index * 40 + 16, section[4] + growth)
    struct.pack_into("<I", data, section_table + 5 * 40 + 20, len(body))
    data[text[4]:old_end] = body + bytes(text[5] + growth - len(body))
    path.write_bytes(data)


def schedule_stack_constants(path):
    """Sink an independent LUI between adjacent stack-initialization stores."""
    obj = Elf(path)
    layout = ["", ".symtab", ".strtab", ".shstrtab", ".comment", ".text",
              ".rel.text", ".mwcats", ".rel.mwcats"]
    if obj.kind != 1 or obj.segments or obj.names != layout:
        return
    symbols, text, rel = (obj.sections[i] for i in (1, 5, 6))
    defined = [symbol for symbol in struct.iter_unpack("<IIIBBH", obj.section_data(symbols))
               if symbol[-1] == 5]
    if text[5] % 4 or len(defined) != 1 or defined[0][1:] != (0, text[5], 0x12, 0, 5):
        return
    words = list(struct.unpack(f"<{text[5] // 4}I", obj.section_data(text)))
    if not words or words[0] >> 16 != 0x27bd:
        return
    pinned = {offset // 4 for offset, _ in struct.iter_unpack("<II", obj.section_data(rel))}
    limit = len(words)
    for index, word in enumerate(words):
        op = word >> 26
        if op in (1, 4, 5, 6, 7, 20, 21, 22, 23):
            delta = (word & 0x7fff) - (word & 0x8000)
            pinned.add(index + 1 + delta)
        elif op == 0 and word & 63 in (8, 9) and word != 0x03e00008:
            return  # A computed jump could enter the prologue.
        elif 16 <= op <= 19:
            return  # Coprocessor branches are outside this pass.
        elif op == 2 and index not in pinned:
            return  # An unrelocated jump may name an internal label.
        if op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or (op == 0 and word & 63 in (8, 9)):
            limit = min(limit, index)
    data = bytearray(obj.data)
    for index in range(1, limit - 2):
        load, store, use = words[index:index + 3]
        reg = load >> 16 & 31
        if (load >> 21 == 0x1e0 and reg not in (0, 29)
                and store >> 21 == 0x57d and store >> 16 & 31 != reg
                and use >> 26 == 0x2b and use >> 16 & 31 == reg
                and use >> 21 & 31 != reg
                and not pinned.intersection((index, index + 1))):
            struct.pack_into("<II", data, text[4] + index * 4, store, load)
    if data != obj.data:
        path.write_bytes(data)


PROFILES = {
    "retail": ("3.0b38-030307", ("-O3", "-Cpp_exceptions=off")),
    "decoder": ("mwcps2-3.0.1-020123",
                ("-O3", "-Cpp_exceptions=off", "-sdatathreshold=0", "-opt", "full")),
}


def build_driver(directory="matching-cc"):
    from pip._vendor.distlib.scripts import ScriptMaker

    tools = Path(__file__).resolve().parent
    output = tools.parent / "build/toolchains" / directory / "mwccps2.exe"
    output.parent.mkdir(parents=True, exist_ok=True)
    launcher = ScriptMaker(None, str(output.parent))._get_launcher("t")
    archive = io.BytesIO()
    with zipfile.ZipFile(archive, "w") as bundle:
        for name, member in [("matching_cc.py", "__main__.py"), ("match.py", "match.py"),
                             ("r5900.py", "r5900.py")]:
            bundle.writestr(zipfile.ZipInfo(member), (tools / name).read_bytes())
    output.write_bytes(launcher + f'#!"{sys.executable}"\n'.encode() + archive.getvalue())
    print(output)


def main(args):
    if args == ["--build-driver"]:
        build_driver()
        return 0
    if args == ["--build-profile-driver"]:
        build_driver("matching-profiles")
        return 0
    driver = Path(sys.argv[0]).resolve()
    compilers = (driver.parent.parent if driver.suffix.lower() == ".exe" else
                 driver.parent.parent / "build/toolchains")
    stack_constants = "-mstack-constants" in args
    args = [arg for arg in args if arg != "-mstack-constants"]
    selections = [arg for arg in args if arg.startswith("--profile=")]
    if selections or driver.parent.name == "matching-profiles":
        profile = selections[0].partition("=")[2] if selections else "retail"
        if len(selections) > 1 or profile not in PROFILES:
            print("Select one compiler profile: retail or decoder", file=sys.stderr)
            return 2
        directory, defaults = PROFILES[profile]
        forwarded = [arg for arg in args if arg not in selections]
        # Later command-line options let callers override the profile defaults.
        flags = defaults if "-c" in forwarded else ()
        status = subprocess.call([compilers / directory / "mwccps2.exe",
                                  *flags, *forwarded])
        if (not status and stack_constants and "-c" in forwarded and "-o" in forwarded
                and forwarded.index("-o") + 1 < len(forwarded)):
            schedule_stack_constants(Path(forwarded[forwarded.index("-o") + 1]))
        return status
    compiler = compilers / "3.0-011126/mwccps2.exe"
    switches = {"-mexplicit-branches": "explicit", "-msigned-byte-tests": "signed_tests",
                "-mindex-first": "index_first", "-mlate-immediates": "late_immediates",
                "-mguard-delay": "guard_delay"}
    options = {name: True for flag, name in switches.items() if flag in args}
    args = [arg for arg in args if arg not in switches]
    if "-c" not in args or "-o" not in args:
        return subprocess.call([compiler, *args])
    output_arg = args.index("-o") + 1
    if output_arg >= len(args):
        return subprocess.call([compiler, *args])
    output = Path(args[output_arg]).resolve()
    with tempfile.TemporaryDirectory(dir=output.parent) as work:
        staged = Path(work) / output.name
        args[output_arg] = str(staged)
        status = subprocess.call([compiler, *args])
        if status:
            return status
        align_object(staged, **options)
        if stack_constants:
            schedule_stack_constants(staged)
        staged.replace(output)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
