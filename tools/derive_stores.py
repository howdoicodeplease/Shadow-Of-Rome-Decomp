"""Recover retail functions built only from stores to class members.

Two-word leaves (`jr ra; sb/sh/sw rt, offset(a0)`) and longer initialisers
that do nothing but materialise constants and store them through `a0` are both
handled here. The surveyed shape of the longer group is

    li v1,2 ; sb v1,20(a0) ; sb zero,21(a0) ; ... ; jr ra ; sb zero,23(a0)

which is a run of assignments to members of the object in `a0`, ending in the
return and its delay-slot store.

For each survivor this script

  1. demangles the linkage name (same Metrowerks subset as derive_trivial.py),
  2. parses the instruction sequence into statements, rejecting anything that
     is not a constant move, a copy, a load from `a0`, a store to `a0`, or the
     final return,
  3. resolves each store offset to a member name by walking the DWARF
     base-class chain, preferring the member whose size matches the store
     width when CodeWarrior has flattened an anonymous union into the class,
  4. records the member function declarations that must be added to the
     emitted class definitions, because C++ only allows an out-of-line member
     definition when the class declares it,
  5. regenerates decomp/src/include/recovered_types.h through emit_types.py,
  6. writes one recovered source file per function and appends the manifest
     entries.

Anything the parser cannot express is reported and skipped rather than
guessed at.
"""

import argparse
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys

from derive_trivial import DemangleError, demangle, return_spelling
from dwarf1 import FUNDAMENTAL_TYPES, inventory, line_rows, record, subprogram
from emit_types import FUND_SIZES, find_by_name
from match import Elf
from type_layout import array_details, layout

RETURN_JR = 0x03E00008
A0, A1, A2, A3 = 4, 5, 6, 7
LOAD_OPS = {0x20: 1, 0x21: 2, 0x23: 4, 0x24: 1, 0x25: 2, 0x37: 8}
STORE_OPS = {0x28: 1, 0x29: 2, 0x2B: 4, 0x3F: 8}
FLOAT_STORE_OPS = {0x39, 0x3D}          # swc1 / sdc1
MOVE_FUNCTS = {0x21, 0x25, 0x2D}       # addu/or with rt == zero, and move
# Immediate arithmetic, mapped to the C++ operator. The comparisons are left
# out on purpose: slti/sltu sign handling and the int result are easy to get
# wrong, and they are rare in this pool.
IMM_OPS = {0x08: "+", 0x09: "+", 0x0C: "&", 0x0D: "|", 0x0E: "^"}
# Shifts: only `sll` is accepted, because `srl` versus `sra` cannot be told
# apart from the encoding - it depends on the C++ operand's signedness.
SHIFT_FUNCTS = {0x00: "<<"}
BINARY_FUNCTS = {0x21: "+", 0x22: "-", 0x23: "-", 0x24: "&", 0x25: "|",
                 0x26: "^", 0x2C: "+", 0x2D: "+", 0x2E: "-", 0x2F: "-"}


def pointer_add_first(words):
    """True/False when `addu` puts a0 first/second; None when ambiguous.

    Retail's operand order is a source-shape artifact: a hoisted local such as
    `p = &member[index]` emits `addu rd,a0,index`, while `member[index].field`
    emits `addu rd,index,a0`. The same function's words therefore say which
    spelling the original source used.
    """
    first = second = False
    for word in words:
        if (word >> 26) != 0 or (word & 63) != 0x21:      # addu
            continue
        rs, rt = (word >> 21) & 31, (word >> 16) & 31
        if rs == 0 or rt == 0:
            continue                                       # move, not an add
        if rs == A0:
            first = True
        if ((word >> 16) & 31) == A0:
            second = True
    if first == second:
        return None
    return first


def address_is_base(words, address):
    """True when retail materialises `address` as a base register.

    `lui r,hi; addiu/ori r,r,lo` means the original source named a symbol and
    the access uses `0(r)`. `lui at,hi; lbu ...,lo(at)` folds the address into
    the load displacement, which only the literal spelling reproduces.
    """
    high = (address >> 16) & 0xFFFF
    low = address & 0xFFFF
    for index, word in enumerate(words[:-1]):
        if (word >> 26) != 0x0F or (word & 0xFFFF) != high:
            continue
        register = (word >> 16) & 31
        following = words[index + 1]
        if ((following >> 26) not in (0x09, 0x0D)
                or ((following >> 21) & 31) != register
                or ((following >> 16) & 31) != register):
            continue
        value = (signed(following) if (following >> 26) == 0x09
                 else following & 0xFFFF)
        if (address & 0xFFFF) == (value & 0xFFFF):
            return True
    return False


def signed(word):
    immediate = word & 0xFFFF
    return immediate - 0x10000 if immediate >= 0x8000 else immediate


# Set once per function in main() so a widened access can use the sign the
# retail load actually used (`lh`/`lb` versus `lhu`/`lbu`).
CURRENT_WORDS = []
CURRENT_SYMBOLS = set()


def width_cast_spelling(width, offset):
    """Cast type matching the signedness of the retail load at `offset`."""
    opcodes = {1: (0x20, 0x24), 2: (0x21, 0x25)}.get(width)
    if opcodes is not None:
        signed_op, unsigned_op = opcodes
        for word in CURRENT_WORDS:
            op = word >> 26
            if signed(word) != offset:
                continue
            if op == signed_op:
                return "signed char" if width == 1 else "short"
            if op == unsigned_op:
                return "unsigned char" if width == 1 else "unsigned short"
    return WIDTH_TYPES.get(width)


def long_flag_statement(words, index, limit, deltas, registers, statements,
                        phase):
    """Match `ld; li; dsll32; or; sd`, setting one bit of a 64-bit flag word.

    Returns the number of words consumed, or 0. `p->mCondition |= (unsigned
    long)N << 32` compiles to exactly this group in mwccps2 3.0. The expression
    model is 32-bit, so the five instructions are recognised as one statement
    instead of being carried through registers the parser cannot type.
    """
    if index + 4 > len(words) - 1:
        return 0
    load, materialise, shift, combine = words[index:index + 4]
    # The `sd` is either the next instruction or the `jr` delay slot.
    store = words[index + 4]
    delay = False
    if store >> 26 != 0x3F and index + 4 == len(words) - 2:
        store = words[-1]
        delay = True
    if load >> 26 != 0x37 or store >> 26 != 0x3F:          # ld / sd
        return 0
    base = (load >> 21) & 31
    if base not in deltas or ((store >> 21) & 31) != base:
        return 0
    if (load & 0xFFFF) != (store & 0xFFFF):
        return 0
    if materialise >> 26 != 0x09 or ((materialise >> 21) & 31) != 0:
        return 0                       # li rt, constant
    constant = signed(materialise)
    if shift >> 26 != 0 or (shift & 63) not in (0x38, 0x3C):
        return 0                       # dsll / dsll32
    destination = (materialise >> 16) & 31
    # Shifts encode their source in `rt`; `rs` is unused and zero.
    if ((shift >> 16) & 31) != destination:
        return 0
    amount = (shift >> 6) & 31
    if (shift & 63) == 0x3C:
        amount += 32
    loaded = (load >> 16) & 31
    if combine >> 26 != 0 or (combine & 63) != 0x25:       # or
        return 0
    left, right = (combine >> 21) & 31, (combine >> 16) & 31
    if {left, right} != {loaded, destination}:
        return 0
    if ((store >> 16) & 31) != ((combine >> 11) & 31):
        return 0
    root, delta = deltas[base]
    statements.append({"offset": signed(load), "width": 8, "kind": "or64",
                       "constant": constant, "shift": amount,
                       "base": root, "delta": delta,
                       "guarded": phase["guarded"],
                       "arm": phase.get("arm")})
    if delay:
        phase["delay_claimed"] = True
        return 4
    return 5


def register_value(registers, register):
    """The value tag held in `register`, or None when it is not known."""
    if register == 0:
        return ("zero",)
    if register in registers:
        return registers[register]
    if register in INTEGER_ARGUMENTS:
        return ("reg", register)
    return None


NEGATED = {"==": "!=", "!=": "==", "<": ">=", "<=": ">", ">": "<=", ">=": "<"}
COMPARISONS = set(NEGATED)
BRANCH_OPS = {4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17}


def negate(tag):
    """The opposite of a comparison, or None when it is not one."""
    if tag[0] == "bin" and tag[1] in NEGATED:
        return ("bin", NEGATED[tag[1]], tag[2], tag[3])
    return None


def branch_to_return(words):
    """Index of the single conditional branch that targets the return, else None.

    The target is computed from the instruction index rather than an address,
    so no relocation or absolute value is involved: a branch at `i` with
    immediate `n` lands on `i + 1 + n`, which must be the `jr ra` at
    `len(words) - 2`.
    """
    return_index = len(words) - 2
    found = None
    for index, word in enumerate(words[:return_index]):
        op = word >> 26
        if op not in BRANCH_OPS:
            continue
        if found is not None:
            return None                      # more than one branch
        if index + 1 + signed(word) != return_index:
            return None                      # does not skip to the return
        found = index
    return found


def switch_to_return(words):
    """Structure of a two-case switch dispatch, or None.

    CodeWarrior compiles `switch (x) { case 0: break; case 1: <body> break; }`
    into `beq x,K,body; beqz x,end; b end; body: ...; end: jr ra`: the case
    compare first, then the zero case, then an unconditional jump over the body
    so the body sits after the dispatch. `K` is recovered from the register
    state, because it is materialised with `li` just before the compare.
    """
    return_index = len(words) - 2
    branches = [(index, word) for index, word in enumerate(words[:return_index])
                if (word >> 26) in BRANCH_OPS]
    if len(branches) != 3:
        return None
    (first, case_word), (zero, zero_word), (jump, jump_word) = branches
    if not (first < zero < jump):
        return None
    if (((jump_word >> 21) & 31) or ((jump_word >> 16) & 31)):
        return None                        # must be the unconditional `b`
    body = first + 1 + signed(case_word)
    if body != jump + 2 or body >= return_index:
        return None                        # body starts past the jump's slot
    if zero + 1 + signed(zero_word) != return_index:
        return None
    if jump + 1 + signed(jump_word) != return_index:
        return None
    # The second compare tests the same register against zero.
    if (zero_word >> 26) != 4 or ((zero_word >> 16) & 31) != 0:
        return None
    if (case_word >> 26) != 4 or ((case_word >> 21) & 31) != (
            (zero_word >> 21) & 31):
        return None
    if ((case_word >> 16) & 31) == 0:
        return None
    if any((word >> 26) in BRANCH_OPS
           for word in words[body:return_index]):
        return None
    return {"first": first, "zero": zero, "jump": jump, "body": body}


def branch_to_body(words):
    """(index, target) of a single conditional branch that guards a body, or None.

    This is `if (cond) { ... } rest;`: one conditional branch jumps over the
    body to a label before the return, there is no other branch, and the
    fall-through path through [branch+1, target) is the guarded body. It is the
    same shape `branch_to_return` handles, except the target is an ordinary
    label rather than the return, so statements after it run unconditionally.
    """
    return_index = len(words) - 2
    found = None
    for index, word in enumerate(words[:return_index]):
        op = word >> 26
        if op not in BRANCH_OPS:
            continue
        if found is not None:
            return None                      # more than one branch
        if ((word >> 21) & 31) == 0 and ((word >> 16) & 31) == 0:
            return None                      # unconditional: not this shape
        target = index + 1 + signed(word)
        if not index + 1 < target < return_index:
            return None                      # no body, or it is the return
        found = (index, target)
    return found


def if_else_to_return(words):
    """Structure of `if (cond) { then } else { else }` ending at the return.

    The shape is `cond_branch cond,else; delay; then...; b end; delay;
    else...; end: jr ra`. The conditional branch jumps to the second arm, the
    fall-through arm ends in the unconditional branch to `end`, and `end` is
    the return itself. The delay slot of the conditional branch runs on both
    paths (a statement before the `if`), while the delay slot of the
    unconditional branch belongs to the fall-through arm, because retail
    schedules that arm's last store there.
    """
    return_index = len(words) - 2
    branches = [(index, word) for index, word in enumerate(words[:return_index])
                if (word >> 26) in BRANCH_OPS]
    if len(branches) != 2:
        return None
    conditional = [(index, word) for index, word in branches
                   if not ((word >> 26) == 4 and ((word >> 21) & 31) == 0
                           and ((word >> 16) & 31) == 0)]
    if len(conditional) != 1:
        return None
    cond, cond_word = conditional[0]
    jump = next(index for index, _ in branches if index != cond)
    if jump < cond:
        return None
    else_start = cond + 1 + signed(cond_word)
    end = jump + 1 + signed(words[jump])
    if not (cond + 2 <= jump and jump < else_start < end == return_index):
        return None
    return {"condition": cond, "else": else_start, "jump": jump, "end": end}


def replace_tag(value, old, new):
    """Replace every occurrence of `old` in a nested tag/value structure."""
    if value == old:
        return new
    if isinstance(value, tuple):
        return tuple(replace_tag(item, old, new) for item in value)
    if isinstance(value, list):
        return [replace_tag(item, old, new) for item in value]
    if isinstance(value, dict):
        return {key: replace_tag(item, old, new)
                for key, item in value.items()}
    return value


def count_tag(value, target):
    """Number of exact occurrences of `target` in a nested tag structure."""
    if value == target:
        return 1
    if isinstance(value, (tuple, list)):
        return sum(count_tag(item, target) for item in value)
    if isinstance(value, dict):
        return sum(count_tag(item, target) for item in value.values())
    return 0


def increment_member(statement):
    """The member tag when a statement is `member = member + 1`."""
    if statement.get("base_tag") is not None or statement.get("delta") is not None:
        return None
    if statement.get("base", A0) != A0:
        return None
    value = statement.get("value")
    if not (isinstance(value, tuple) and value[0] == "bin"
            and value[1] == "+" and value[3] == ("const", 1)):
        return None
    member = value[2]
    if (member[0] in ("member", "fmember")
            and member[1] == statement["offset"]
            and member[2] == statement["width"]):
        return member
    return None


