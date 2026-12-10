#!/usr/bin/env python3
"""Shared corpus features and similarity for the decomp family workbench.

The workbench has three front-ends:

    family_scan.py    cluster remaining functions and rank next targets
    template_scan.py  detect known source/codegen families
    unit_report.py    per-unit ladders, offset hints and callee readiness

This module is stdlib-only so it runs in the same environment as the existing
match/verify tools.  It never edits the manifest and never claims a match:
all matching is still verified by metrics.py --verify.
"""

from __future__ import annotations

import hashlib
import json
import math
import random
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path
from typing import Any, Iterable

DECOMP = Path(__file__).resolve().parents[1]
ROOT = DECOMP.parent
ELF_PATH = ROOT / "SLES_529.50"
BUILD = DECOMP / "build"
CONFIG = DECOMP / "config"
TOOLS = DECOMP / "tools"

sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(BUILD))

from match import Elf  # noqa: E402
from decode import decode_word  # noqa: E402

CACHE_VERSION = 5
CACHE_PATH = BUILD / "family-cache.json"
REPORT_PATH = BUILD / "family-report.json"
TEMPLATE_REPORT = BUILD / "template-report.json"
TEMPLATES_CONFIG = CONFIG / "templates.json"

NHASH = 32
MASK64 = (1 << 64) - 1
MASK32 = (1 << 32) - 1
SIGNATURE_RNG = random.Random(0xC0FFEE)
COEFFICIENTS = [
    (SIGNATURE_RNG.randrange(1, 1 << 32) | 1, SIGNATURE_RNG.randrange(1 << 32))
    for _ in range(NHASH)
]

REG = [
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3",
    "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
    "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra",
]

# opcode -> (mnemonic, access width)
LOADS = {
    0x20: ("lb", 1), 0x21: ("lh", 2), 0x23: ("lw", 4),
    0x24: ("lbu", 1), 0x25: ("lhu", 2), 0x27: ("lwu", 4),
    0x1E: ("lq", 16), 0x37: ("ld", 8),
    0x31: ("lwc1", 4), 0x32: ("lwc2", 4),
    0x1A: ("ldl", 8), 0x1B: ("ldr", 8),
}
STORES = {
    0x28: ("sb", 1), 0x29: ("sh", 2), 0x2B: ("sw", 4),
    0x1F: ("sq", 16), 0x3F: ("sd", 8),
    0x39: ("swc1", 4), 0x3A: ("swc2", 4),
    0x2C: ("sdl", 8), 0x2D: ("sdr", 8),
}
BRANCH_OPS = {0x01, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17}
FPU_ACCUM_FUNCTS = {0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E}
FPU_SQRT_FUNCT = 0x04

BLOCKER_WEIGHTS = {
    "copy16_lq_sq": 0.15,
    "cop2": 0.10,
    "gp_dispatcher": 0.20,
    "tail_call": 0.60,
    "fpu_accum": 0.45,
    "fpu_math": 0.65,
}
BLOCKED_DETECTORS = {"copy16_lq_sq", "cop2", "gp_dispatcher"}


# ---------------------------------------------------------------------------
# paths and manifests
# ---------------------------------------------------------------------------

def fmt_addr(address: int) -> str:
    return f"0x{address:x}"


def parse_addr(value: Any) -> int:
    if isinstance(value, int):
        return value
    return int(str(value), 0)


def _source_from_manifest(value: str) -> str:
    value = value.replace("\\", "/")
    if value.startswith("../"):
        value = value[3:]
    return value


