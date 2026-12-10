"""Rank translation units for near-first, unit-first coverage work.

Function-level near misses are useful, but a unit is the unit of consistency:
types, globals and neighbouring functions reinforce one another. This tool
aggregates the same evidence as `near_queue.py` by translation unit and ranks
the units by near-exact bytes first, then by remaining bytes.

    python -B decomp/tools/unit_queue.py --limit 30
    python -B decomp/tools/unit_queue.py --min-remaining 4096 --json decomp/build/unit-queue.json
"""

from __future__ import annotations

import argparse
import json
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DECOMP = ROOT / "decomp"
BUILD = DECOMP / "build"
RUN = BUILD / "local-decomp-sweep"


def read_json(path: Path, default):
    try:
        return json.loads(path.read_text(encoding="utf-8-sig"))
    except (OSError, ValueError):
        return default


def address(value):
    return int(str(value), 16) if not isinstance(value, int) else value


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--limit", type=int, default=30)
    parser.add_argument("--min-remaining", type=int, default=0)
    parser.add_argument("--json", type=Path, default=BUILD / "unit-queue.json")
    args = parser.parse_args()
    if args.limit < 1 or args.min_remaining < 0:
        parser.error("invalid limit or min-remaining")

    verified = {address(row["address"]) for row in
                read_json(DECOMP / "config" / "retail-functions.json", {}).get("functions", [])}
    asm = {address(row["address"]) for row in
           read_json(DECOMP / "config" / "asm-functions.json", {}).get("functions", [])}
    ranges = {address(row["address"]): row for row in
              read_json(BUILD / "retail-functions.json", {}).get("functions", [])}
    coverage = read_json(BUILD / "build-coverage.json", {}).get("functions", {})
    best = {}
    for key, entry in coverage.items():
        addr = address(key)
        words = entry.get("words")
        folder = RUN / entry.get("address", key)
        if not folder.is_dir():
            folder = RUN / key
        for trial_path in folder.glob("trial-*.json"):
            trial = read_json(trial_path, {})
            build = trial.get("best") or {}
            if build.get("words") is None:
                continue
            if words is None or build["words"] < words:
                words = build["words"]
        best[addr] = words

    units = defaultdict(lambda: dict(
        name="", functions=0, bytes=0, verified=0, verified_bytes=0,
        asm=0, asm_bytes=0, builds=0, missing=0, near_functions=0,
        near_bytes=0, near_words=[],
    ))
    for addr, row in ranges.items():
        unit_name = (row.get("compilation_units") or [{}])[0].get("source") or "(unknown)"
        unit = units[unit_name]
        unit["name"] = unit_name
        unit["functions"] += 1
        unit["bytes"] += int(row.get("size") or 0)
        if addr in verified:
            unit["verified"] += 1
            unit["verified_bytes"] += int(row.get("size") or 0)
        elif addr in asm:
            unit["asm"] += 1
            unit["asm_bytes"] += int(row.get("size") or 0)
        else:
            if addr in best:
                unit["builds"] += 1
                words = best[addr]
                if words is not None and words <= 20:
                    unit["near_functions"] += 1
                    unit["near_bytes"] += int(row.get("size") or 0)
                    unit["near_words"].append(words)
            else:
                unit["missing"] += 1

    rows = []
    for unit in units.values():
        unit["remaining_bytes"] = unit["bytes"] - unit["verified_bytes"] - unit["asm_bytes"]
        unit["remaining_functions"] = unit["functions"] - unit["verified"] - unit["asm"]
        if unit["remaining_bytes"] < args.min_remaining:
            continue
        unit["score"] = round(unit["near_bytes"] * 2 + unit["remaining_bytes"] * 0.05, 1)
        unit["near_words"].sort()
        rows.append(unit)
    rows.sort(key=lambda unit: (-unit["score"], -unit["near_bytes"],
                                -unit["remaining_bytes"], unit["name"]))
    selected = rows[:args.limit]

    args.json.parent.mkdir(parents=True, exist_ok=True)
    args.json.write_text(json.dumps(dict(
        generated_by="unit_queue.py", count=len(rows), selected=len(selected),
        policy="near_bytes*2 + remaining_bytes*0.05", rows=rows,
    ), indent=2) + "\n", encoding="utf-8")

    print(f"{len(rows)} units, showing {len(selected)}; {args.json}")
    print(f"{'score':>8}  {'near':>6}  {'near#':>5}  {'left':>7}  {'left#':>5}  unit")
    for unit in selected:
        print(f"{unit['score']:>8}  {unit['near_bytes']:>6}  {unit['near_functions']:>5}  "
              f"{unit['remaining_bytes']:>7}  {unit['remaining_functions']:>5}  {unit['name']}")


if __name__ == "__main__":
    main()