def merge_post_increments(statements):
    """Fold `p = p + 1; ... *p ...` into `... *p++ ...`.

    Retail dereferences the value loaded for the increment, not a fresh load of
    the member. Writing the increment and the read separately makes this build
    reload the member; `*p++` keeps the loaded pointer and is one store shorter.
    """
    merged = False
    increments = [index for index, statement in enumerate(statements)
                  if increment_member(statement) is not None]
    if not increments:
        return statements
    member = increment_member(statements[increments[-1]])
    last_increment = increments[-1]
    reads = [(index, statement) for index, statement in enumerate(statements)
             if increment_member(statement) is None]
    total_occurrences = 0
    for _, statement in reads:
        for key in ("value", "delta", "base_tag"):
            if key in statement:
                total_occurrences += count_tag(statement[key], member)
    if not total_occurrences:
        return statements
    # Retail fuses one increment with each dereference when there are more
    # increments than reads (a standalone `p++` first). When the counts are
    # equal, the earlier read reloads the member and only reads after the last
    # increment are fused.
    if total_occurrences > len(increments):
        return statements
    if len(increments) > total_occurrences:
        selected = reads
        count = total_occurrences
    else:
        selected = [(index, statement) for index, statement in reads
                    if index > last_increment]
        count = 0
        for _, statement in selected:
            for key in ("value", "delta", "base_tag"):
                if key in statement:
                    count += count_tag(statement[key], member)
    if not count:
        return statements
    for _, statement in selected:
        for key in ("value", "delta", "base_tag"):
            if key in statement:
                statement[key] = replace_tag(statement[key], member,
                                             ("postinc", member))
    for index in increments[-count:]:
        statements[index] = None
        merged = True
    if not merged:
        return statements
    return [statement for statement in statements if statement is not None]


def collect_addrs(value, found):
    """Add every literal `("addr", N)` in a parsed tag tree to `found`."""
    if isinstance(value, tuple):
        if value and value[0] == "addr":
            found.add(value[1])
        for item in value[1:]:
            collect_addrs(item, found)
    elif isinstance(value, list):
        for item in value:
            collect_addrs(item, found)
    elif isinstance(value, dict):
        for item in value.values():
            collect_addrs(item, found)


def subtags(tag):
    """Every tuple nested in `tag`, including `tag` itself."""
    yield tag
    if isinstance(tag, tuple):
        for item in tag[1:]:
            if isinstance(item, tuple):
                yield from subtags(item)


def outermost(tags):
    """The tags that are not nested inside another tag in the same set."""
    unique = list(dict.fromkeys(tags))
    nested = set()
    for tag in unique:
        for inner in subtags(tag):
            if inner is not tag:
                nested.add(inner)
    return [tag for tag in unique if tag not in nested]


def branch_guard(word, registers):
    """C++ condition for falling through a branch that skips to the return."""
    op = word >> 26
    rs = (word >> 21) & 31
    rt = (word >> 16) & 31
    if op in (6, 7, 0x16, 0x17):             # blez/bgtz and their likely forms
        value = register_value(registers, rs)
        if value is None:
            return None
        raw = ("bin", "<=", value, ("zero",)) if op in (6, 0x16) else (
            "bin", ">", value, ("zero",))
        return negate(raw)
    left = register_value(registers, rs)
    right = register_value(registers, rt)
    if left is None or right is None:
        return None
    guard_op = "!=" if op in (4, 0x14) else "=="
    # `beqz` over a comparison is just the comparison, and `bnez` over one is
    # its negation; writing `(cmp != 0)` would work but never matches.
    if (right[0] == "zero" and left[0] == "bin" and left[1] in COMPARISONS):
        return left if guard_op == "!=" else negate(left)
    return ("bin", guard_op, left, right)


def parse_stores(words, base_registers=(A0, A1, A2, A3), raw_registers=()):
    """Parse a leaf into statements, an optional guard condition and a return.

    Returns {"statements": [...], "return_value": tag or None, "condition":
    tag or None, "diverged": bool}, or None when the shape is not supported.

    Each statement is {"offset", "width", "value", "base", "delta",
    "guarded"} where value is one of ("zero",), ("const", n), ("reg", register),
    ("member", offset, width, base, delta) or ("bin", op, left, right), and
    `guarded` marks the statements that only run when the condition holds.
    `base` is the register whose object the access is through (a0 for `this`,
    a1..a3 for a pointer parameter) and `delta` is the constant already folded
    into the base register.

    `base_registers` lists the registers that hold a class pointer at entry.
    Only those may be advanced into a base by `addu`/`addiu`/`move`: an integer
    argument used in index arithmetic has to stay an operand, because treating
    it as a base would silently reinterpret `sll v1,a1,2; addu v1,v1,a0` as an
    object-relative access.

    The supported control flow is one conditional branch whose target is the
    function's own return, which is `if (cond) { ... }` with everything else
    falling through to a single `jr ra`.
    """
    if len(words) < 2 or words[-2] != RETURN_JR:
        return None
    branch_index = branch_to_return(words)
    guarded_body = (branch_to_body(words) if branch_index is None else None)
    switch = switch_to_return(words) if (
        branch_index is None and guarded_body is None) else None
    if_else = if_else_to_return(words) if (
        branch_index is None and guarded_body is None
        and switch is None) else None
    registers = {}
    statements = []
    # Base registers map to (root object register, delta): the object pointer
    # and its pointer parameters start as their own objects (delta None), and
    # an `addu`/`addiu`/`move` produces a register holding `root + delta`.
    # Loads and stores through such a register are relative to that address,
    # which is how `array[index].field` is reached and how a store through a
    # class pointer parameter resolves against that parameter's class rather
    # than the object.
    deltas = {register: (register, None) for register in base_registers}
    phase = {"guarded": False}

    def write(register, value):
        """Assign a register, which clobbers any base it used to hold.

        Retail reuses an argument register as scratch, so `lw a1,932(a0)`
        followed by a store through `a1` is a store through the loaded pointer
        member - not through the parameter `a1` held at entry.
        """
        registers[register] = value
        deltas.pop(register, None)

    def fixed_address(register, offset):
        """(address tag, residual offset) for a `lui`-based base register.

        `lui at,0x50; lb a0,-1927(at)` addresses 0x4FF879 directly, and
        `lui v1,0x50; addiu v1,v1,-1916` forms 0x4FF884 for a later load; both
        are absolute addresses that can be spelled as literals.
        """
        tag = registers.get(register)
        if tag is None:
            return None, offset
        if tag[0] == "hi":
            return ("addr", (tag[1] + offset) & 0xFFFFFFFF), 0
        if tag[0] == "addr":
            return tag, offset
        return None, offset

    def value_of(register):
        if register == 0:
            return ("zero",)
        if register in registers:
            return registers[register]
        if register in deltas:
            root, delta = deltas[register]
            if delta is None:
                return ("reg", root)
            return ("bin", "+", ("reg", root), delta)
        return None

    def combine(delta, value):
        # Adding zero leaves a base unchanged, which is what `addu rd,a0,zero`
        # means: a plain copy of the object pointer.
        if value is None or value[0] == "zero" or (
                value[0] == "const" and value[1] == 0):
            return delta
        if delta is None:
            return value
        if delta[0] == "const" and delta[1] == 0:
            return value
        return ("bin", "+", delta, value)

    def base_value(root, delta):
        """Value expression for a register holding `root + delta`."""
        if delta is None:
            return ("reg", root)
        return ("bin", "+", ("reg", root), delta)

    def step(word):
        op = word >> 26
        rs = (word >> 21) & 31
        rt = (word >> 16) & 31
        rd = (word >> 11) & 31
        shamt = (word >> 6) & 31
        funct = word & 63
        if word == 0:
            return True                      # nop delay slot
        if op in (0x09, 0x0C, 0x0D, 0x0E) and rs == 0:
            # addiu/andi/ori/xori against zero materialise a constant.
            constant = signed(word) if op == 0x09 else word & 0xFFFF
            write(rt, ("const", constant))
            return True
        if op == 0x0F:                        # lui rt, imm
            write(rt, ("hi", (word & 0xFFFF) << 16))
            return True
        if (op in (0x09, 0x0D) and rs in registers
                and registers[rs][0] == "hi"):
            # `lui` + `addiu`/`ori` forms an absolute address.
            high = registers[rs][1]
            low = signed(word) if op == 0x09 else (word & 0xFFFF)
            write(rt, ("addr", (high + low) & 0xFFFFFFFF))
            return True
        if op in (0x0A, 0x0B):               # slti/sltiu rt, rs, imm
            source = register_value(registers, rs)
            if source is None:
                return False
            write(rt, ("bin", "<", source, ("const", signed(word))))
            return True

        # `base = base + <value>` forms or advances a base register.
        if op == 0 and funct == 0x21 and (rs in deltas or rt in deltas):
            if rs in deltas and rt in deltas:
                root, left = deltas[rs]
                _, right = deltas[rt]
                if left is None and right is None:
                    return False        # pointer plus pointer with no offsets
                combined = combine(left, right)
            else:
                base_side = rs if rs in deltas else rt
                root, delta = deltas[base_side]
                other = rt if base_side == rs else rs
                added = value_of(other)
                if added is None:
                    return False
                combined = combine(delta, added)
            deltas[rd] = (root, combined)
            # `this` stays a base register with no shadow value: a store that
            # reads it back goes through `deltas`, and `parameter_name` spells
            # it `this`. Every other derived register also needs a value tag so
            # a later instruction can use it as an operand.
            if rd != A0:
                registers[rd] = base_value(root, combined)
            else:
                registers.pop(A0, None)
            return True
        if op == 0x09 and rs in deltas:
            # addiu is I-type: its destination is `rt`, not `rd` (bits 11-15
            # are part of the immediate).
            root, delta = deltas[rs]
            derived = combine(delta, ("const", signed(word)))
            deltas[rt] = (root, derived)
            if rt != A0:
                registers[rt] = base_value(root, derived)
            else:
                registers.pop(A0, None)
            return True
        if op == 0 and funct in MOVE_FUNCTS and rt == 0 and rs in deltas:
            deltas[rd] = deltas[rs]
            if rd != A0:
                registers[rd] = base_value(*deltas[rd])
            else:
                registers.pop(A0, None)
            return True
        if op in IMM_OPS:
            base = register_value(registers, rs)
            if base is None:
                return False
            # addi/addiu take a signed immediate; andi/ori/xori zero-extend an
            # unsigned one. Getting this wrong renders `x - 1` as `x + 65535`,
            # which also makes CodeWarrior pick a different scratch register.
            immediate = signed(word) if op in (0x08, 0x09) else word & 0xFFFF
            write(rt, ("bin", IMM_OPS[op], base, ("const", immediate)))
            return True
        if op == 0 and funct in MOVE_FUNCTS and rt == 0:
            value = register_value(registers, rs)
            if value is None:
                return False
            write(rd, value)
            return True
        if op == 0 and funct in SHIFT_FUNCTS:
            source = register_value(registers, rt)
            if source is None:
                return False
            write(rd, ("bin", SHIFT_FUNCTS[funct], source, ("const", shamt)))
            return True
        if op == 0 and funct in BINARY_FUNCTS:
            left = register_value(registers, rs)
            right = register_value(registers, rt)
            if left is None or right is None:
                return False
            write(rd, ("bin", BINARY_FUNCTS[funct], left, right))
            return True
        if op in STORE_OPS and (rs in deltas or rs in registers
                                or rs in raw_registers):
            value = register_value(registers, rt)
            if value is None:
                return False
            offset = signed(word)
            address, residual = fixed_address(rs, offset)
            statement = {"offset": residual, "width": STORE_OPS[op],
                         "value": value, "guarded": phase["guarded"],
                         "arm": phase.get("arm")}
            if address is not None:
                statement["base_tag"] = address
            elif rs in deltas:
                root, delta = deltas[rs]
                statement["offset"] = offset
                statement["base"] = root
                statement["delta"] = delta
            elif rs in raw_registers:
                # A store through a raw pointer parameter (`void*`, `char*`).
                statement["base_tag"] = ("reg", rs)
            else:
                # A store through a register that holds a loaded value: retail
                # dereferences a pointer member (`lw v1,1600(a0); sb a1,1870(v1)`),
                # which the caller resolves against the member's pointee type.
                statement["base_tag"] = registers[rs]
            statements.append(statement)
            return True
        if op == 0x39 and (rs in deltas or rs in registers):   # swc1 ft,off(rs)
            statement = {"offset": signed(word), "width": 4,
                         "value": ("freg", rt), "guarded": phase["guarded"],
                         "arm": phase.get("arm")}
            if rs in deltas:
                root, delta = deltas[rs]
                statement["base"] = root
                statement["delta"] = delta
            else:
                statement["base_tag"] = registers[rs]
            statements.append(statement)
            return True
        if op == 0x31 and (rs in deltas or rs in registers):    # lwc1 ft,off(rs)
            offset = word & 0xFFFF
            if offset >= 0x8000:
                offset -= 0x10000
            if rs in deltas:
                root, delta = deltas[rs]
                registers[("f", rt)] = ("fmember", offset, 4, root, delta)
            else:
                # Load through a computed pointer: `p->mTable[i].field`.
                registers[("f", rt)] = ("fraw", offset, 4, registers[rs])
            return True
        if op in LOAD_OPS and rs in deltas:
            offset = word & 0xFFFF
            if offset >= 0x8000:
                offset -= 0x10000
            root, delta = deltas[rs]
            write(rt, ("member", offset, LOAD_OPS[op], root, delta))
            return True
        if op in LOAD_OPS and (rs in raw_registers or rs in registers):
            offset = word & 0xFFFF
            if offset >= 0x8000:
                offset -= 0x10000
            address, residual = fixed_address(rs, offset)
            if address is not None:
                write(rt, ("raw", residual, LOAD_OPS[op], address))
                return True
            if rs in raw_registers:
                # A load through a raw pointer parameter: the pointee is not a
                # class, so the access is a typed read at a byte offset.
                write(rt, ("raw", offset, LOAD_OPS[op], ("reg", rs)))
                return True
            # A load through a register that holds a loaded pointer member:
            # `lw v1,1692(a0); lbu v1,1104(v1)`. The value is a typed read at
            # a byte offset from that pointer, which the store path and the
            # return expression already know how to spell.
            write(rt, ("raw", offset, LOAD_OPS[op], registers[rs]))
            return True
        return False

    if guarded_body is not None:
        # `if (cond) { body } rest;`: the branch jumps over the body, the delay
        # slot and the prefix run unconditionally, and so does everything from
        # the target to the return.
        index, target = guarded_body
        for position in range(index):
            if not step(words[position]):
                return None
        condition = branch_guard(words[index], registers)
        if condition is None:
            return None
        if not step(words[index + 1]):
            return None                      # the delay slot runs either way
        phase["guarded"] = True
        for position in range(index + 2, target):
            if not step(words[position]):
                return None
        phase["guarded"] = False
        for position in range(target, len(words) - 2):
            if not step(words[position]):
                return None
        if not step(words[-1]):
            return None
        value = registers.get(2)
        return {"statements": statements, "return_value": value,
                "condition": condition, "diverged": False}

    if switch is not None:
        # Two-case switch: `case 0: break; case K: <body> break;`.
        for index in range(switch["first"]):
            if not step(words[index]):
                return None
        zero_word = words[switch["zero"]]
        case_word = words[switch["first"]]
        subject = register_value(registers, (zero_word >> 21) & 31)
        case_value = register_value(registers, (case_word >> 16) & 31)
        if subject is None or case_value is None:
            return None
        if case_value[0] != "const" or case_value[1] <= 0:
            return None
        phase["guarded"] = True
        for index in range(switch["body"], len(words) - 2):
            if not step(words[index]):
                return None
        if not statements or registers.get(2) is not None:
            return None
        if not step(words[-1]):
            return None
        return {"statements": statements, "return_value": None,
                "condition": None, "diverged": False,
                "switch": {"subject": subject, "case": case_value[1]}}

    if if_else is not None:
        # `if (cond) { then } else { else }`: the conditional branch jumps to
        # the second arm, its delay slot runs on both paths, the fall-through
        # arm ends in an unconditional branch to the shared return, and that
        # branch's delay slot is the arm's last statement.
        for position in range(if_else["condition"]):
            if not step(words[position]):
                return None
        condition = branch_guard(words[if_else["condition"]], registers)
        if condition is None:
            return None
        if not step(words[if_else["condition"] + 1]):
            return None
        common_registers = dict(registers)
        common_deltas = dict(deltas)
        phase["arm"] = "then"
        for position in range(if_else["condition"] + 2, if_else["jump"]):
            if not step(words[position]):
                return None
        if not step(words[if_else["jump"] + 1]):
            return None
        then_registers = dict(registers)
        then_deltas = dict(deltas)
        registers.clear()
        registers.update(common_registers)
        deltas.clear()
        deltas.update(common_deltas)
        phase["arm"] = "else"
        for position in range(if_else["else"], if_else["end"]):
            if not step(words[position]):
                return None
        else_registers = dict(registers)
        else_deltas = dict(deltas)
        phase["arm"] = "after"
        # The return delay slot runs after both arms; start from the second
        # arm's state so a store through `a0` still resolves.
        deltas.clear()
        deltas.update(common_deltas)
        before_final = registers.get(2)
        if not step(words[-1]):
            return None
        after_final = registers.get(2)
        common_return = after_final if after_final != before_final else None
        arm_returns = None
        if (common_return is None
                and then_registers.get(2) is not None
                and else_registers.get(2) is not None):
            arm_returns = {"then": then_registers.get(2),
                           "else": else_registers.get(2)}
        if not statements:
            return None
        return {"statements": statements, "return_value": common_return,
                "condition": condition, "diverged": False,
                "if_else": True, "arm_returns": arm_returns}

    condition = None
    value_at_branch = None
    value_after_branch = None
    snapshot = {}
    index = 0
    while index < len(words) - 2:
        word = words[index]
        if index == branch_index:
            condition = branch_guard(word, registers)
            if condition is None:
                return None
            value_at_branch = registers.get(2)
            snapshot = dict(registers)
            phase["guarded"] = True
            index += 1
            continue
        if branch_index is not None and index == branch_index + 1:
            # The branch delay slot runs on both paths, so its value is what
            # the skipped path returns.
            if not step(word):
                return None
            value_after_branch = registers.get(2)
            index += 1
            continue
        if branch_index is None:
            consumed = long_flag_statement(words, index, len(words) - 2,
                                           deltas, registers, statements, phase)
            if consumed:
                index += consumed
                continue
        if not step(word):
            return None
        index += 1
    value_in_guarded = registers.get(2)
    value_before_return = value_in_guarded
    if not phase.get("delay_claimed") and not step(words[-1]):
        return None
    value_at_return = registers.get(2)
    value_at_return = registers.get(2)
    float_return = registers.get(("f", 0))
    if not statements and value_at_return is None and float_return is None:
        # Nothing to emit: a leaf with neither a store nor a return value has
        # no recoverable body. A return-only leaf (`return p->flag & 0x80;`)
        # is fine even with no statements.
        return None

    guard_value = None
    if (not statements and condition is not None and value_at_return is not None
            and value_at_branch is not None):
        # `int v = ...; if (cond) v = ...; return v;`: the branch guards no
        # store, only an update to the value that is returned. The local is the
        # outermost value the register state held at the branch that also
        # appears inside the returned expression.
        pool = [tag for tag in snapshot.values() if tag]
        contained = outermost([tag for tag in pool
                               if tag in set(subtags(value_at_return))])
        preferred = [tag for tag in contained
                     if tag in set(subtags(condition))]
        choice = preferred[0] if preferred else (contained[0] if contained else None)
        if choice is not None and choice != value_at_return:
            guard_value = {"initial": choice, "final": value_at_return}
            diverged = False

    if branch_index is None:
        diverged = False
    elif guard_value is None:
        # A value loaded or set in the return delay slot reaches both paths, so
        # any earlier divergence is invisible. Otherwise the skipped path (the
        # branch delay slot) and the guarded path must agree, or this leaf has
        # two return values and one `jr ra` cannot express it.
        jr_sets_return = (words[-1] != 0
                          and value_at_return != value_before_return)
        diverged = (not jr_sets_return
                    and value_after_branch != value_in_guarded)
    else:
        diverged = False
    return {"statements": statements, "return_value": value_at_return,
            "float_return": float_return, "guard_value": guard_value,
            "guarded_return": value_in_guarded,
            "skipped_return": value_after_branch,
            "condition": condition, "diverged": diverged}