def load_entries() -> dict[int, dict[str, Any]]:
    """All debug-derived retail ranges with unit/symbol metadata."""
    retail = json.loads((BUILD / "retail-functions.json").read_text(encoding="utf-8"))
    symbols = json.loads((BUILD / "retail-symbols.json").read_text(encoding="utf-8"))["by_address"]
    out: dict[int, dict[str, Any]] = {}
    for row in retail["functions"]:
        address = parse_addr(row["address"])
        size = int(row["size"])
        if size <= 0 or size % 4:
            continue
        unit = ""
        if row.get("compilation_units"):
            unit = row["compilation_units"][0].get("source", "")
        sym = symbols.get(row["address"], {})
        names = row.get("names") or []
        out[address] = {
            "address": address,
            "size": size,
            "unit": unit,
            "symbol": sym.get("linkage") or (names[0] if names else f"FUN_{address:x}"),
            "name": sym.get("name") or (names[0] if names else f"FUN_{address:x}"),
        }
    return out


def load_recovered() -> tuple[dict[int, str], dict[int, str]]:
    """(C recovered -> source, assembly recovered -> source)."""
    c_map: dict[int, str] = {}
    a_map: dict[int, str] = {}
    c_path = CONFIG / "retail-functions.json"
    if c_path.exists():
        for entry in json.loads(c_path.read_text(encoding="utf-8"))["functions"]:
            address = parse_addr(entry["address"])
            source = ""
            variants = entry.get("variants") or []
            if variants:
                source = _source_from_manifest(variants[0].get("source", ""))
            c_map[address] = source
    a_path = CONFIG / "asm-functions.json"
    if a_path.exists():
        for entry in json.loads(a_path.read_text(encoding="utf-8"))["functions"]:
            a_map[parse_addr(entry["address"])] = _source_from_manifest(entry.get("source", ""))
    return c_map, a_map


def recovered_addresses() -> set[int]:
    c_map, a_map = load_recovered()
    return set(c_map) | set(a_map)


def c_recovered_addresses() -> set[int]:
    c_map, _ = load_recovered()
    return set(c_map)


