"""Trace candidate instruction coverage within a bounded MIPS address range."""

import argparse
import json
from pathlib import Path
import struct

from function_context import jump_target
from leaf_candidates import RETURN, control_transfer
from match import Elf


def syscall_stub(elf, address, stop):
    if stop - address < 16:
        return None
    try:
        load, syscall, ret, slot = struct.unpack("<4I", elf.code(address, 16))
    except ValueError:
        return None
    if load >> 16 != 0x2403 or (syscall, ret, slot) != (0xC, RETURN, 0):
        return None
    selector = (load & 0x7FFF) - (load & 0x8000)
    return {"size": 16, "selector_immediate": selector,
            "return_address": hex(address + 8), "return_delay_slot_word": "0x00000000"}


def trace(elf, start, stop, external_entries=(), jump_tables=None, reviewed_entries=(),
          reviewed_syscalls=()):
    code = elf.code(start, stop - start)
    words = dict(zip(range(start, stop, 4),
                     (word for word, in struct.iter_unpack("<I", code))))
    pending = [start]
    jump_tables = jump_tables or {}
    used_tables = set()
    syscall_sites = []
    visited = set()
    delay_slots = set()
    returns = set()
    tail_transfers = []
    indirect_exits = []
    break_sites = set()
    edges = []
    unresolved = []
    while pending:
        pc = pending.pop()
        if pc in visited:
            continue
        word = words.get(pc)
        if word is None:
            unresolved.append({"address": hex(pc), "reason": "outside scan window"})
            continue
        visited.add(pc)
        if pc in reviewed_syscalls and word == 0x0000000C:
            syscall_sites.append(hex(pc))
            pending.append(pc + 4)
            continue
        opcode = word >> 26
        if opcode == 0 and word & 63 == 13:
            break_sites.add(pc)
            continue
        if not control_transfer(word):
            pending.append(pc + 4)
            continue

        rs = (word >> 21) & 31
        rt = (word >> 16) & 31
        conditional = opcode in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17)
        regimm_branch = opcode == 1 and rt in (0, 1, 2, 3)
        cop_branch = opcode in (0x10, 0x11, 0x12, 0x13) and rs == 8 and rt in (0, 1, 2, 3)
        indirect_call = opcode == 0 and word & 63 == 9 and (word >> 11) & 31 == 31
        indirect_jump = opcode == 0 and word & 63 == 8 and word != RETURN
        indexed_jump = pc in jump_tables and indirect_jump
        if (word != RETURN and opcode not in (2, 3)
                and not (conditional or regimm_branch or cop_branch or indirect_call or indirect_jump)):
            unresolved.append({"address": hex(pc), "reason": "unsupported control transfer",
                               "word": f"0x{word:08x}"})
            continue

        slot = words.get(pc + 4)
        likely = opcode in (0x14, 0x15, 0x16, 0x17) or (
            (regimm_branch or cop_branch) and rt in (2, 3)
        )
        same_register = rs == rt
        never_taken = opcode in (5, 0x15) and same_register
        never_taken |= regimm_branch and rs == 0 and rt in (0, 2)
        always_taken = opcode in (4, 0x14) and same_register
        always_taken |= regimm_branch and rs == 0 and rt in (1, 3)
        if not (likely and never_taken):
            if slot is not None and slot >> 26 == 0 and slot & 63 == 13:
                delay_slots.add(pc + 4)
                break_sites.add(pc + 4)
                if likely and not always_taken:
                    pending.append(pc + 8)
                continue
            if slot is None or control_transfer(slot):
                unresolved.append({"address": hex(pc), "reason": "missing or unsupported delay slot"})
                continue
            delay_slots.add(pc + 4)

        if word == RETURN:
            returns.add(pc)
            continue
        if indexed_jump:
            used_tables.add(pc)
            for target in jump_tables[pc]:
                edges.append({"address": hex(pc), "type": "jump-table", "target": hex(target)})
                pending.append(target)
            continue
        if indirect_jump:
            indirect_exits.append({"address": hex(pc), "source_register": rs,
                                   "delay_slot": hex(pc + 4)})
            unresolved.append({"address": hex(pc), "reason": "unresolved indirect jump",
                               "word": f"0x{word:08x}"})
            continue
        if indirect_call:
            edges.append({"address": hex(pc), "type": "indirect-call", "source_register": rs})
            pending.append(pc + 8)
            continue
        if opcode in (2, 3):
            target = jump_target(word, pc)
            if opcode == 3:
                edges.append({"address": hex(pc), "type": "call", "target": hex(target)})
                pending.append(pc + 8)
            elif not start <= target < stop and target in external_entries:
                transfer = {"address": hex(pc), "type": "jump-to-indexed-entry",
                            "target": hex(target)}
                edges.append(transfer)
                tail_transfers.append(transfer)
            elif not start <= target < stop and target in reviewed_entries:
                transfer = {"address": hex(pc), "type": "jump-to-reviewed-entry",
                            "target": hex(target)}
                edges.append(transfer)
                tail_transfers.append(transfer)
            elif not start <= target < stop and (stub := syscall_stub(elf, target, target + 16)):
                transfer = {"address": hex(pc), "type": "jump-to-syscall-wrapper",
                            "target": hex(target), "selector_immediate": stub["selector_immediate"]}
                edges.append(transfer)
                tail_transfers.append(transfer)
            else:
                edges.append({"address": hex(pc), "type": "jump", "target": hex(target)})
                pending.append(target)
            continue

        offset = (word & 0x7FFF) - (word & 0x8000)
        if not never_taken:
            target = pc + 4 + 4 * offset
            edges.append({"address": hex(pc), "type": "branch-likely" if likely else "branch",
                          "target": hex(target)})
            pending.append(target)
        if not always_taken:
            pending.append(pc + 8)

    reached = visited | delay_slots
    if jump_tables.keys() - used_tables:
        raise ValueError("a supplied jump table did not match a reachable indirect jump")
    if set(reviewed_syscalls) - {int(site, 16) for site in syscall_sites}:
        raise ValueError("a reviewed syscall did not match a reachable syscall instruction")
    end = max(reached) + 4
    contiguous = len(reached) * 4 == end - start
    bounded = contiguous and not unresolved
    spans = []
    for address in sorted(reached):
        if spans and address == spans[-1][1]:
            spans[-1][1] += 4
        else:
            spans.append([address, address + 4])
    result = {"entry": hex(start), "scan_end": hex(stop),
            "reachable_words": len(reached), "reachable_end": hex(end),
            "reachable_spans": [
                {"start": hex(low), "end": hex(high), "bytes": high - low}
                for low, high in spans
            ],
            "return_sites": [hex(pc) for pc in sorted(returns)],
            "break_sites": [hex(pc) for pc in sorted(break_sites)],
            "indirect_exits": indirect_exits,
            "contiguous": contiguous, "edges": edges, "unresolved": unresolved,
            "candidate_size": end - start if bounded and returns and not (
                tail_transfers or break_sites or syscall_sites
            ) else None,
            "tail_transfer_candidate_size": end - start if bounded and tail_transfers and not (
                break_sites or syscall_sites
            ) else None,
            "gapped_return_candidate": bool(
                not contiguous and returns and not (
                    unresolved or tail_transfers or break_sites or syscall_sites
                )
            ),
            "break_return_candidate": bool(
                break_sites and returns and not (unresolved or tail_transfers or syscall_sites)
            ),
            "closed_cycle_candidate": (
                not (returns or unresolved or tail_transfers or break_sites or syscall_sites)
                and any(
                    edge["type"] in ("branch", "branch-likely", "jump")
                    and int(edge["target"], 16) <= int(edge["address"], 16)
                    for edge in edges
                )
            ),
            "indirect_exit_candidate": bool(
                contiguous and indirect_exits and not (
                    returns or tail_transfers or break_sites or syscall_sites
                )
                and len(unresolved) == len(indirect_exits)
            )}
    if syscall_sites:
        result["assumed_syscall_continuations"] = syscall_sites
        result["syscall_continuation_candidate_size"] = (
            end - start if bounded and returns and not (tail_transfers or break_sites) else None
        )
    return result


def read_jump_table(elf, base, count, start, stop):
    if base % 4 or count <= 0:
        raise ValueError("jump table needs a word-aligned base and positive entry count")
    targets = sorted({word for word, in struct.iter_unpack("<I", elf.loaded_bytes(base, 4 * count))})
    if any(target % 4 or not start <= target < stop for target in targets):
        raise ValueError("jump table contains an unaligned target or leaves the scan window")
    return targets


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("start", type=lambda value: int(value, 0))
    parser.add_argument("stop", type=lambda value: int(value, 0))
    parser.add_argument("--jump-table", nargs=3, type=lambda value: int(value, 0),
                        metavar=("SITE", "BASE", "COUNT"))
    args = parser.parse_args()
    try:
        elf = Elf(args.elf)
        tables = {}
        if args.jump_table:
            site, base, count = args.jump_table
            tables[site] = read_jump_table(elf, base, count, args.start, args.stop)
        result = trace(elf, args.start, args.stop, jump_tables=tables)
        if args.jump_table:
            result["supplied_jump_table"] = {
                "site": hex(site), "base": hex(base), "entries": count,
                "distinct_targets": len(tables[site]),
            }
        print(json.dumps({"sha256": elf.sha256, **result}, indent=2))
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, f"error: {error}\n")