def type_size(data, member):
    """Size of a member's type, or None when it cannot be read cheaply.

    `member` is a dictionary from type_layout.layout(), so the type sits under
    the "type" key in the hex-string shape produced by dwarf1.type_attributes().
    """
    kind = member.get("type", {})
    modifiers = kind.get("modifiers") or []
    if "pointer" in modifiers or "reference" in modifiers:
        return 4
    if "fundamental_type" in kind:
        return FUND_SIZES.get(kind["fundamental_type"])
    reference = kind.get("type_reference") or {}
    if reference.get("offset"):
        tag, _, target = record(data, int(reference["offset"], 16))
        if tag in (0x02, 0x13, 0x17):
            return target.get(0xB6)
    return None


def array_info(data, member):
    """(element size, element count, element record offset or None) for arrays.

    A pointer to an array is not an array member: its recorded type reference
    still points at the array record, which is what `mpScale` in
    classMODEL_BASE looks like.
    """
    kind = member.get("type", {})
    if kind.get("modifiers"):
        return None
    reference = kind.get("type_reference") or {}
    if reference.get("tag") != "0x1" or not reference.get("offset"):
        return None
    target = int(reference["offset"], 16)
    tag, cursor, values = record(data, target)
    if tag != 0x01:
        return None
    details = array_details(data, values)
    count = 1
    for dimension in details.get("dimensions", []):
        element_count = dimension.get("element_count")
        if element_count is None:
            return None
        count *= element_count
    element = details.get("element_type") or {}
    element_record = None
    if element.get("modifiers") or "0x63" in element or "0x83" in element:
        size = 4
    elif "fundamental_type" in element:
        size = FUND_SIZES.get(element["fundamental_type"])
    else:
        inner = element.get("type_reference") or {}
        if inner.get("offset"):
            element_record = int(inner["offset"], 16)
            inner_tag, _, inner_values = record(data, element_record)
            if inner_tag in (0x02, 0x13, 0x17):
                size = inner_values.get(0xB6)
            else:
                element_record = None
                size = None
        else:
            size = None
    return size, count, element_record


def array_element_size(data, member):
    """Byte size of an array member's element, or None if not an array."""
    info = array_info(data, member)
    return info[0] if info else None


def linear_source(delta):
    """(operand tag, scale, addend) when `delta` is `operand * scale + addend`.

    Retail materialises an array index with shifts and adds, and often with a
    multiply-by-constant split into `sll`/`subu` chains (`i*180` becomes
    `((i<<4)-i)<<2-((i<<4)-i)` then `<<2`). Folding the whole expression is
    what lets the array element be recognised as an index rather than an
    unexplained offset. A constant-only expression has `operand` None.
    """
    if not isinstance(delta, tuple):
        return None
    if delta[0] == "reg":
        return delta, 1, 0
    if delta[0] == "const":
        return None, 0, delta[1]
    if delta[0] != "bin":
        # A loaded member or any other computed operand is one element of the
        # index; only the arithmetic around it changes the scale.
        return delta, 1, 0
    op, left_tag, right_tag = delta[1], delta[2], delta[3]
    left = linear_source(left_tag)
    right = linear_source(right_tag)
    if left is None or right is None:
        return None
    if op == "<<":
        if left[0] is None or right[0] is not None or right[2] < 0 or right[2] > 31:
            return None
        return left[0], left[1] << right[2], left[2] << right[2]
    if op == "*":
        if left[0] is None and right[0] is not None:
            left, right = right, left
        if left[0] is None or right[0] is not None or right[2] < 0:
            return None
        return left[0], left[1] * right[2], left[2] * right[2]
    if op not in ("+", "-"):
        return None
    if left[0] is None and right[0] is not None:
        left, right = right, left
        op = "+"
    if left[0] is None:
        return None
    if right[0] is None:
        addend = left[2] + right[2] if op == "+" else left[2] - right[2]
        return left[0], left[1], addend
    if left[0] != right[0]:
        return None
    scale = left[1] + right[1] if op == "+" else left[1] - right[1]
    addend = left[2] + right[2] if op == "+" else left[2] - right[2]
    return left[0], scale, addend


def member_span_occupied(data, record_offset, displacement, depth=0):
    """True when a recorded member (or base subobject) covers `displacement`.

    A placeholder member can only be added where no recorded field already
    owns the bytes. Offsets inside an array or an embedded aggregate are
    occupied even when the member lookup cannot express the access.
    """
    if depth > 8:
        return False
    aggregate = layout(data, record_offset)
    for base in aggregate.get("base_classes", []):
        reference = base.get("type", {}).get("type_reference", {})
        base_offset = base.get("byte_offset", 0)
        if not reference.get("offset"):
            continue
        target = int(reference["offset"], 16)
        extent = record(data, target)[2].get(0xB6)
        if (extent is not None and base_offset <= displacement
                < base_offset + extent):
            if member_span_occupied(data, target, displacement - base_offset,
                                    depth + 1):
                return True
    for member in aggregate["direct_members"]:
        offset = member.get("byte_offset")
        if offset is None or offset > displacement:
            continue
        size = type_size(data, member)
        if size is None:
            array = array_info(data, member)
            if array is not None and array[0] and array[1]:
                size = array[0] * array[1]
        if size is None:
            size = 1
        if offset <= displacement < offset + size:
            return True
    return False


def preferred_member(data, members, chosen):
    """The member the type emitter keeps when several share an offset.

    emit_types.py sorts members by offset and size and drops any that overlap
    an earlier one, so the smallest member at an offset is the surviving
    spelling. Returning the dropped one would make the generated source refer
    to a field the header does not declare.
    """
    offset = chosen.get("byte_offset")
    same = [member for member in members
            if member.get("byte_offset") == offset]
    if len(same) < 2:
        return chosen

    def size(member):
        value = type_size(data, member)
        if value is not None:
            return value
        array = array_info(data, member)
        if array is not None and array[0] and array[1]:
            return array[0] * array[1]
        return 1

    return min(same, key=size)


def resolve_member(data, record_offset, displacement, expected_size=None,
                   depth=0, prefix=(), delta=None, render=None):
    """Return (access path, member record) for `displacement` in an aggregate.

    The path holds only member names, joined with '.' by the caller: base
    subobjects are not C++ accessors, because an inherited member is reached
    directly. The search order is a base subobject that contains the offset,
    an exact member of the wanted size, something that contains the offset
    (an array element, or a field of an embedded aggregate), and finally any
    exact member, so the caller can decide that the store width disagrees with
    the recorded member.

    `delta` is the value the object pointer was advanced by before this
    access. A shift by S is absorbed as an array index when the array's
    element size is 2**S, which is how `array[index].field` is reached; any
    other delta cannot be expressed and fails the lookup, because silently
    using offset zero would produce a wrong index.
    """
    if depth > 8:
        return None
    aggregate = layout(data, record_offset)
    members = aggregate["direct_members"]

    for base in aggregate.get("base_classes", []):
        reference = base.get("type", {}).get("type_reference", {})
        base_offset = base.get("byte_offset", 0)
        if not reference.get("offset"):
            continue
        target = int(reference["offset"], 16)
        extent = record(data, target)[2].get(0xB6)
        if extent is None or not base_offset <= displacement < base_offset + extent:
            continue
        nested = resolve_member(data, target, displacement - base_offset,
                                expected_size, depth + 1, prefix,
                                delta=delta, render=render)
        if nested:
            return nested

    matches = [member for member in members
               if member.get("byte_offset") == displacement]
    if expected_size is not None:
        for member in matches:
            if type_size(data, member) == expected_size:
                if delta is not None:
                    return None
                member = preferred_member(data, members, member)
                return [*prefix, member["name"]], member

    # Only look inside something when no plain member sits at this offset: a
    # scalar found by offset but not by size is what an anonymous union alias
    # looks like, and the caller reproduces that with a typed store instead.
    if not any(array_info(data, member) is None for member in matches):
        descended = descend(data, members, displacement, expected_size,
                            depth, prefix, delta, render)
        if descended:
            return descended

    if matches:
        if delta is not None:
            return None
        # Prefer a scalar member over a byte array starting at the same
        # offset: the emitter keeps the scalar union arm and drops the array
        # (`mTask_rno0` survives, `mTask_rno[4]` does not), and the address is
        # identical either way.
        scalar = next((candidate for candidate in matches
                       if array_info(data, candidate) is None
                       and type_size(data, candidate) == 1), None)
        chosen = scalar or matches[0]
        chosen = preferred_member(data, members, chosen)
        return [*prefix, chosen["name"]], chosen
    return None