def _elf_sha() -> str:
    h = hashlib.sha256()
    with ELF_PATH.open("rb") as handle:
        for block in iter(lambda: handle.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def _corpus_hash(entries: dict[int, dict[str, Any]]) -> str:
    payload = [[a, e["size"], e["unit"]] for a, e in sorted(entries.items())]
    return hashlib.sha256(json.dumps(payload, separators=(",", ":")).encode()).hexdigest()


# ---------------------------------------------------------------------------
# disassembly and features
# ---------------------------------------------------------------------------

def sx16(value: int) -> int:
    return value - (1 << 16) if value & 0x8000 else value


def insn_key(word: int) -> tuple[int, ...]:
    """Compact opcode/funct key used for n-gram similarity."""
    op = word >> 26
    if op == 0:
        return (0, word & 0x3F)
    if op == 1:
        return (1, (word >> 16) & 0x1F)
    if op in (0x11, 0x12):
        return (op, (word >> 21) & 0x1F, word & 0x3F)
    if op == 0x1C:
        return (0x1C, word & 0x3F)
    return (op,)


def pack_key(key: tuple[int, ...]) -> int:
    value = len(key)
    for part in key:
        value = (value << 6) | (part & 0x3F)
    return value


def mix64(value: int) -> int:
    value &= MASK64
    value ^= value >> 33
    value = (value * 0xFF51AFD7ED558CCD) & MASK64
    value ^= value >> 33
    value = (value * 0xC4CEB9FE1A85EC53) & MASK64
    return value ^ (value >> 33)


def minhash(keys: list[int]) -> list[int]:
    if len(keys) < 3:
        keys = keys + [0] * (3 - len(keys))
    count = len(keys) - 2
    step = max(1, count // 1024)
    values = []
    for i in range(0, count, step):
        values.append(
            ((keys[i] * 1000003 + keys[i + 1]) * 1000003 + keys[i + 2]) & MASK64
        )
    mins = [MASK32] * NHASH
    coeffs = COEFFICIENTS
    for shingle in values:
        hashed = mix64(shingle) & MASK32
        for index, (a, b) in enumerate(coeffs):
            candidate = (a * hashed + b) & MASK32
            if candidate < mins[index]:
                mins[index] = candidate
    return mins


def disassemble(elf: Elf, address: int, size: int) -> list[tuple[int, int, str]]:
    data = elf.code(address, size)
    out = []
    for offset in range(0, size, 4):
        word = int.from_bytes(data[offset:offset + 4], "little")
        out.append((address + offset, word, decode_word(word)))
    return out


def build_feature(
    elf: Elf,
    address: int,
    size: int,
    unit: str,
    symbol: str,
    name: str,
) -> dict[str, Any] | None:
    try:
        instructions = disassemble(elf, address, size)
    except Exception:
        return None

    counts: dict[str, int] = defaultdict(int)
    offsets: set[int] = set()
    gp_offsets: set[int] = set()
    stack_offsets: set[int] = set()
    mem_refs: list[list[int]] = []
    calls: set[int] = set()
    constants: set[int] = set()
    branch_targets: set[int] = set()
    unique_mnemonics: set[str] = set()
    keys: list[int] = []

    has_lq = has_sq = has_fpu = has_cop2 = has_tail = has_gp = False
    has_lq_data = has_sq_data = False
    has_fpu_accum = has_sqrt = has_frame = False
    gp_refs = 0
    pending_lui: dict[int, int] = {}

    for pc, word, text in instructions:
        op = word >> 26
        rs = (word >> 21) & 31
        rt = (word >> 16) & 31
        rd = (word >> 11) & 31
        imm = word & 0xFFFF
        fn = word & 0x3F
        mnemonic = text.split()[0] if text else "?"
        unique_mnemonics.add(mnemonic)
        keys.append(pack_key(insn_key(word)))
        counts["insns"] += 1

        if len(instructions) == 1 or pc == address:
            if op == 0x09 and rs == 29 and rt == 29 and sx16(imm) < 0:
                has_frame = True

        # ---- control flow -------------------------------------------------
        is_branch = op in BRANCH_OPS
        if op == 0x11 and rs == 8:
            is_branch = True
        if op == 0x12 and rs == 8:
            is_branch = True
        if is_branch:
            counts["branches"] += 1
            if op == 0x04 and rs == 0 and rt == 0:
                counts["unconditional"] += 1
            target = pc + 4 + (sx16(imm) << 2)
            branch_targets.add(target)
            if target <= pc:
                counts["loops"] += 1
        if op == 0x02:
            counts["jumps"] += 1
            target = ((pc + 4) & 0xF0000000) | ((word & 0x03FFFFFF) << 2)
            branch_targets.add(target)
        if op == 0x03:
            counts["calls"] += 1
            target = ((pc + 4) & 0xF0000000) | ((word & 0x03FFFFFF) << 2)
            calls.add(target)
        if op == 0 and fn == 0x09:
            counts["calls"] += 1
            counts["indirect_calls"] += 1
        if op == 0 and fn == 0x08:
            if rs == 31:
                counts["returns"] += 1
            else:
                has_tail = True
                counts["tail_jr"] += 1

        # ---- loads/stores -------------------------------------------------
        ref = LOADS.get(op) or STORES.get(op)
        if ref:
            width = ref[1]
            is_store = op in STORES
            access_offset = sx16(imm)
            base = rs
            mem_refs.append([access_offset, base, width, 1 if is_store else 0])
            offsets.add(access_offset)
            if base == 28:
                gp_refs += 1
                gp_offsets.add(access_offset)
                has_gp = True
            elif base == 29:
                stack_offsets.add(access_offset)
            if is_store:
                counts["stores"] += 1
            else:
                counts["loads"] += 1
        if op == 0x1E:
            has_lq = True
            counts["lq"] += 1
            if rs != 29:
                has_lq_data = True
                counts["lq_data"] += 1
        if op == 0x1F:
            has_sq = True
            counts["sq"] += 1
            if rs != 29:
                has_sq_data = True
                counts["sq_data"] += 1

        # ---- FPU / COP2 ---------------------------------------------------
        if op in (0x11, 0x31, 0x39):
            has_fpu = True
            counts["fpu"] += 1
            if op == 0x11 and rs == 0x10:
                if fn in FPU_ACCUM_FUNCTS:
                    has_fpu_accum = True
                if fn == FPU_SQRT_FUNCT:
                    has_sqrt = True
        if op in (0x12, 0x32, 0x3A):
            has_cop2 = True
            counts["cop2"] += 1

        # ---- constants ----------------------------------------------------
        if op == 0x0F:
            value = (imm << 16) & 0xFFFFFFFF
            constants.add(value)
            pending_lui[rt] = value
        elif op == 0x09 or op == 0x19:
            value = sx16(imm)
            constants.add(value)
            if rs in pending_lui:
                constants.add((pending_lui[rs] + value) & 0xFFFFFFFF)
                pending_lui.pop(rs, None)
        elif op in (0x0C, 0x0D):
            constants.add(imm)
            if rs in pending_lui:
                constants.add((pending_lui[rs] + imm) & 0xFFFFFFFF)
                pending_lui.pop(rs, None)

    signature = minhash(keys)
    interesting_constants = sorted(
        value for value in constants if abs(value) >= 0x100 or value < 0
    )
    if len(interesting_constants) > 128:
        interesting_constants = interesting_constants[:128]

    feature: dict[str, Any] = {
        "address": address,
        "size": size,
        "unit": unit,
        "symbol": symbol,
        "name": name,
        "insn_count": len(instructions),
        "counts": dict(counts),
        "offsets": sorted(offsets),
        "gp_offsets": sorted(gp_offsets),
        "stack_offsets": sorted(stack_offsets),
        "mem_refs": mem_refs,
        "calls": sorted(calls),
        "constants": interesting_constants,
        "unique_mnemonics": sorted(unique_mnemonics),
        "flags": {
            "has_lq": has_lq,
            "has_sq": has_sq,
            "has_lq_data": has_lq_data,
            "has_sq_data": has_sq_data,
            "has_fpu": has_fpu,
            "has_cop2": has_cop2,
            "has_tail": has_tail,
            "has_gp": has_gp,
            "has_fpu_accum": has_fpu_accum,
            "has_sqrt": has_sqrt,
            "has_frame": has_frame,
        },
        "gp_refs": gp_refs,
        "signature": signature,
    }
    return feature


# ---------------------------------------------------------------------------
# cache
# ---------------------------------------------------------------------------

def _hydrate(feature: dict[str, Any]) -> dict[str, Any]:
    feature["offset_set"] = set(feature["offsets"])
    feature["gp_offset_set"] = set(feature["gp_offsets"])
    feature["stack_offset_set"] = set(feature["stack_offsets"])
    feature["call_set"] = set(feature["calls"])
    feature["const_set"] = set(feature["constants"])
    feature["mnemonic_set"] = set(feature["unique_mnemonics"])
    feature["flags"] = dict(feature.get("flags", {}))
    return feature


def load_dataset(refresh: bool = False, verbose: bool = False) -> dict[int, dict[str, Any]]:
    """All features keyed by address, with recovered/source fields attached."""
    entries = load_entries()
    elf_sha = _elf_sha()
    corpus = _corpus_hash(entries)
    features: dict[int, dict[str, Any]] | None = None
    if not refresh and CACHE_PATH.exists():
        try:
            cached = json.loads(CACHE_PATH.read_text(encoding="utf-8"))
            if (
                cached.get("version") == CACHE_VERSION
                and cached.get("elf_sha256") == elf_sha
                and cached.get("corpus_sha256") == corpus
            ):
                features = {
                    int(address, 16): _hydrate(value)
                    for address, value in cached["features"].items()
                }
                if verbose:
                    print(f"loaded {len(features)} features from cache", file=sys.stderr)
        except Exception as exc:  # noqa: BLE001
            if verbose:
                print(f"cache ignored: {exc}", file=sys.stderr)
    if features is None:
        elf = Elf(str(ELF_PATH))
        features = {}
        items = sorted(entries.items())
        for index, (address, entry) in enumerate(items, 1):
            feature = build_feature(
                elf, address, entry["size"], entry["unit"],
                entry["symbol"], entry["name"],
            )
            if feature is not None:
                features[address] = _hydrate(feature)
            if verbose and index % 500 == 0:
                print(f"disassembled {index}/{len(items)}", file=sys.stderr)
        payload = {
            "version": CACHE_VERSION,
            "elf_sha256": elf_sha,
            "corpus_sha256": corpus,
            "features": {
                f"0x{address:x}": {
                    key: value
                    for key, value in feature.items()
                    if key not in {
                        "offset_set", "gp_offset_set", "stack_offset_set",
                        "call_set", "const_set", "mnemonic_set", "recovered",
                        "source", "asm", "detectors",
                    }
                }
                for address, feature in features.items()
            },
        }
        CACHE_PATH.write_text(json.dumps(payload, separators=(",", ":")) + "\n", encoding="utf-8")
        if verbose:
            print(f"wrote {CACHE_PATH}", file=sys.stderr)

    c_map, a_map = load_recovered()
    for address, feature in features.items():
        feature["recovered"] = address in c_map or address in a_map
        feature["c_recovered"] = address in c_map
        feature["asm"] = address in a_map
        feature["source"] = c_map.get(address) or a_map.get(address) or ""
        feature["detectors"] = []
    return features


# ---------------------------------------------------------------------------
# similarity
# ---------------------------------------------------------------------------

def signature_similarity(left: dict[str, Any], right: dict[str, Any]) -> float:
    if left.get("insn_count", 0) < 6 or right.get("insn_count", 0) < 6:
        return 0.0
    a = left["signature"]
    b = right["signature"]
    if not a or not b:
        return 0.0
    if all(value == MASK32 for value in a) or all(value == MASK32 for value in b):
        return 0.0
    matches = sum(1 for x, y in zip(a, b) if x == y)
    return matches / len(a)


def jaccard(left: Iterable[int], right: Iterable[int]) -> float:
    a = set(left)
    b = set(right)
    if not a and not b:
        return 0.0
    union = a | b
    if not union:
        return 0.0
    return len(a & b) / len(union)


def structure_similarity(left: dict[str, Any], right: dict[str, Any]) -> float:
    """Similar control-flow / access mix, independent of instruction order."""
    keys = ("branches", "calls", "loads", "stores", "fpu", "lq", "sq", "tail_jr")
    left_counts = left["counts"]
    right_counts = right["counts"]
    left_total = max(1, left.get("insn_count", 1))
    right_total = max(1, right.get("insn_count", 1))
    distance = 0.0
    for key in keys:
        a = left_counts.get(key, 0) / left_total
        b = right_counts.get(key, 0) / right_total
        distance += (a - b) ** 2
    distance = math.sqrt(distance / len(keys))
    # Ratios on real functions tend to sit below 0.2; 0.25 is "quite different".
    return max(0.0, min(1.0, 1.0 - distance * 4.0))


def _class_offsets(feature: dict[str, Any]) -> set[int]:
    return set(feature.get("offset_set", set())) - set(feature.get("stack_offset_set", set()))


def similarity(left: dict[str, Any], right: dict[str, Any]) -> float:
    """Blend n-grams with calls, class offsets, constants and access mix.

    A missing component (for example, both functions are leaves with no calls)
    has its weight returned to the n-gram score rather than treated as a zero.
    """
    base = signature_similarity(left, right)
    if base <= 0.0:
        return 0.0
    small = min(left["size"], right["size"])
    large = max(left["size"], right["size"])
    if large and small / large < 0.5:
        base *= 0.65

    components: list[tuple[float, float]] = [(0.58, base)]
    left_calls = left.get("call_set", set())
    right_calls = right.get("call_set", set())
    if left_calls and right_calls:
        components.append((0.16, jaccard(left_calls, right_calls)))
    left_offsets = _class_offsets(left)
    right_offsets = _class_offsets(right)
    if left_offsets and right_offsets:
        components.append((0.12, jaccard(left_offsets, right_offsets)))
    left_constants = left.get("const_set", set())
    right_constants = right.get("const_set", set())
    if left_constants and right_constants:
        components.append((0.07, jaccard(left_constants, right_constants)))
    if left.get("insn_count", 0) >= 6 and right.get("insn_count", 0) >= 6:
        components.append((0.07, structure_similarity(left, right)))

    total_weight = sum(weight for weight, _ in components)
    if total_weight <= 0:
        return 0.0
    value = sum(weight * score for weight, score in components) / total_weight
    return max(0.0, min(1.0, value))


class LSHIndex:
    """Banded MinHash index for 'find a similar verified function'."""

    def __init__(self, items: Iterable[dict[str, Any]], bands: int = 8):
        self.bands = bands
        self.rows = max(1, NHASH // bands)
        self.index: dict[tuple[int, tuple[int, ...]], list[int]] = defaultdict(list)
        self.by_address: dict[int, dict[str, Any]] = {}
        for item in items:
            address = item["address"]
            self.by_address[address] = item
            signature = tuple(item["signature"])
            for band in range(self.bands):
                start = band * self.rows
                key = (band, signature[start:start + self.rows])
                self.index[key].append(address)

    def candidates(self, feature: dict[str, Any]) -> list[dict[str, Any]]:
        signature = tuple(feature["signature"])
        found: set[int] = set()
        for band in range(self.bands):
            start = band * self.rows
            found.update(self.index.get((band, signature[start:start + self.rows]), ()))
        return [self.by_address[address] for address in found]


def nearest_seed(
    feature: dict[str, Any],
    unit_seeds: list[dict[str, Any]],
    lsh: LSHIndex | None,
    global_limit: int = 400,
) -> tuple[float, dict[str, Any] | None, float, dict[str, Any] | None]:
    """(same-unit sim, same-unit seed, global sim, global seed)."""
    unit_best = 0.0
    unit_seed = None
    for seed in unit_seeds:
        value = similarity(feature, seed)
        if value > unit_best:
            unit_best = value
            unit_seed = seed
    global_best = 0.0
    global_seed = None
    if lsh is not None:
        candidates = lsh.candidates(feature)
        if len(candidates) > global_limit:
            candidates = candidates[:global_limit]
        for seed in candidates:
            if unit_seed is not None and seed["address"] == unit_seed["address"]:
                continue
            value = similarity(feature, seed)
            if value > global_best:
                global_best = value
                global_seed = seed
    return unit_best, unit_seed, global_best, global_seed


# ---------------------------------------------------------------------------
# templates / detectors
# ---------------------------------------------------------------------------

BUILTIN_TEMPLATES: list[dict[str, Any]] = [
    {
        "id": "copy16_lq_sq",
        "description": "16-byte lq/sq data copy; retail often materialises the destination with addiu",
        "match": {"has_lq_data": True, "has_sq_data": True},
        "blocked": True,
    },
    {
        "id": "cop2",
        "description": "COP2 / VU0 macro code",
        "match": {"has_cop2": True},
        "blocked": True,
    },
    {
        "id": "gp_dispatcher",
        "description": "GP-relative function-pointer dispatch / indirect tail jump",
        "match": {"has_tail": True, "min_gp_refs": 1},
        "blocked": True,
    },
    {
        "id": "tail_call",
        "description": "Indirect tail call through a register",
        "match": {"has_tail": True},
    },
    {
        "id": "fpu_accum",
        "description": "FPU accumulator chain (mula/madda/madd style)",
        "match": {"has_fpu_accum": True},
    },
    {
        "id": "fpu_math",
        "description": "COP1 floating-point math sequence",
        "match": {"min_fpu": 4},
    },
    {
        "id": "emc_env_state",
        "description": "Emc_env state byte at 0x63c and env pointer at 0x640",
        "match": {"unit": "emc_env_func.cpp", "offsets_any": ["0x63c"]},
    },
    {
        "id": "emf3_work",
        "description": "EMF3 work block referenced through 0x9a0 / 0x9b4..0x9b7",
        "match": {"offsets_any": ["0x9a0", "0x9b4", "0x9b5", "0x9b6", "0x9b7"]},
    },
    {
        "id": "gp_table_lookup",
        "description": "GP-relative byte table lookup, usually a leaf",
        "match": {"min_gp_refs": 1, "max_calls": 0, "size_max": 160},
    },
    {
        "id": "state_leaf",
        "description": "Leaf state machine with byte state and stores",
        "match": {"max_calls": 0, "min_branches": 3, "max_branches": 8,
                  "size_max": 128, "min_stores": 2},
    },
    {
        "id": "wide_init",
        "description": "Wide field-initialisation loop",
        "match": {"min_stores": 8, "size_min": 64, "size_max": 512,
                  "max_calls": 0, "max_branches": 4},
    },
]

# Used only to choose the most informative label for a cluster.  Broad codegen
# labels sort last so a concrete family (Emc_env, EMF3, copy16, ...) wins.
DETECTOR_PRIORITY = [
    "emc_env_state", "emf3_work", "gp_table_lookup", "copy16_lq_sq",
    "cop2", "gp_dispatcher", "fpu_accum", "state_leaf", "wide_init",
    "fpu_math", "tail_call",
]


def load_templates() -> list[dict[str, Any]]:
    templates = [dict(item) for item in BUILTIN_TEMPLATES]
    by_id = {item["id"]: item for item in templates}
    if TEMPLATES_CONFIG.exists():
        try:
            data = json.loads(TEMPLATES_CONFIG.read_text(encoding="utf-8"))
            rows = data.get("templates", data) if isinstance(data, dict) else data
            for row in rows:
                if isinstance(row, dict) and row.get("id"):
                    by_id[row["id"]] = row
        except Exception:
            pass
    return list(by_id.values())


def _as_int(value: Any) -> int:
    return int(str(value), 0) if not isinstance(value, int) else value


def match_template(feature: dict[str, Any], spec: dict[str, Any]) -> bool:
    unit = spec.get("unit")
    if unit:
        units = unit if isinstance(unit, list) else [unit]
        if not any(feature["unit"] == item or feature["unit"].endswith(item) for item in units):
            return False
    size = feature["size"]
    if "size_min" in spec and size < int(spec["size_min"]):
        return False
    if "size_max" in spec and size > int(spec["size_max"]):
        return False
    counts = feature["counts"]
    checks = {
        "min_branches": counts.get("branches", 0),
        "max_branches": counts.get("branches", 0),
        "min_calls": counts.get("calls", 0),
        "max_calls": counts.get("calls", 0),
        "min_stores": counts.get("stores", 0),
        "max_stores": counts.get("stores", 0),
        "min_loads": counts.get("loads", 0),
        "max_loads": counts.get("loads", 0),
        "min_insns": feature["insn_count"],
        "max_insns": feature["insn_count"],
        "min_gp_refs": feature.get("gp_refs", 0),
        "max_gp_refs": feature.get("gp_refs", 0),
        "min_fpu": counts.get("fpu", 0),
        "max_fpu": counts.get("fpu", 0),
    }
    for key, value in checks.items():
        if key not in spec:
            continue
        bound = int(spec[key])
        if key.startswith("min_") and value < bound:
            return False
        if key.startswith("max_") and value > bound:
            return False
    for key in (
        "has_lq", "has_sq", "has_lq_data", "has_sq_data", "has_fpu",
        "has_cop2", "has_tail", "has_gp", "has_fpu_accum", "has_sqrt",
        "has_frame",
    ):
        if key in spec and bool(feature["flags"].get(key)) != bool(spec[key]):
            return False
    if "offsets_any" in spec:
        wanted = {_as_int(item) for item in spec["offsets_any"]}
        if not (wanted & set(feature["offsets"])):
            return False
    if "gp_offsets_any" in spec:
        wanted = {_as_int(item) for item in spec["gp_offsets_any"]}
        if not (wanted & set(feature["gp_offsets"])):
            return False
    if "constants_any" in spec:
        wanted = {_as_int(item) for item in spec["constants_any"]}
        if not (wanted & set(feature["constants"])):
            return False
    if "mnemonics_any" in spec:
        wanted = {str(item) for item in spec["mnemonics_any"]}
        if not (wanted & set(feature["unique_mnemonics"])):
            return False
    if "detectors_any" in spec:
        wanted = {str(item) for item in spec["detectors_any"]}
        if not (wanted & set(feature.get("detectors", []))):
            return False
    return True


def detect(feature: dict[str, Any], templates: list[dict[str, Any]]) -> list[str]:
    found = []
    for template in templates:
        if match_template(feature, template.get("match", {})):
            found.append(template["id"])
    order = {name: index for index, name in enumerate(DETECTOR_PRIORITY)}
    found.sort(key=lambda name: (order.get(name, len(order)), name))
    return found


def template_blocked_map(templates: list[dict[str, Any]]) -> dict[str, bool]:
    return {item["id"]: bool(item.get("blocked")) for item in templates}


def tractability(feature: dict[str, Any], blocked: dict[str, bool]) -> float:
    value = 1.0
    for detector in feature.get("detectors", []):
        if blocked.get(detector):
            value *= BLOCKER_WEIGHTS.get(detector, 0.25)
        elif detector in BLOCKER_WEIGHTS:
            value *= BLOCKER_WEIGHTS[detector]
    counts = feature["counts"]
    if counts.get("calls", 0):
        value *= 0.85
    if feature["size"] > 1024:
        value *= 0.55
    if feature["size"] > 2048:
        value *= 0.6
    if counts.get("branches", 0) > 12:
        value *= 0.7
    if counts.get("fpu", 0) and not feature["flags"].get("has_fpu_accum"):
        value *= 0.8
    return max(0.03, min(1.0, value))


def effort(feature: dict[str, Any]) -> float:
    counts = feature["counts"]
    return (
        1.0
        + feature["size"] / 512.0
        + counts.get("branches", 0) / 6.0
        + counts.get("calls", 0) / 2.0
    )


def priority_score(
    feature: dict[str, Any],
    seed_similarity: float,
    global_similarity: float,
    blocked: dict[str, bool],
) -> float:
    sim = max(seed_similarity, global_similarity * 0.9)
    ease = 1.0 / (1.0 + max(0, feature["size"] - 192) / 256.0)
    bonus = 1.0
    if seed_similarity >= 0.55:
        bonus += 0.35
    if global_similarity >= 0.65:
        bonus += 0.25
    raw = (
        100.0
        * (0.20 + 0.60 * sim)
        * ease
        * bonus
        * tractability(feature, blocked)
        / effort(feature)
    )
    return round(raw, 2)


# ---------------------------------------------------------------------------
# small formatting helpers
# ---------------------------------------------------------------------------

def hex_list(values: Iterable[int], limit: int = 8) -> str:
    out = [fmt_addr(value) for value in list(values)[:limit]]
    if len(list(values)) > limit:
        out.append("...")
    return " ".join(out)


def short_name(feature: dict[str, Any]) -> str:
    name = feature.get("name") or feature.get("symbol") or ""
    return name.split("__")[0] if name else f"FUN_{feature['address']:x}"


def table(headers: list[str], rows: list[list[Any]], widths: list[int] | None = None) -> str:
    if widths is None:
        widths = [len(header) for header in headers]
        for row in rows:
            for index, cell in enumerate(row):
                widths[index] = max(widths[index], len(str(cell)))
    output = []
    output.append("| " + " | ".join(
        str(header).ljust(widths[index]) for index, header in enumerate(headers)
    ) + " |")
    output.append("|" + "|".join("-" * (width + 2) for width in widths) + "|")
    for row in rows:
        output.append("| " + " | ".join(
            str(cell).ljust(widths[index]) for index, cell in enumerate(row)
        ) + " |")
    return "\n".join(output)
