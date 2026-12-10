"""Rank unmatched functions by expected return instead of queue order.

The queue is the missing prioritisation layer: a 256-byte build that is three
words off is worth more per hour than a 90-word build, and a 9.5 KB build that
is three words off is worth far more than either. Inputs are the verified and
assembly manifests, build coverage, the per-function trials, and the retail
range inventory. Nothing is modified.

    python -B decomp/tools/near_queue.py --limit 40
    python -B decomp/tools/near_queue.py --max-bytes 600 --action regsearch
    python -B decomp/tools/near_queue.py --json decomp/build/near-queue.json

Score = expected bytes (size x p(words)) / cost (1 + attempts + size/2 KB).
p is a deliberately conservative prior, not a claim: it only orders work.
"""

from __future__ import annotations

import argparse
import json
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


def address(value) -> int:
    return int(str(value), 16) if not isinstance(value, int) else value


def prior(words):
    if words is None:
        return 0.02
    if words <= 0:
        return 1.0
    if words <= 3:
        return 0.5
    if words <= 5:
        return 0.3
    if words <= 10:
        return 0.12
    if words <= 20:
        return 0.04
    if words <= 50:
        return 0.008
    return 0.0005


def action_for(words, size, attempts, config):
    if words is not None and words <= 0:
        return "register"
    if words is not None and words <= 5:
        if size > 6000:
            return "regsearch/asm"
        return "regsearch"
    if words is not None and words <= 20:
        return "permute"
    if words is not None and words <= 50:
        return "model-near" if attempts < 3 else "manual"
    if words is None:
        if size <= 300:
            return "draft-small"
        if size <= 600:
            return "model-draft"
        return "defer"
    return "unit"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--limit", type=int, default=40)
    parser.add_argument("--min-bytes", type=int, default=0)
    parser.add_argument("--max-bytes", type=int, default=1 << 30)
    parser.add_argument("--action", default=None,
                        help="only rows whose action contains this text")
    parser.add_argument("--max-words", type=int, default=None,
                        help="only rows with a known build at or below this word count")
    parser.add_argument("--json", type=Path, default=BUILD / "near-queue.json")
    args = parser.parse_args()
    if args.limit < 1 or args.min_bytes < 0 or args.min_bytes > args.max_bytes:
        parser.error("invalid limit or byte range")

    verified = {address(row["address"]) for row in
                read_json(DECOMP / "config" / "retail-functions.json", {}).get("functions", [])}
    asm = {address(row["address"]) for row in
           read_json(DECOMP / "config" / "asm-functions.json", {}).get("functions", [])}
    ranges = {address(row["address"]): row for row in
              read_json(BUILD / "retail-functions.json", {}).get("functions", [])}
    coverage = read_json(BUILD / "build-coverage.json", {}).get("functions", {})

    # The best known build is the minimum of the coverage entry and every trial.
    best = {}
    attempts = {}
    best_source = {}
    for key, entry in coverage.items():
        addr = address(key)
        words = entry.get("words")
        source = entry.get("source") or ""
        if RUN.is_dir():
            folder = RUN / entry.get("address", key)
            if not folder.is_dir():
                folder = RUN / key
            for trial_path in folder.glob("trial-*.json"):
                trial = read_json(trial_path, {})
                build = trial.get("best") or {}
                if build.get("words") is None:
                    continue
                attempts[addr] = attempts.get(addr, 0) + 1
                if words is None or build["words"] < words:
                    words = build["words"]
                    source = build.get("source") or source
        best[addr] = words
        best_source[addr] = source

    rows = []
    for addr, entry in coverage.items():
        addr = address(addr)
        if addr in verified or addr in asm:
            continue
        size = int(entry.get("size") or ranges.get(addr, {}).get("size") or 0)
        words = best.get(addr)
        tries = attempts.get(addr, 0)
        p = prior(words)
        if words is None and size > 600:
            p = 0.002
        value = size * p
        cost = 1.0 + 0.5 * tries + size / 2048.0
        config = DECOMP / "config" / "regsearch" / f"{addr:#x}.json"
        permuter = DECOMP / "config" / "permuter" / f"{addr:#x}.json"
        action = action_for(words, size, tries, config.is_file())
        if words is not None and words <= 5 and permuter.is_file():
            action = "permute"
        rows.append(dict(
            address=f"{addr:#x}", size=size,
            symbol=entry.get("symbol") or ranges.get(addr, {}).get("names", ["?"])[0],
            unit=entry.get("unit") or "",
            kind=entry.get("kind") or "build",
            words=words, attempts=tries, score=round(value / cost, 3),
            expected_bytes=round(value, 1), action=action,
            source=best_source.get(addr) or "",
            regsearch=str(config.relative_to(ROOT)) if config.is_file() else "",
            permuter=str(permuter.relative_to(ROOT)) if permuter.is_file() else "",
        ))

    # Functions with no compiling build still matter as draft targets, but low.
    for addr, row in ranges.items():
        if addr in verified or addr in asm or addr in best:
            continue
        size = int(row.get("size") or 0)
        if not args.min_bytes <= size <= args.max_bytes:
            continue
        p = 0.002 if size > 600 else prior(None)
        value = size * p
        cost = 3.0 + size / 2048.0
        action = action_for(None, size, 0, False)
        rows.append(dict(
            address=f"{addr:#x}", size=size,
            symbol=(row.get("names") or ["?"])[0],
            unit=(row.get("compilation_units") or [{}])[0].get("source") or "",
            kind="missing", words=None, attempts=0,
            score=round(value / cost, 3), expected_bytes=round(value, 1),
            action=action, source="", regsearch="", permuter="",
        ))

    rows = [row for row in rows
            if args.min_bytes <= row["size"] <= args.max_bytes
            and (args.action is None or args.action.lower() in row["action"].lower())
            and (args.max_words is None or
                 (row["words"] is not None and row["words"] <= args.max_words))]
    rows.sort(key=lambda row: (-row["score"], row["words"] if row["words"] is not None else 999,
                               -row["size"], row["address"]))
    selected = rows[:args.limit]

    args.json.parent.mkdir(parents=True, exist_ok=True)
    args.json.write_text(json.dumps(dict(
        generated_by="near_queue.py", count=len(rows), selected=len(selected),
        policy="size x p(words) / (1 + 0.5*attempts + size/2048)",
        rows=rows,
    ), indent=2) + "\n", encoding="utf-8")

    print(f"{len(rows)} unmatched functions, showing {len(selected)}; {args.json}")
    print(f"{'score':>9}  {'bytes':>6}  {'words':>5}  {'try':>3}  {'action':<12}  address     symbol")
    for row in selected:
        words = "-" if row["words"] is None else str(row["words"])
        print(f"{row['score']:>9}  {row['size']:>6}  {words:>5}  {row['attempts']:>3}  "
              f"{row['action']:<12}  {row['address']:<10}  {row['symbol'][:58]}")
        if row["regsearch"]:
            print(f"{'':>9}  regsearch: python -B decomp/tools/regsearch.py --target {row['regsearch'].replace(chr(92), '/')}")
        if row["permuter"]:
            print(f"{'':>9}  permute:   python -B decomp/tools/permute.py --target {row['permuter'].replace(chr(92), '/')}")


if __name__ == "__main__":
    main()