def descend(data, members, displacement, expected_size, depth, prefix,
            delta=None, render=None):
    """Search members that contain `displacement`, closest offset first."""
    for member in sorted(members, key=lambda item: item.get("byte_offset") or -1,
                         reverse=True):
        offset = member.get("byte_offset")
        if offset is None or offset > displacement:
            continue
        relative = displacement - offset
        array = array_info(data, member)
        if array is not None:
            element_size, count, element_record = array
            if (element_size == 1 and expected_size is not None
                    and expected_size > 1 and relative == 0):
                # A byte array accessed at its start with a wider store: the
                # header keeps the scalar union arms and drops the array when
                # they overlap (`mTask_rno0..3` survives, `mTask_rno[4]` does
                # not), so spell the access through the scalar. The typed cast
                # the caller applies still makes it one word at the same
                # address.
                scalar = next((candidate for candidate in members
                               if candidate.get("byte_offset") == displacement
                               and type_size(data, candidate) == 1), None)
                if scalar is not None:
                    return [*prefix, scalar["name"]], scalar
            if not element_size or not count or relative >= element_size * count:
                continue
            index, inner = divmod(relative, element_size)
            if delta is None:
                label = f"{member['name']}[{index}]"
            else:
                if render is None:
                    return None
                linear = linear_source(delta)
                if (linear is None or linear[0] is None
                        or linear[1] != element_size
                        or linear[2] % element_size):
                    # Either the delta is not a whole number of elements, or
                    # the elements are smaller and reproducing the access would
                    # need a typed cast - which makes CodeWarrior emit the
                    # `addu` with the base as the first operand, the opposite
                    # of what retail does. Report instead of guessing.
                    return None
                expression, error = render(linear[0])
                if error:
                    return None
                index += linear[2] // element_size
                if index:
                    expression = f"{expression}+{index}"
                label = f"{member['name']}[{expression}]"
            if inner == 0 and (element_size == expected_size
                               or element_record is None):
                return [*prefix, label], member
            if element_record is not None:
                # The index has absorbed the delta, so the field inside the
                # element is resolved normally.
                nested = resolve_member(data, element_record, inner,
                                        expected_size, depth + 1,
                                        [*prefix, label])
                if nested:
                    return nested
            continue
        reference = member.get("type", {}).get("type_reference") or {}
        if (reference.get("offset")
                and reference.get("tag") in ("0x2", "0x13", "0x17")):
            nested = resolve_member(data, int(reference["offset"], 16),
                                    relative, expected_size, depth + 1,
                                    [*prefix, member["name"]],
                                    delta=delta, render=render)
            if nested:
                return nested
    return None


def needs_width_cast(data, member, width):
    """True when a `width`-byte access does not match the recorded member.

    Retail reads a byte at `CMS_MOVIE_STREAM` offset 10 although the only
    member there is an `unsigned short`, and stores a halfword into a byte
    array - the same aliasing as the word-store cases, seen on the load side.
    The address is a base plus a constant, so `*(unsigned char *)&member`
    still folds into one `lbu` at the same displacement.
    """
    element = array_element_size(data, member)
    if element is not None:
        return element != width
    size = type_size(data, member)
    return size is not None and size != width


def member_access(data, receiver, path, member, width):
    """C++ expression for the member, including an array subscript if needed."""
    access = f"{receiver}{'.'.join(path)}"
    if array_info(data, member) is not None and "[" not in path[-1]:
        access += "[0]"
    return access, None


def parameter_name(class_name, register, params):
    """C++ name for the value held in `register` at function entry."""
    if class_name and register == A0:
        return "this"
    index = parameter_index(class_name, register, params)
    if index is None or index >= len(params):
        return None
    return f"p{index}"


# Integer arguments continue past a3 into t0-t3 on this ABI.
INTEGER_ARGUMENTS = [A0, A1, A2, A3, 8, 9, 10, 11]


def is_float_parameter(declared):
    return declared.rstrip("*&") in ("float", "double")


def root_context(class_name, params, root, object_class, receiver, records):
    """(class, receiver) of the object a register holds, or (None, None).

    `a0` is the object itself - `this` under the method's own class, or the
    first pointer argument of a free function - and `a1`..`a3` are pointer
    parameters whose pointee class decides which DWARF record the offsets
    resolve against. A register holding something that is not a class pointer
    has no context, and the caller reports it instead of guessing.
    """
    if root == A0:
        return object_class, receiver
    index = parameter_index(class_name, root, params)
    if index is None or index >= len(params):
        return None, None
    declared = params[index]
    if not declared.endswith("*"):
        return None, None
    pointee = declared[:-1]
    if pointee not in records:
        return None, None
    return pointee, f"p{index}->"


def parameter_index(class_name, register, params=None):
    """Declared parameter index for a register, or None if it is not one.

    For a method `a0` holds `this`, which is not a declared parameter. Integer
    arguments continue past `a3` into `t0`-`t3` on this ABI, and float/double
    parameters travel in `f12`-`f14` without consuming an integer register, so
    with `params` the register maps to its position among the *integer*
    parameters rather than to a fixed offset.
    """
    if register not in INTEGER_ARGUMENTS:
        return None
    position = INTEGER_ARGUMENTS.index(register)
    if class_name:
        if register == A0:
            return None
        position -= 1
    if params is None:
        return position if position >= 0 else None
    integer = [index for index, declared in enumerate(params)
               if not is_float_parameter(declared)]
    if 0 <= position < len(integer):
        return integer[position]
    return None


def is_aggregate_member(member):
    """True when the member's type is a struct/union/class, not a scalar."""
    kind = member.get("type", {})
    if kind.get("modifiers"):
        return False
    reference = kind.get("type_reference") or {}
    return reference.get("tag") in ("0x2", "0x13", "0x17")


def covering_array(data, record_offset, offset, depth=0):
    """(member, absolute start) of an array containing `offset`, or None."""
    if depth > 8:
        return None
    aggregate = layout(data, record_offset)
    for candidate in aggregate["direct_members"]:
        start = candidate.get("byte_offset") or 0
        array = array_info(data, candidate)
        if (array and array[0] and array[1]
                and start <= offset < start + array[0] * array[1]):
            return candidate, start
    for base in aggregate.get("base_classes", []):
        reference = base.get("type", {}).get("type_reference", {})
        base_offset = base.get("byte_offset", 0)
        if not reference.get("offset"):
            continue
        target = int(reference["offset"], 16)
        extent = record(data, target)[2].get(0xB6)
        if extent is None or not base_offset <= offset < base_offset + extent:
            continue
        nested = covering_array(data, target, offset - base_offset,
                                depth + 1)
        if nested is not None:
            member, start = nested
            return member, start + base_offset
    return None


def array_element_pointee(data, member):
    """Spelling of an array member's element pointer type, or None."""
    kind = member.get("type", {})
    if kind.get("modifiers"):
        return None
    reference = kind.get("type_reference") or {}
    if reference.get("tag") != "0x1" or not reference.get("offset"):
        return None
    try:
        _, _, values = record(data, int(reference["offset"], 16))
        details = array_details(data, values)
    except (ValueError, KeyError, IndexError, TypeError, struct.error):
        return None
    element = details.get("element_type") or {}
    if "pointer" not in (element.get("modifiers") or []):
        return None
    if "fundamental_type" in element:
        return element["fundamental_type"]
    target = element.get("type_reference") or {}
    if target.get("name"):
        return target["name"]
    if target.get("tag") in ("0x2", "0x13", "0x17") and target.get("offset"):
        return f"_dwarf_anon_{int(target['offset'], 16):x}"
    return None


def array_element_name(data, member):
    """Spelling of an array member's element aggregate, or None."""
    if member is None:
        return None
    kind = member.get("type", {})
    if kind.get("modifiers"):
        return None
    reference = kind.get("type_reference") or {}
    if reference.get("tag") != "0x1" or not reference.get("offset"):
        return None
    try:
        _, _, values = record(data, int(reference["offset"], 16))
        details = array_details(data, values)
    except (ValueError, KeyError, IndexError, TypeError, struct.error):
        return None
    element = details.get("element_type") or {}
    target = element.get("type_reference") or {}
    if target.get("name"):
        return target["name"]
    if target.get("tag") in ("0x2", "0x13", "0x17") and target.get("offset"):
        return f"_dwarf_anon_{int(target['offset'], 16):x}"
    return None


def is_pointer_member(member):
    modifiers = member.get("type", {}).get("modifiers") or []
    return "pointer" in modifiers or "reference" in modifiers


def member_pointee(member):
    """Spelling of what a pointer member points at, or None.

    Only a named type, or an unnamed aggregate the emitter declares as
    `_dwarf_anon_<offset>`, can be spelled. A pointer to an array has no such
    name, so it returns None and the caller falls back to the word store.
    """
    kind = member.get("type", {})
    if not is_pointer_member(member):
        return None
    if "fundamental_type" in kind:
        return kind["fundamental_type"]
    reference = kind.get("type_reference") or {}
    if reference.get("name"):
        return reference["name"]
    if (reference.get("tag") in ("0x2", "0x13", "0x17")
            and reference.get("offset")):
        return f"_dwarf_anon_{int(reference['offset'], 16):x}"
    return None


def value_holds_pointer(value_tag, params, class_name):
    """True when the parsed value is a pointer (including `this`)."""
    if value_tag[0] != "reg":
        return False
    if class_name and value_tag[1] == A0:
        return True
    index = parameter_index(class_name, value_tag[1], params)
    if index is None or index >= len(params):
        return False
    return params[index].endswith(("*", "&"))


def pointer_operand(value_tag, params, class_name):
    """True when a value expression computes with a pointer operand.

    Retail adds a byte count to a stored pointer as a raw word, and adds an
    `int` to a pointer without scaling it, which is what casting the pointer to
    `unsigned int` reproduces.
    """
    if value_tag[0] == "reg":
        return value_holds_pointer(value_tag, params, class_name)
    if value_tag[0] == "bin":
        return (pointer_operand(value_tag[2], params, class_name)
                or pointer_operand(value_tag[3], params, class_name))
    return False


def pointer_store(member, access, value_tag, expression, width,
                  value_pointer, source_pointee):
    """Statement for one store into a pointer member, or (None, reason).

    Zero is a null pointer constant and needs nothing. A pointer value needs a
    conversion when its pointee differs. An integer value cannot be converted
    at all when the pointee type has no name the header can spell, so it is
    written as a word through a cast instead, which is what an anonymous union
    alias of the pointer looks like from the outside and folds into the same
    single `sw`.
    """
    if value_tag[0] == "zero" or (value_tag[0] == "const" and value_tag[1] == 0):
        return f"{access} = {expression};", None
    if not value_pointer:
        if width != 4:
            return None, f"{width}-byte store into a pointer member"
        pointee = member_pointee(member)
        if pointee:
            # Prefer a direct assignment with a cast: the alternative
            # `*(unsigned int*)&member` spelling makes CodeWarrior compute the
            # address as `base + index`, while retail computes
            # `index + base`, which only a direct member assignment produces.
            return f"{access} = ({pointee}*){expression};", None
        return f"*(unsigned int*)&{access} = {expression};", None
    pointee = member_pointee(member)
    if not pointee:
        return None, "pointer member with an unnamed pointee"
    if source_pointee == pointee:
        return f"{access} = {expression};", None
    return f"{access} = ({pointee}*){expression};", None


WIDTH_TYPES = {1: "unsigned char", 2: "unsigned short", 4: "unsigned int",
               8: "unsigned long"}
FUNDAMENTAL_BY_WIDTH = {1: "unsigned char", 2: "unsigned short",
                        4: "unsigned integer", 8: "unsigned long"}
NARROW_INTEGERS = {"char", "signed char", "unsigned char", "short",
                   "signed short", "unsigned short"}


def unsigned_narrow(data, member):
    """True for a one- or two-byte unsigned member read as a value.

    CodeWarrior at -O1 and above replaces a zero-extending load with a signed
    one whenever the result is stored back to the same narrow field, because
    only the low byte survives. When the value is used in arithmetic, or
    returned as an int, retail's `lbu`/`lhu` shows the unsigned load, and
    `(unsigned int)` on the access is what forces this build to produce it.
    """
    kind = member.get("type", {})
    if kind.get("modifiers"):
        return False
    return kind.get("fundamental_type") in ("unsigned char", "unsigned short")


def float_parameter_index(register, params):
    """Declared parameter index for a floating-point register, or None.

    `f12` is the first floating-point argument, `f13` the second, and so on;
    the index is that position among the declared float and double parameters,
    which is what the emitted source names `pN`.
    """
    floats = [index for index, declared in enumerate(params)
              if declared.rstrip("*&") in ("float", "double")]
    position = register - 12
    if 0 <= position < len(floats):
        return floats[position]
    return None


def linear_form(tag):
    """(term, coefficient) when `tag` is an affine expression in one term.

    Recovers `a*v + c` from the instruction-derived tag tree, so a scaled index
    such as `((p0 << 4) + p0) << 4` can be divided by an element size. Returns
    (None, constant) for a pure constant, or None when the tag is not affine or
    mixes two different terms.
    """
    if tag[0] == "const":
        return (None, tag[1])
    if tag[0] in ("reg", "member", "fmember"):
        return (tag, 1)
    if tag[0] == "bin" and tag[1] in ("+", "-"):
        left = linear_form(tag[2])
        right = linear_form(tag[3])
        if left is None or right is None or left[1] is None or right[1] is None:
            return None
        if left[0] is not None and right[0] is not None and left[0] != right[0]:
            return None
        sign = 1 if tag[1] == "+" else -1
        return (left[0] or right[0], left[1] + sign * right[1])
    if tag[0] == "bin" and tag[1] == "<<":
        inner = linear_form(tag[2])
        if inner is None or inner[1] is None or tag[3][0] != "const":
            return None
        return (inner[0], inner[1] << tag[3][1])
    if tag[0] == "bin" and tag[1] == "*":
        left, right = linear_form(tag[2]), linear_form(tag[3])
        if left and right and left[1] is not None and right[1] is not None:
            if left[0] is None:
                return (right[0], left[1] * right[1])
            if right[0] is None:
                return (left[0], left[1] * right[1])
        return None
    return None


def scaled_index(tag, element_size):
    """The element index when `tag` is `index * element_size`, or None.

    CodeWarrior strength-reduces the scaling, so `p0 * 272` appears as
    `((p0 << 4) + p0) << 4`; dividing the recovered affine form by the element
    size recovers `p0` and lets the access be written `member[p0].field`.
    """
    if not element_size:
        return None
    form = linear_form(tag)
    if form is None or form[1] is None or form[1] % element_size:
        return None
    factor = form[1] // element_size
    term = form[0]
    if term is None:
        return ("const", factor)
    if factor == 1:
        return term
    return ("bin", "*", term, ("const", factor))


def pointer_member_index(data, records_by_name, base_tag, object_class):
    """(member path, index tag, element record) for `ptr_member[index]`, or None.

    `base_tag` is the computed base `member + delta`; `member` must be a
    pointer member of the object and `delta` the pointer advanced by whole
    elements of what it points at.
    """
    if base_tag[0] != "bin" or base_tag[1] != "+":
        return None
    if object_class not in records_by_name:
        return None
    for member_side, index_side in ((2, 3), (3, 2)):
        member_tag = base_tag[member_side]
        if member_tag[0] != "member" or member_tag[3] != A0:
            continue
        resolved = resolve_member(data, records_by_name[object_class],
                                  member_tag[1], member_tag[2])
        if not resolved or not is_pointer_member(resolved[1]):
            continue
        pointee = member_pointee(resolved[1])
        if pointee not in records_by_name:
            continue
        element = record(data, records_by_name[pointee])[2].get(0xB6)
        index = scaled_index(base_tag[index_side], element)
        if index is None:
            continue
        return (resolved[0], index, records_by_name[pointee], pointee)
    return None


def value_expression(data, value, class_name, params, receiver, records,
                     object_class, promote=False, integer_view=False,
                     aliases=None):
    """C++ expression for a parsed value tag, or an error string.

    `promote` forces the zero-extending load for a narrow unsigned member;
    `integer_view` reads pointer values as raw words, which is what retail
    does when it adds a byte count to a stored pointer or to `this`.
    `aliases` maps a value tag to the text of a local that holds it, so a
    guarded update can be written against the local.
    """
    if aliases and value in aliases:
        return aliases[value], None
    kind = value[0]
    if kind == "local":
        return value[1], None
    if kind == "addr":
        # A named symbol form is used only when retail materialises the
        # address as a base register; folded displacements keep the literal.
        if value[1] in CURRENT_SYMBOLS:
            return f"_data_{value[1]:x}", None
        return f"0x{value[1]:X}", None
    if kind == "postinc":
        base, error = value_expression(data, value[1], class_name, params,
                                       receiver, records, object_class)
        if error:
            return None, error
        return f"{base}++", None
    if kind == "raw":
        if value[1] == 0 and value[3][0] == "postinc":
            base, error = value_expression(data, value[3], class_name, params,
                                           receiver, records, object_class)
            if error:
                return None, error
            return f"*{base}", None
        base, error = value_expression(data, value[3], class_name, params,
                                       receiver, records, object_class,
                                       integer_view=True)
        if error:
            return None, error
        return (f"*({WIDTH_TYPES[value[2]]}*)((char *){base} + "
                f"{value[1]})", None)
    if kind == "fraw":
        base, error = value_expression(data, value[3], class_name, params,
                                       receiver, records, object_class,
                                       integer_view=True)
        if error:
            return None, error
        return f"*(float*)((char *){base} + {value[1]})", None
    if kind == "fmember":
        value = ("member", *value[1:])
        kind = "member"
    if kind == "freg":
        index = float_parameter_index(value[1], params)
        if index is None:
            return None, f"f{value[1]} has no floating-point parameter"
        return f"p{index}", None
    if kind == "zero":
        return "0", None
    if kind == "const":
        return str(value[1]), None
    if kind == "reg":
        name = parameter_name(class_name, value[1], params)
        if name is None:
            return None, f"register {value[1]} has no parameter"
        if integer_view:
            if class_name and value[1] == A0:
                pointer = True               # `this`
            else:
                index = parameter_index(class_name, value[1], params)
                pointer = (index is not None and index < len(params)
                           and params[index].endswith(("*", "&")))
            if pointer:
                return f"(unsigned int){name}", None
        return name, None
    if kind == "member":
        offset, width = value[1], value[2]
        root = value[3] if len(value) > 3 else A0
        delta = value[4] if len(value) > 4 else None

        def render(tag):
            return value_expression(data, tag, class_name, params, receiver,
                                    records, object_class)

        if delta is not None and delta[0] == "const":
            offset += delta[1]
            delta = None
        access_class, access_receiver = root_context(
            class_name, params, root, object_class, receiver, records)
        if access_class is None:
            return None, f"register {root} does not hold a class pointer"
        resolved = resolve_member(data, records[access_class], offset, width,
                                  delta=delta, render=render)
        if not resolved:
            return None, f"no member at offset {offset} in {access_class}"
        path, member = resolved
        if delta is not None and not any("[" in part for part in path):
            return None, "advanced base is not an indexed member"
        access, error = member_access(data, access_receiver, path, member,
                                      width)
        if error:
            return None, error
        if (needs_width_cast(data, member, width)
                and not is_pointer_member(member)):
            return f"*({width_cast_spelling(width, offset)}*)&{access}", None
        if integer_view and (is_pointer_member(member)
                             or array_element_pointee(data, member) is not None):
            return f"*(unsigned int*)&{access}", None
        if promote and unsigned_narrow(data, member):
            return f"(unsigned int)({access})", None
        return access, None
    if kind == "bin":
        left, error = value_expression(data, value[2], class_name, params,
                                       receiver, records, object_class,
                                       promote=promote,
                                       integer_view=integer_view,
                                       aliases=aliases)
        if error:
            return None, error
        right, error = value_expression(data, value[3], class_name, params,
                                        receiver, records, object_class,
                                        promote=promote,
                                        integer_view=integer_view,
                                        aliases=aliases)
        if error:
            return None, error
        if (value[1] == "+"
                and isinstance(value[2], tuple) and value[2][0] == "reg"
                and value[2][1] == A0
                and isinstance(value[3], tuple) and value[3][0] == "bin"
                and value[3][1] == "+" and value[3][3][0] == "const"):
            # `this + (index + K)` schedules as addiu then addu; retail builds
            # `(this + index) + K`, so regroup without changing the value.
            inner, inner_error = value_expression(
                data, value[3][2], class_name, params, receiver, records,
                object_class, promote=promote, integer_view=integer_view,
                aliases=aliases)
            if not inner_error:
                constant = value[3][3][1]
                return f"(({left} + {inner}) + {constant})", None
        if value[1] in ("+", "-", "<<"):
            # A strength-reduced multiply such as `i*100` appears as a chain
            # of shifts and adds. Writing the product back is what retail did;
            # pure powers of two keep their shift spelling.
            linear = linear_source(value)
            if (linear is not None and linear[0] is not None
                    and linear[1] > 1 and linear[2] == 0
                    and (linear[1] & (linear[1] - 1))):
                term, term_error = value_expression(
                    data, linear[0], class_name, params, receiver, records,
                    object_class, promote=promote, integer_view=integer_view,
                    aliases=aliases)
                if not term_error:
                    return f"({term} * {linear[1]})", None
        if (value[1] in ("<", "<=", ">", ">=")
                and value[3][0] == "const"
                and any((word >> 26) == 0x0B for word in CURRENT_WORDS)):
            # Retail used `sltiu` for this immediate comparison, so the left
            # operand was unsigned in the original source. Promotion of a
            # narrow unsigned member to int would otherwise emit `slti`.
            left = f"(unsigned int){left}"
        return f"({left} {value[1]} {right})", None
    return None, f"unsupported value {value}"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("signatures", type=Path)
    parser.add_argument("manifest", type=Path)
    parser.add_argument("--src-dir", type=Path, default=Path("decomp/src"))
    parser.add_argument("--header", type=Path,
                        default=Path("decomp/src/include/recovered_types.h"))
    parser.add_argument("--methods", type=Path,
                        default=Path("decomp/config/recovered-methods.json"))
    parser.add_argument("--roots", type=Path,
                        default=Path("decomp/config/recovered-roots.json"),
                        help="JSON array of every class the emitted header "
                             "must define; this run appends to it")
    parser.add_argument("--members", type=Path,
                        default=Path("decomp/config/recovered-members.json"),
                        help="JSON object of placeholder member arrays to add "
                             "to recovered class definitions")
    parser.add_argument("--report", type=Path,
                        default=Path("decomp/build/derive-stores.json"))
    parser.add_argument("--removed", type=Path,
                        default=Path("decomp/build/removed-store-entries.json"),
                        help="entries a reset removed, used to detect losses")
    parser.add_argument("--compiler", type=Path,
                        default=Path("decomp/build/toolchains/3.0-011126/"
                                     "mwccps2.exe"),
                        help="compiler to record in the manifest variants")
    parser.add_argument("--linker", type=Path,
                        default=Path("decomp/build/toolchains/ps2dev/ee/bin/"
                                     "mips64r5900el-ps2-elf-ld.bfd.exe"),
                        help="linker to record in the manifest variants")
    parser.add_argument("--pad-alignment", action="store_true",
                        help="add a labelled asm(\"nop\") pad to unverified "
                             "functions whose retail body is padded before "
                             "the shared return")
    args = parser.parse_args()

    exact = set()
    ledger = Path("decomp/build/retail-functions.results.json")
    if ledger.exists():
        try:
            state = json.loads(ledger.read_text(encoding="utf-8"))
            exact = {entry["id"] for entry in state.get("functions", [])
                     if (entry.get("best") or {}).get("match")}
        except (ValueError, KeyError, TypeError):
            exact = set()
    pad_alignment = args.pad_alignment

    def tool_path(path):
        """The manifest stores tool paths relative to decomp/tools."""
        return Path(os.path.relpath(path.resolve(),
                                    Path("decomp/tools").resolve())).as_posix()

    compiler = tool_path(args.compiler)
    linker = tool_path(args.linker)

    elf = Elf(args.elf)
    reference = inventory(elf)
    functions = {int(item["address"], 16): item for item in reference["functions"]}
    data = elf.section_data(elf.sections[elf.names.index(".debug")])
    payload = json.loads(args.signatures.read_text(encoding="utf-8"))
    if isinstance(payload, dict):
        if payload.get("sha256") not in (None, elf.sha256):
            raise ValueError("signature report SHA-256 differs from the executable")
        rows = payload.get("signatures", [])
    else:
        rows = payload

    manifest = json.loads(args.manifest.read_text(encoding="utf-8"))
    configured = {int(entry["address"], 0) for entry in manifest["functions"]}

    # The emitted header has to define every class these functions touch: the
    # class named by a method's linkage name, the pointee of a free function's
    # first parameter, and the pointee of any other pointer parameter a load or
    # store is based on.
    wanted = set()
    for row in rows:
        try:
            class_name, params, _, _ = demangle(row["linkage"])
        except DemangleError:
            continue
        if class_name:
            wanted.add(class_name)
        for declared in params:
            if declared.endswith("*"):
                wanted.add(declared[:-1])
    records_by_name = find_by_name(elf, data, wanted)

    def member_pointees(offset, depth=0):
        """Names every class a pointer member of this aggregate points at."""
        names = set()
        if depth > 4:
            return names
        try:
            aggregate = layout(data, offset)
        except (ValueError, KeyError, IndexError, TypeError):
            return names
        for member in aggregate["direct_members"]:
            pointee = member_pointee(member)
            if pointee:
                names.add(pointee)
        for base in aggregate.get("base_classes", []):
            reference = base.get("type", {}).get("type_reference", {})
            if reference.get("offset"):
                names |= member_pointees(int(reference["offset"], 16), depth + 1)
        return names

    # An indexed access such as `mpRigid[p0].field` resolves its element against
    # the pointee of a pointer member, so those types are needed too. Two rounds
    # cover a table of tables without walking the whole debug section.
    for _ in range(2):
        extra = set()
        for offset in records_by_name.values():
            extra |= member_pointees(offset)
        extra -= set(records_by_name)
        if not extra:
            break
        records_by_name.update(find_by_name(elf, data, extra))

    methods = (json.loads(args.methods.read_text(encoding="utf-8"))
               if args.methods.exists() else {})
    # Declarations for handwritten sources that include the emitted header.
    # reset_stores never deletes this file, so a hand method survives a reset.
    hand_methods = Path("decomp/config/hand-methods.json")
    if hand_methods.exists():
        for class_name, signatures in json.loads(
                hand_methods.read_text(encoding="utf-8")).items():
            bucket = methods.setdefault(class_name, [])
            for signature in signatures:
                if signature not in bucket:
                    bucket.append(signature)
    # The header is shared by every recovered function that includes it, so
    # the root set has to accumulate across runs instead of starting empty.
    roots = set(json.loads(args.roots.read_text(encoding="utf-8"))
                if args.roots.exists() else [])
    placeholders = (json.loads(args.members.read_text(encoding="utf-8"))
                    if args.members.exists() else {})
    entries = []
    skipped = []
    used_paths = set()

    for row in rows:
        address = int(row["address"], 0)
        if address in configured:
            skipped.append({"address": row["address"],
                            "reason": "already in manifest"})
            continue
        words = [int(word, 16) for word in row["words"]]
        base_first = pointer_add_first(words)
        CURRENT_WORDS[:] = words
        function = functions[address]
        try:
            info = subprogram(data, int(function["subprogram_offsets"][0], 16),
                              codewarrior=True)
            class_name, params, name, refs = demangle(info["linkage_name"])
        except DemangleError as error:
            skipped.append({"address": row["address"], "reason": str(error)})
            continue
        try:
            return_type = return_spelling(info["return_type"])
        except DemangleError:
            # No return type in the debug data. That is only a problem if the
            # body actually returns a value; a body that never sets v0 or f0 is
            # a void function and can be written as one.
            return_type = None

        # Only a register that really holds a class pointer at entry can be
        # advanced into a base. A method's `this` is in a0; a free function's
        # object is its first argument when that is a class pointer; and any
        # declared pointer parameter is a base too. Integer arguments map to
        # a0-a3 then t0-t3, skipping the floats that travel in f12-f14, so a
        # signature like `(classOM*, float, float, float, short, short, short)`
        # still places the shorts in a2, a3 and t0. Integer arguments must stay
        # operands, otherwise `sll v1,a1,2; addu v1,v1,a0` is misread as an
        # object-relative access instead of `this + index*4`.
        bases = set()
        raw_registers = set()
        if class_name is not None:
            bases.add(A0)
        arguments = ([A1, A2, A3, 8, 9, 10, 11] if class_name
                     else [A0, A1, A2, A3, 8, 9, 10, 11])
        position = 0
        for declared in params:
            if is_float_parameter(declared):
                continue
            if position >= len(arguments):
                break
            register = arguments[position]
            position += 1
            if not declared.endswith("*"):
                continue
            if declared[:-1] in records_by_name:
                bases.add(register)
            else:
                raw_registers.add(register)
        parsed = parse_stores(words, bases, raw_registers)
        if parsed is None:
            skipped.append({"address": row["address"],
                            "reason": "not a store-only leaf"})
            continue
        statements = merge_post_increments(parsed["statements"])
        all_addrs = set()
        collect_addrs(parsed, all_addrs)
        symbol_addrs = {address for address in all_addrs
                        if address_is_base(words, address)}
        CURRENT_SYMBOLS.clear()
        CURRENT_SYMBOLS.update(symbol_addrs)
        if return_type is None:
            returns_value = (parsed["return_value"] is not None
                             or parsed.get("float_return") is not None
                             or parsed.get("arm_returns") is not None
                             or parsed.get("diverged"))
            if (returns_value and parsed.get("float_return") is None
                    and parsed.get("arm_returns") is None
                    and not parsed.get("diverged")
                    and parsed.get("return_value") is not None):
                # The debug data omitted the return type, but the body returns
                # a word in v0. The linker comparison proves the emitted body;
                # int is the minimal C++ spelling for that ABI value.
                return_type = "int"
            elif returns_value:
                skipped.append({
                    "address": row["address"],
                    "reason": ("no recorded return type but the body returns a "
                               "value"),
                })
                continue
            else:
                return_type = "void"

        if return_type == "int":
            # A word return through a pointer member is a pointer in the
            # original source; the pointee type gives a compilable spelling.
            tag = parsed.get("return_value")
            inference_class = class_name
            if (not inference_class and params and params[0].endswith("*")
                    and params[0][:-1] in records_by_name):
                inference_class = params[0][:-1]
            if (tag is not None and tag[0] in ("member", "fmember")
                    and inference_class in records_by_name):
                root = tag[3] if len(tag) > 3 else A0
                delta = tag[4] if len(tag) > 4 else None
                render = lambda item: value_expression(
                    data, item, class_name, params, receiver, records_by_name,
                    inference_class)
                resolved = resolve_member(
                    data, records_by_name[inference_class], tag[1], tag[2],
                    delta=delta, render=render)
                if resolved:
                    member = resolved[1]
                    pointee = (member_pointee(member)
                               if is_pointer_member(member)
                               else array_element_pointee(data, member))
                    if pointee:
                        return_type = f"{pointee}*"
                        if pointee in records_by_name:
                            roots.add(pointee)

        # A method stores through `this` in a0, so its object class is the one
        # in the linkage name. A free function stores through its first
        # argument; when that pointee is not a class the function still has a
        # body, but every access is a raw byte access through the parameter.
        if class_name is None:
            if (params and params[0].endswith("*")
                    and params[0][:-1] in records_by_name):
                object_class = params[0][:-1]
                receiver = "p0->"
            else:
                # No class pointer at all: an integer-only function, or one
                # whose parameter pointees are not classes. Every access is
                # then either a raw byte access or a plain value computation.
                object_class = None
                receiver = ""
        else:
            object_class = class_name
            receiver = ""
        if object_class is not None and object_class not in records_by_name:
            skipped.append({"address": row["address"],
                            "reason": f"class {object_class} is unavailable"})
            continue
        if (parsed["return_value"] is not None
                or parsed.get("float_return") is not None) and return_type == "void":
            skipped.append({"address": row["address"],
                            "reason": "return register set in a void function"})
            continue
        if parsed.get("diverged") and (
                parsed.get("guarded_return") is None
                or parsed.get("skipped_return") is None):
            skipped.append({
                "address": row["address"],
                "reason": "the two paths through the branch return different values",
            })
            continue

        body = []
        failure = None
        needed_placeholders = {}
        used_classes = {object_class} if object_class else set()
        return_tag_value = parsed.get("return_value")
        condition_tags = set(subtags(parsed.get("condition")))
        return_hoist = None
        if (return_tag_value is not None and return_tag_value[0] == "member"
                and len(return_tag_value) > 4 and return_tag_value[4] is not None
                and return_tag_value in condition_tags
                and any(statement.get("base_tag") == return_tag_value
                        for statement in statements)):
            expression, error = value_expression(
                data, return_tag_value, class_name, params, receiver,
                records_by_name, object_class)
            if not error:
                # The guard, the store and the return all re-read the same
                # indexed pointer member. Retail loads it once into a register
                # and reuses it, so hoist it into a local.
                return_hoist = expression

        def render_value(tag):
            return value_expression(data, tag, class_name, params, receiver,
                                    records_by_name, object_class)

        used_locals = set()

        def fresh_local(path):
            """A readable and unique local name for a hoisted base pointer."""
            base = str(path[-1]).split("[")[0] if path else "base"
            if base.startswith("mp"):
                base = "p" + base[2:]
            elif base.startswith("m"):
                base = "p" + base[1:]
            else:
                base = "p" + base
            base = "".join(character if character.isalnum() or character == "_"
                           else "_" for character in base)
            if not base or base[0].isdigit():
                base = "p" + base
            candidate = base
            suffix = 2
            while candidate in used_locals:
                candidate = f"{base}{suffix}"
                suffix += 1
            used_locals.add(candidate)
            return candidate

        def base_identity(statement):
            """A hashable description of a pointer base worth hoisting."""
            base_tag = statement.get("base_tag")
            if base_tag is None:
                return None
            if base_tag[0] == "bin":
                computed = pointer_member_index(
                    data, records_by_name, base_tag, object_class)
                if computed is None:
                    return None
                pointer_path, index_tag, _, element_name = computed
                member_tag = next(
                    (side for side in (base_tag[2], base_tag[3])
                     if side[0] == "member" and side[3] == A0), None)
                return ("indexed", tuple(pointer_path), index_tag,
                        element_name, member_tag)
            if base_tag[0] == "member":
                return ("member", tuple(base_tag))
            return None

        # A local pointer keeps retail's order: the index and the pointer add
        # are computed once, then the guard tests the member and the body is
        # written through the local. Without the local the compiler hoists the
        # guard above the index, and a repeated member load is not shared.
        statement_idents = [base_identity(statement) for statement in statements]
        base_counts = {}
        for ident in statement_idents:
            if ident is not None:
                base_counts[ident] = base_counts.get(ident, 0) + 1
        hoists = {}
        condition_tags = set(subtags(parsed.get("condition")))
        for ident, count in base_counts.items():
            if ident[0] == "indexed":
                _, pointer_path, index_tag, element_name, member_tag = ident
                # A single unguarded store keeps retail's original register
                # allocation unless the words show a0 first in the index add,
                # which is what a hoisted local produces.
                if (count < 2 and member_tag not in condition_tags
                        and base_first is not True):
                    continue
                index_text, error = render_value(index_tag)
                if error:
                    continue
                local = fresh_local(pointer_path)
                pointer_text = f"{receiver}{'.'.join(pointer_path)}"
                hoists[ident] = {
                    "local": local, "kind": "indexed",
                    "decl": (f"{element_name}* {local} = "
                             f"&{pointer_text}[{index_text}];")}
            else:
                # A plain loaded pointer is only worth hoisting when retail
                # shares the load and the pointee has no recovered class to
                # address through (the raw byte-store case).
                if count < 2:
                    continue
                base_tag = ident[1]
                if object_class not in records_by_name:
                    continue
                source = resolve_member(data, records_by_name[object_class],
                                        base_tag[1], base_tag[2])
                pointee = member_pointee(source[1]) if source else None
                if pointee is None or pointee in records_by_name:
                    continue
                base_expression, error = render_value(base_tag)
                if error:
                    continue
                local = fresh_local([source[0][-1] if source else "base"])
                hoists[ident] = {
                    "local": local, "kind": "member",
                    "decl": f"{pointee}* {local} = {base_expression};"}

        hoist_first = {}
        for statement, ident in zip(statements, statement_idents):
            active_key = ident
            delta = statement.get("delta")
            original_delta = delta
            effective = statement["offset"]
            if delta is not None and delta[0] == "const":
                effective += delta[1]
                delta = None
            elif delta is not None:
                linear = linear_source(delta)
                if (linear is not None and linear[0] is not None
                        and linear[0][0] in ("member", "fmember")
                        and linear[2] and linear[2] > 0):
                    effective += linear[2]
                    if linear[1] == 1:
                        delta = linear[0]
                    else:
                        delta = ("bin", "*", linear[0],
                                 ("const", linear[1]))
            width = statement["width"]
            base_tag = statement.get("base_tag")
            raw_store = False
            base_expression = None
            base_computed = False
            prepared = None
            if base_tag is not None:
                if base_tag[0] == "addr":
                    # An absolute address from `lui`/`addiu`: spell it as a
                    # literal. The symbol name is unknown but the address is
                    # what the machine code uses.
                    base_expression = value_expression(
                        data, base_tag, class_name, params, receiver,
                        records_by_name, object_class)[0]
                    base_computed = True
                    access_class = None
                elif base_tag[0] == "bin":
                    # A computed base: a pointer member advanced by an index,
                    # `p->mTable[i]`. Resolve the index against the element
                    # size so the access can be written as the array form.
                    computed = pointer_member_index(
                        data, records_by_name, base_tag, object_class)
                    if computed is None:
                        failure = ("store base is not an indexed pointer "
                                   "member")
                        break
                    pointer_path, index_tag, element, element_name = computed
                    field = resolve_member(data, element, effective, width)
                    if not field:
                        failure = (f"no member at offset {effective} in the "
                                   f"indexed element type")
                        break
                    field_path, member = field
                    hoist = hoists.get(ident)
                    if hoist:
                        if (array_info(data, member) is not None
                                and "[" not in field_path[-1]):
                            field_text = f"{field_path[-1]}[0]"
                        else:
                            field_text = ".".join(field_path)
                        access = f"{hoist['local']}->{field_text}"
                    else:
                        index_text, error = value_expression(
                            data, index_tag, class_name, params, receiver,
                            records_by_name, object_class)
                        if error:
                            failure = error
                            break
                        access = (f"{receiver}{'.'.join(pointer_path)}"
                                  f"[{index_text}]")
                        if (array_info(data, member) is not None
                                and "[" not in field_path[-1]):
                            access += f".{field_path[-1]}[0]"
                        else:
                            access += "." + ".".join(field_path)
                    prepared = (access, member)
                    used_classes.add(element_name)
                    access_class = None
                elif base_tag[0] == "member" and object_class:
                    # The base register holds a loaded pointer member: resolve
                    # the offset against what that member points at.
                    hoist = hoists.get(ident)
                    if return_hoist is not None and base_tag == return_tag_value:
                        base_expression = "result"
                        base_computed = True
                        access_class = None
                    elif hoist:
                        base_expression = hoist["local"]
                        base_computed = True
                        access_class = None
                    else:
                        base_expression, error = value_expression(
                            data, base_tag, class_name, params, receiver,
                            records_by_name, object_class)
                        if error:
                            failure = f"store base: {error}"
                            break
                        source = resolve_member(
                            data, records_by_name[object_class],
                            base_tag[1], base_tag[2])
                        pointee = member_pointee(source[1]) if source else None
                        access_class = (pointee if pointee in records_by_name
                                        else None)
                        access_receiver = f"({base_expression})->"
                elif base_tag[0] == "reg":
                    # A raw pointer parameter as the base: a byte access.
                    base_name = parameter_name(class_name, base_tag[1], params)
                    if base_name is None:
                        failure = (f"raw base register {base_tag[1]} has no "
                                   f"parameter")
                        break
                    base_expression = base_name
                    base_computed = True
                    access_class = None
                else:
                    failure = "store base is not a loaded pointer member"
                    break
            else:
                access_class, access_receiver = root_context(
                    class_name, params, statement.get("base", A0),
                    object_class, receiver, records_by_name)
                if access_class is None:
                    # A pointer parameter whose pointee is not a class, such as
                    # `float*` or `void*`: the offset is a raw byte access.
                    register = statement.get("base", A0)
                    base_name = parameter_name(class_name, register, params)
                    index = parameter_index(class_name, register, params)
                    declared = (params[index] if index is not None
                                and index < len(params) else "")
                    if base_name and declared.endswith("*"):
                        base_expression = base_name
                        base_computed = True
                    else:
                        failure = (f"register {register} does not hold a "
                                   f"class pointer")
                        break
                else:
                    base_expression = ("this" if not access_receiver
                                       else access_receiver[:-2])
            if access_class:
                used_classes.add(access_class)

            def render(tag):
                return value_expression(data, tag, class_name, params,
                                        receiver, records_by_name, object_class)

            resolved = None
            if prepared is None and access_class is not None:
                resolved = resolve_member(
                    data, records_by_name[access_class], effective,
                    width, delta=delta, render=render)
            path = None
            if prepared is not None:
                access, member = prepared
            elif resolved:
                path, member = resolved
                if delta is not None and not any("[" in part for part in path):
                    failure = "advanced base is not an indexed member"
                    break
                hoisted = False
                if (original_delta is not None and original_delta[0] == "const"
                        and row["address"] not in exact
                        and access_class in records_by_name
                        and width in WIDTH_TYPES):
                    # A constant base plus a field offset inside a recorded
                    # array: retail keeps the array base and indexes it, while
                    # folding the two constants produces a different `addiu`.
                    base_offset = original_delta[1]
                    owner = covering_array(data,
                                           records_by_name[access_class],
                                           base_offset)
                    if owner is not None:
                        owner_member, start = owner
                        relative = effective - start
                        if relative >= 0 and relative % width == 0:
                            key = ("const-array", access_class, start, width,
                                   owner_member["name"])
                            if key not in hoists:
                                spelling = width_cast_spelling(width, effective)
                                local = fresh_local([owner_member["name"]])
                                hoists[key] = {
                                    "local": local, "kind": "indexed",
                                    "decl": (f"{spelling}* {local} = "
                                             f"({spelling}*)({access_receiver}"
                                             f"{owner_member['name']});")}
                            hoist_info = hoists[key]
                            access = (f"{hoist_info['local']}"
                                      f"[{relative // width}]")
                            active_key = key
                            hoisted = True
                if (not hoisted and base_first is True and delta is not None
                        and path and "[" in path[0]
                        and access_class in records_by_name):
                    element_label = path[0]
                    member_name = (element_label.split("[")[0]
                                   .split(".")[-1])
                    owner = next(
                        (candidate for candidate in
                         layout(data, records_by_name[access_class])["direct_members"]
                         if candidate.get("name") == member_name), None)
                    element_type = array_element_name(data, owner)
                    if element_type:
                        key = ("array", access_class, element_label,
                               element_type)
                        if key not in hoists:
                            declaration_prefix = ""
                            index_linear = linear_source(delta)
                            if (index_linear is not None
                                    and index_linear[0] is not None
                                    and index_linear[0][0] in ("member", "fmember")
                                    and index_linear[0][2] in (1, 2)
                                    and index_linear[2] == 0):
                                index_expr, index_error = render(index_linear[0])
                                if not index_error:
                                    index_name = "index"
                                    suffix = 2
                                    while index_name in used_locals:
                                        index_name = f"index{suffix}"
                                        suffix += 1
                                    used_locals.add(index_name)
                                    element_label = re.sub(
                                        r"\[[^\]]*\]", f"[{index_name}]",
                                        element_label, count=1)
                                    declaration_prefix = (
                                        f"int {index_name} = {index_expr}; ")
                            local = fresh_local([member_name])
                            hoists[key] = {
                                "local": local, "kind": "indexed",
                                "inside": True,
                                "decl": (f"{declaration_prefix}"
                                         f"{element_type}* {local} = "
                                         f"&{access_receiver}{element_label};")}
                        hoist_info = hoists[key]
                        rest = path[1:]
                        if rest:
                            if (array_info(data, member) is not None
                                    and "[" not in rest[-1]):
                                field_text = f"{rest[-1]}[0]"
                            else:
                                field_text = ".".join(rest)
                            access = f"{hoist_info['local']}->{field_text}"
                        else:
                            access = f"*{hoist_info['local']}"
                        active_key = key
                        hoisted = True
                if not hoisted:
                    access, error = member_access(data, access_receiver, path,
                                                  member, width)
                    if error:
                        failure = f"{path[-1]}: {error}"
                        break
            elif (delta is not None and access_class is not None
                  and width in WIDTH_TYPES and base_expression is not None):
                # An indexed store into a class offset the debug data does not
                # describe. When the bytes are a recorded gap, a placeholder
                # array member keeps the index in the source. When an existing
                # member owns the bytes but the lookup cannot express the
                # stride, fall back to the indexed byte address, which keeps
                # the index and compiles to the same base-plus-index add.
                linear = linear_source(delta)
                size = layout(data, records_by_name[access_class]).get(
                    "recorded_byte_size")
                if (linear is None or linear[0] is None
                        or linear[1] != width or linear[2] % width):
                    failure = (f"no member at offset {effective} in "
                               f"{access_class}")
                    break
                if (not member_span_occupied(
                            data, records_by_name[access_class], effective)
                        and size is not None
                        and effective + width <= size):
                    index_text, error = render(linear[0])
                    if error:
                        failure = error
                        break
                    count = (size - effective) // width
                    element = FUNDAMENTAL_BY_WIDTH[width]
                    name = f"_placeholder_{effective}"
                    if linear[2] // width:
                        index_text = f"{index_text}+{linear[2] // width}"
                    member = {"name": name, "byte_offset": effective,
                              "type": {"0x55": "0x9",
                                       "fundamental_type": element}}
                    access = f"{access_receiver}{name}[{index_text}]"
                    needed_placeholders[access_class] = {
                        "name": name, "offset": effective,
                        "element": element, "count": count}
                    used_classes.add(access_class)
                else:
                    raw_store = True
            elif (base_expression is not None and width in WIDTH_TYPES
                  and (base_computed or delta is None)):
                # No member is recorded at this offset - the class description
                # stops at a reserved tail - or the base is a computed pointer.
                # A typed access through the byte address reproduces it and
                # invents no field name. A variable index on a plain object
                # base is not folded here: dropping it would change which bytes
                # are written.
                raw_store = True
            else:
                failure = (f"no member at offset {effective} in "
                           f"{access_class}")
                break
            if raw_store:
                tag = statement["value"]
                floating = tag[0] in ("freg", "fmember", "fraw")
                value, error = value_expression(
                    data, tag, class_name, params, receiver,
                    records_by_name, object_class,
                    integer_view=(tag[0] == "bin"
                                  or value_holds_pointer(tag, params,
                                                        class_name)))
                if error:
                    failure = error
                    break
                delta_text = None
                if delta is not None:
                    delta_text, error = value_expression(
                        data, delta, class_name, params, receiver,
                        records_by_name, object_class)
                    if error:
                        failure = error
                        break
                if delta is not None and base_first is False:
                    # Retail's `addu` has the base second. Writing the index
                    # first is the only source shape that reproduces it.
                    byte_address = (f"(char *)({delta_text} + "
                                    f"(unsigned int){base_expression})")
                else:
                    byte_address = f"(char *){base_expression}"
                    if delta_text is not None:
                        byte_address += f" + {delta_text}"
                if effective:
                    byte_address += f" + {effective}"
                spelling = "float" if floating else WIDTH_TYPES[width]
                if (not floating and tag[0] == "const"
                        and tag[1] < 0 and width in (1, 2, 4)):
                    spelling = {1: "signed char", 2: "short", 4: "int"}[width]
                target = f"*({spelling}*)({byte_address})"
                compound = None
                if (tag[0] == "bin" and tag[1] in ("|", "&", "^", "+", "-")
                        and isinstance(tag[2], tuple) and tag[2][0] == "raw"
                        and tag[2][1] == statement["offset"] and tag[2][3] == base_tag):
                    compound = tag[3]
                if compound is not None:
                    # `x = x | k` from a raw read-modify-write of the same
                    # address is the compound assignment, which is one `ori`
                    # in retail rather than a reload.
                    right, error = value_expression(
                        data, compound, class_name, params, receiver,
                        records_by_name, object_class)
                    if error:
                        failure = error
                        break
                    body.append((statement.get("arm") or statement.get("guarded", False),
                                 f"{target} {tag[1]}= {right};"))
                    if active_key in hoists:
                        hoist_first.setdefault(active_key, len(body) - 1)
                    continue
                body.append((statement.get("arm") or statement.get("guarded", False),
                             f"{target} = {value};"))
                if active_key in hoists:
                    hoist_first.setdefault(active_key, len(body) - 1)
                continue
            if statement.get("kind") == "or64":
                # A 64-bit flag word: retail sets one bit with a shifted
                # `unsigned long`, which reproduces the ld/dsll32/or/sd group.
                shift = statement["shift"]
                constant = statement["constant"]
                expression = (f"((unsigned long){constant} << {shift})"
                              if shift else f"{constant}UL")
                body.append((statement.get("arm") or statement.get("guarded", False),
                             f"{access} |= {expression};"))
                if active_key in hoists:
                    hoist_first.setdefault(active_key, len(body) - 1)
                continue
            tag = statement["value"]
            integer_view = tag[0] == "bin" and is_pointer_member(member)
            value, error = value_expression(
                data, tag, class_name, params, receiver,
                records_by_name, object_class,
                promote=tag[0] == "bin", integer_view=integer_view)
            if error:
                failure = error
                break
            size = type_size(data, member)
            width = statement["width"]

            # Classify the value: is it a pointer, and if so what does it
            # point at? The source can be `this`, a parameter or another
            # member, and each carries its own type.
            value_pointer = value_holds_pointer(statement["value"], params,
                                                class_name)
            source_pointee = None
            if tag[0] == "reg" and value_pointer:
                if class_name and tag[1] == A0:
                    source_pointee = object_class
                else:
                    index = parameter_index(class_name, tag[1], params)
                    declared = (params[index] if index is not None
                                and index < len(params) else "")
                    if declared.endswith(("*", "&")):
                        source_pointee = declared.rstrip("*&")
            elif tag[0] == "member":
                source_class, _ = root_context(
                    class_name, params, tag[3] if len(tag) > 3 else A0,
                    object_class, receiver, records_by_name)
                if source_class:
                    used_classes.add(source_class)
                source = (resolve_member(data, records_by_name[source_class],
                                          tag[1], tag[2])
                          if source_class in records_by_name else None)
                if not source:
                    failure = (f"load of member at offset {tag[1]} in "
                               f"{source_class or 'a register'} is unresolved")
                    break
                value_pointer = is_pointer_member(source[1])
                if value_pointer:
                    source_pointee = member_pointee(source[1])

            if is_pointer_member(member):
                text, error = pointer_store(
                    member, access, tag, value, width, value_pointer,
                    source_pointee)
            elif value_pointer:
                text, error = (None,
                               "pointer value stored into a non-pointer member")
            elif (not value_pointer
                  and array_element_pointee(data, member) is not None):
                # An array of pointers: integer constants and integer
                # arithmetic are written through a cast at the element's
                # address, because retail adds a byte count to the word.
                element = array_element_pointee(data, member)
                if tag[0] == "const":
                    text, error = (f"{access} = ({element}*){value};", None)
                else:
                    adjusted, error = value_expression(
                        data, tag, class_name, params, receiver,
                        records_by_name, object_class, integer_view=True)
                    text = (f"{access} = ({element}*)({adjusted});"
                            if not error else None)
            elif needs_width_cast(data, member, width):
                # Retail writes exactly `width` bytes through an offset whose
                # only recorded member is a different size, which is what an
                # anonymous union alias looks like from the outside. A typed
                # store through a cast reproduces it in one instruction and
                # invents no field name.
                spelling = width_cast_spelling(width, effective)
                if (tag[0] == "const" and tag[1] < 0
                        and width in (1, 2, 4)):
                    spelling = {1: "signed char", 2: "short", 4: "int"}[width]
                text, error = (f"*({spelling}*)&{access} = {value};", None)
            elif (is_aggregate_member(member)
                  and type_size(data, member) == width
                  and width in WIDTH_TYPES):
                # A whole word written into a member the debug data records as
                # a small struct: the original source wrote through a scalar
                # alias. C++ will not assign an integer to a struct, so store
                # the word through a cast at the same address.
                text, error = (f"*({WIDTH_TYPES[width]}*)&{access} = {value};",
                               None)
            else:
                text, error = f"{access} = {value};", None
            if error:
                failure = f"{path[-1]}: {error}"
                break
            body.append((statement.get("arm") or statement.get("guarded", False), text))
            if active_key in hoists:
                hoist_first.setdefault(active_key, len(body) - 1)
        if hoists and not failure:
            guarded_at = next(
                (index for index, (marker, _) in enumerate(body)
                 if marker is True or marker in ("then", "else")), None)
            insertions = []
            for ident, hoist_info in hoists.items():
                if ident not in hoist_first:
                    continue
                position = hoist_first[ident]
                marker = body[position][0]
                if marker is True or marker in ("then", "else"):
                    if hoist_info.get("inside"):
                        position = hoist_first[ident]
                    elif guarded_at is not None:
                        position = guarded_at
                    else:
                        continue
                elif hoist_info["kind"] == "member":
                    # A plain pointer local depends only on the object, so put
                    # it first and let the scheduler interleave the load.
                    position = 0
                insertions.append((position, hoist_info["decl"],
                                   bool(hoist_info.get("inside"))
                                   and body[position][0] not in (False, None)))
            for position, declaration, inside in sorted(
                    insertions, key=lambda item: item[0], reverse=True):
                if inside:
                    marker = body[position][0]
                    if marker not in ("then", "else"):
                        marker = True
                    body.insert(position, (marker, declaration))
                else:
                    body.insert(position, (False, declaration))
        aliases = ({return_tag_value: "result"}
                   if return_hoist is not None else None)
        if return_hoist is not None and not failure:
            body.insert(0, (False, f"{return_type} result = {return_hoist};"))
        if not failure and parsed.get("guard_value") is not None:
            # `int v = ...; if (cond) v = ...; return v;` is the natural source,
            # but mwccps2 3.0-011126 schedules it differently from retail: the
            # compare result goes to v1 instead of at, and the update lands in
            # the branch delay slot where retail keeps it out. Report the shape
            # rather than emit source that compiles to a different sequence.
            skipped.append({
                "address": row["address"],
                "reason": ("guarded update of the returned value: retail "
                           "schedules the compare and the update differently"),
            })
            continue
        condition_text = None
        if not failure and parsed.get("condition") is not None:
            # No `(unsigned int)` cast here: in a comparison the promotion of
            # an `unsigned char` member cannot be optimised away, so this build
            # already emits `lbu` and, because the compare is int against int,
            # `slti`. Casting would force `sltiu`, which retail does not use.
            condition_text, error = value_expression(
                data, parsed["condition"], class_name, params, receiver,
                records_by_name, object_class, aliases=aliases)
            if error:
                failure = f"condition: {error}"
        if not failure and parsed.get("if_else") and parsed.get("arm_returns"):
            if return_type == "void":
                failure = "if/else sets return values in a void function"
            else:
                then_text, then_error = value_expression(
                    data, parsed["arm_returns"]["then"], class_name, params,
                    receiver, records_by_name, object_class, promote=True)
                else_text, else_error = value_expression(
                    data, parsed["arm_returns"]["else"], class_name, params,
                    receiver, records_by_name, object_class, promote=True)
                if then_error or else_error:
                    failure = (f"return value: "
                               f"{then_error or else_error}")
                else:
                    body.append(("then", f"return {then_text};"))
                    body.append(("else", f"return {else_text};"))
                    parsed["return_value"] = None
                    parsed["arm_returns_emitted"] = True
        if not failure and condition_text is not None and not any(
                guarded for guarded, _ in body):
            failure = "the branch guards no store"
        return_line = None
        if not failure and parsed.get("diverged"):
            # `if (cond) { statements; return a; } return b;`: retail sets the
            # skipped path's value in the branch delay slot and the guarded
            # path's value before the return, and this build reproduces both.
            guarded_tag = parsed["guarded_return"]
            skipped_tag = parsed["skipped_return"]
            inside, inside_error = value_expression(
                data, guarded_tag, class_name, params, receiver,
                records_by_name, object_class, promote=True)
            outside, outside_error = value_expression(
                data, skipped_tag, class_name, params, receiver,
                records_by_name, object_class, promote=True)
            if inside_error or outside_error:
                failure = f"return value: {inside_error or outside_error}"
            elif (any(isinstance(tag, tuple) and tag[0] in ("member", "fmember")
                      for tag in subtags(guarded_tag))
                  and any(guarded for guarded, _ in body)):
                # The guarded return re-reads members through the pointer and
                # the body overwrites them, so retail reads the value into a
                # local before the stores. Hoist it as a guarded declaration:
                # `{ type value = expr; stores; return value; }`.
                body.insert(0, (True, f"{return_type} value = {inside};"))
                body.append((True, "return value;"))
                return_line = f"    return {outside};"
            else:
                body.append((True, f"return {inside};"))
                return_line = f"    return {outside};"
            parsed["return_value"] = None
        return_tag = (None if parsed.get("diverged")
                      else parsed.get("float_return")
                      or parsed.get("return_value"))
        if return_tag is not None and return_tag[0] == "member" and object_class:
            return_class, _ = root_context(
                class_name, params, return_tag[3] if len(return_tag) > 3 else A0,
                object_class, receiver, records_by_name)
            if return_class:
                used_classes.add(return_class)
            resolved = (resolve_member(data, records_by_name[return_class],
                                        return_tag[1], return_tag[2])
                        if return_class in records_by_name else None)
            if (resolved and is_pointer_member(resolved[1])
                    and return_type in NARROW_INTEGERS):
                # Retail loads the whole word and returns it under a narrow
                # declared type, which C++ will not do without a conversion
                # this compiler rejects. Report instead of forcing it.
                skipped.append({
                    "address": row["address"],
                    "reason": (f"returns a pointer member as "
                               f"{return_type} without a conversion"),
                })
                continue
            delta = return_tag[4] if len(return_tag) > 4 else None
            if (delta is not None and return_class in records_by_name
                    and not failure):
                render = lambda tag: value_expression(
                    data, tag, class_name, params, receiver, records_by_name,
                    object_class)
                indexed = resolve_member(
                    data, records_by_name[return_class], return_tag[1],
                    return_tag[2], delta=delta, render=render)
                if indexed is None:
                    delta_text, error = value_expression(
                        data, delta, class_name, params, receiver,
                        records_by_name, object_class)
                    if error:
                        failure = f"return value: {error}"
                    else:
                        base = "this" if not receiver else receiver[:-2]
                        if base_first is False:
                            address_text = (f"(char *)({delta_text} + "
                                            f"(unsigned int){base})")
                        else:
                            address_text = f"(char *){base} + {delta_text}"
                        return_line = (
                            f"    return *({WIDTH_TYPES[return_tag[2]]}*)"
                            f"({address_text} + {return_tag[1]});")
                        return_tag = None
        if not failure and return_tag is not None and return_tag[0] == "fraw":
            # A float read through a computed base: `p->mTable[i].field`.
            computed = pointer_member_index(
                data, records_by_name, return_tag[3], object_class)
            if computed is None:
                failure = "return through a computed pointer"
            else:
                pointer_path, index_tag, element, element_name = computed
                field = resolve_member(data, element, return_tag[1],
                                       return_tag[2])
                if not field:
                    failure = ("return value: no member at offset "
                               f"{return_tag[1]} in the indexed element type")
                else:
                    field_path, member = field
                    index_text, error = value_expression(
                        data, index_tag, class_name, params, receiver,
                        records_by_name, object_class)
                    if error:
                        failure = f"return value: {error}"
                    else:
                        used_classes.add(element_name)
                        prefix = f"{receiver}{'.'.join(pointer_path)}"
                        local = fresh_local(pointer_path)
                        body.append((False, f"{element_name}* {local} = "
                                            f"&{prefix}[{index_text}];"))
                        return_line = (f"    return {local}->"
                                       + ".".join(field_path) + ";")
            return_tag = None
        if (not failure and return_tag is not None
                and return_tag[0] == "member" and object_class
                and parsed.get("condition") is None
                and not parsed.get("if_else") and not parsed.get("switch")
                and (len(return_tag) <= 4 or return_tag[4] is None)
                and (len(return_tag) > 3 and return_tag[3] == A0)):
            written = any(
                statement.get("base_tag") is None
                and statement.get("base", A0) == A0
                and statement.get("delta") is None
                and statement.get("offset") == return_tag[1]
                for statement in statements)
            if written:
                expression, error = value_expression(
                    data, return_tag, class_name, params, receiver,
                    records_by_name, object_class, promote=True)
                if error:
                    failure = f"return value: {error}"
                else:
                    body.insert(0, (False,
                                    f"{return_type} result = {expression};"))
                    return_line = "    return result;"
                    return_tag = None
        if not failure and return_tag is not None:
            expression, error = value_expression(
                data, return_tag, class_name, params, receiver,
                records_by_name, object_class, promote=True, aliases=aliases)
            if error:
                failure = f"return value: {error}"
            else:
                return_line = f"    return {expression};"
        if failure:
            skipped.append({"address": row["address"], "reason": failure})
            continue
        if parsed.get("switch") is not None:
            switch_subject, error = value_expression(
                data, parsed["switch"]["subject"], class_name, params,
                receiver, records_by_name, object_class)
            if error:
                failure = f"switch: {error}"
            else:
                assembled = [f"    {text}" for guarded, text in body
                             if not guarded]
                assembled.append(f"    switch ({switch_subject}) {{")
                assembled.append("    case 0:")
                assembled.append("        break;")
                assembled.append(f"    case {parsed['switch']['case']}:")
                assembled += [f"        {text}" for guarded, text in body
                              if guarded]
                assembled.append("        break;")
                assembled.append("    }")
        elif parsed.get("if_else"):
            # `if (cond) { then } else { else }`: statements parsed before the
            # branch (including its shared delay slot) run first, the two arms
            # keep their own order, and the return delay slot runs last.
            pre = [text for marker, text in body
                   if marker in (None, False)]
            then = [text for marker, text in body if marker == "then"]
            other = [text for marker, text in body if marker == "else"]
            after = [text for marker, text in body if marker == "after"]
            assembled = [f"    {text}" for text in pre]
            assembled.append(f"    if ({condition_text}) {{")
            assembled += [f"        {text}" for text in then]
            assembled.append("    }")
            assembled.append("    else {")
            assembled += [f"        {text}" for text in other]
            assembled.append("    }")
            assembled += [f"    {text}" for text in after]
        elif condition_text is None:
            assembled = [f"    {text}" for _, text in body]
        else:
            # Preserve statement order: statements after the guarded body run
            # unconditionally and must stay after the `if`, which is what
            # retail emits when a tail follows a guarded prefix.
            assembled = []
            opened = False
            for guarded, text in body:
                if guarded:
                    if not opened:
                        assembled.append(f"    if ({condition_text}) {{")
                        opened = True
                    assembled.append(f"        {text}")
                else:
                    if opened:
                        assembled.append("    }")
                        opened = False
                    assembled.append(f"    {text}")
            if opened:
                assembled.append("    }")
        if return_line is not None:
            assembled.append(return_line)
        body = assembled
        if (pad_alignment and row["address"] not in exact
                and len(words) >= 4 and words[-2] == RETURN_JR
                and words[-3] == 0
                and ((words[-4] >> 26) in STORE_OPS
                     or (words[-4] >> 26) in FLOAT_STORE_OPS)):
            # Retail pads the block with one `nop` so the shared return lands on
            # an 8-byte boundary; no C++ spelling produces it. Add it as the
            # last statement of the guarded block, visibly labelled, only for
            # ranges that did not already verify.
            body.append('    asm("nop");   // retail branch-target alignment')
            # Compilers drop an asm block that sits after the last statement of
            # a function, so place it inside the guarded block when there is one.
            closing = [index for index, line in enumerate(body)
                       if line == "    }"]
            if closing:
                pad = body.pop()
                body.insert(closing[-1], pad)
        line = None
        unit = (function["compilation_units"][0]
                if function["compilation_units"] else None)
        if unit and unit.get("line_offset") is not None:
            try:
                table = line_rows(data, unit["line_offset"])
            except (ValueError, IndexError, struct.error):
                table = []
            for row_address, row_line, _ in table:
                if row_address == address:
                    line = row_line
                    break

        stores = "; ".join(
            f"{statement['width'] == 4 and 'sw' or statement['width'] == 2 and 'sh' or 'sb'}"
            f" {statement['offset']}" for statement in statements)
        evidence = (
            f"// Recovered from {row['source']}"
            + (f" line {line}" if line else "")
            + f": {name} at {address:#x}, {row['size']} bytes, linkage "
            f"{info['linkage_name']}, return {return_type}.\n"
            f"//\n"
            f"// Retail code: {len(statements)} store(s) through the object or\n"
            f"// a derived base ({stores}) ending in jr ra.\n"
            + ("// One conditional branch skips to that return, which is\n"
               "// rendered as an if.\n"
               if parsed.get("condition") is not None else "")
            + (f"// Member names come from the DWARF record for {object_class},\n"
               f"// resolved through its base-class chain." if object_class else
               "// The body is a raw byte access through the parameter; the\n"
               "// pointee is not a class type in the debug data.")
        )

        stem = Path(row["source"]).stem
        rel = Path(stem) / f"{name}.cpp"
        if rel in used_paths or (args.src_dir / rel).exists():
            rel = Path(stem) / f"{name}-{row['address'].replace('0x', '')}.cpp"
        used_paths.add(rel)

        parameters = ", ".join(f"{type_name} p{index}"
                               for index, type_name in enumerate(params))
        if class_name:
            # Only a method needs a declaration inside the emitted class; a
            # free function is defined on its own.
            signature = f"{return_type} {name}({parameters})"
            methods.setdefault(class_name, [])
            if signature not in methods[class_name]:
                methods[class_name].append(signature)

        definition = (f"{return_type} {class_name}::{name}({parameters})"
                      if class_name else f"{return_type} {name}({parameters})")
        guard = "RECOVERED_" + "".join(
            character if character.isalnum() else "_"
            for character in str(rel)).upper()
        externs = "".join(
            f'extern "C" unsigned char _data_{item:x}[];\n'
            for item in sorted(symbol_addrs))
        if externs:
            externs += "\n"
        source = (f"#ifndef {guard}\n#define {guard}\n\n"
                  '#include "include/recovered_types.h"\n\n'
                  + externs + evidence + "\n\n" + definition + "\n{\n"
                  + "\n".join(body) + "\n}\n\n#endif\n")

        if object_class:
            roots.add(object_class)
        roots.update(used_classes)
        for owner, field in needed_placeholders.items():
            existing = placeholders.setdefault(owner, [])
            if not any(item["offset"] == field["offset"] for item in existing):
                existing.append(field)
        entries.append({
            "address": row["address"],
            "size": row["size"],
            "symbol": info["linkage_name"],
            "source": f"../src/{rel.as_posix()}",
            "rel": rel.as_posix(),
            "source_text": source,
            "member_paths": [
                statement["offset"] for statement in statements],
            "symbol_addrs": sorted(symbol_addrs),
        })

    report = {"added": len(entries), "roots": sorted(roots),
              "skipped": skipped, "lost_previously_verified": []}
    # A reset removes every generated range before re-deriving it, so a
    # generator regression shows up as a range that used to verify and is now
    # skipped. Report that loudly instead of letting the manifest shrink.
    if args.removed.exists():
        removed = json.loads(args.removed.read_text(encoding="utf-8"))
        reasons = {int(item["address"], 0): item["reason"] for item in skipped}
        added = {int(entry["address"], 0) for entry in entries}
        for entry in removed:
            address = int(entry["address"], 0)
            if (entry.get("verified") and address not in added
                    and address not in configured
                    and address in reasons):
                report["lost_previously_verified"].append(
                    {"address": entry["address"], "symbol": entry["symbol"],
                     "reason": reasons[address]})
    if report["lost_previously_verified"]:
        print(f"WARNING: {len(report['lost_previously_verified'])} previously "
              f"verified range(s) could not be re-derived:", file=sys.stderr)
        for item in report["lost_previously_verified"]:
            print(f"  {item['address']} {item['symbol']}: {item['reason']}",
                  file=sys.stderr)
    if not entries:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
        print(json.dumps(report, indent=2))
        return 0

    # Regenerate the header so every class used here declares its methods.
    args.methods.parent.mkdir(parents=True, exist_ok=True)
    args.methods.write_text(json.dumps(methods, indent=2, sort_keys=True) + "\n",
                            encoding="utf-8")
    args.roots.parent.mkdir(parents=True, exist_ok=True)
    args.roots.write_text(json.dumps(sorted(roots), indent=2) + "\n",
                          encoding="utf-8")
    if placeholders:
        args.members.parent.mkdir(parents=True, exist_ok=True)
        args.members.write_text(
            json.dumps(placeholders, indent=2, sort_keys=True) + "\n",
            encoding="utf-8")
    command = [sys.executable, "-B", "decomp/tools/emit_types.py", str(args.elf)]
    for class_name in sorted(roots):
        command += ["--name", class_name]
    command += ["--out", str(args.header),
                "--report", str(args.header.with_suffix(".json")),
                "--methods", str(args.methods),
                "--members", str(args.members)]
    completed = subprocess.run(command, capture_output=True, text=True,
                               errors="replace")
    if completed.returncode:
        print(completed.stdout + completed.stderr, file=sys.stderr)
        return 2

    for entry in entries:
        path = args.src_dir / entry["rel"]
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(entry.pop("source_text"), encoding="utf-8")

    inputs = [
        "../tools/build_function.py",
        compiler,
        Path(args.compiler).resolve().with_name("LMGR326B.dll").as_posix(),
        linker,
        "../build/toolchains/ps2dev/ee/bin/libgcc_s_dw2-1.dll",
        "../build/toolchains/ps2dev/ee/bin/libzstd.dll",
        "../src/include/recovered_types.h",
    ]
    for entry in entries:
        source = entry.pop("source")
        entry.pop("rel")
        offsets = entry["member_paths"]
        symbol_addrs = entry.pop("symbol_addrs", [])
        defsym_args = [item for address in symbol_addrs
                       for item in ("--defsym",
                                    f"_data_{address:x}=0x{address:X}")]
        command_base = [
            "python", "-B", "../tools/build_function.py",
            compiler,
            linker,
            "{source}", "{output}",
            "--address", entry["address"],
            "--entry", entry["symbol"],
            *defsym_args,
        ]
        manifest["functions"].append({
            "address": entry["address"],
            "size": entry["size"],
            "symbol": entry["symbol"],
            "store_offsets": offsets,
            "variants": [
                {"source": source, "command": [*command_base, f"--opt={opt}"],
                 "inputs": inputs}
                for opt in ("-O3", "-O4", "-O2")
            ],
        })
    args.manifest.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")

    report["methods"] = methods
    report["member_paths"] = {entry["symbol"]: entry["member_paths"]
                              for entry in entries}
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(report, indent=2))
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, TypeError, IndexError,
            struct.error, subprocess.SubprocessError) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
