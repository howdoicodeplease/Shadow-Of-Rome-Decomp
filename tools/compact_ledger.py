"""One-time migration: split a results ledger into current verdicts and history.

The early ledgers embedded every attempt (with word-level dumps, diagnostics and
candidate disassembly) plus an accumulated ``attempt_history`` inside each
function entry, which grew the retail ledger to about 1 GB.  The compact ledger
keeps only the current verdict per range (``best`` / ``retained_best`` /
``error``); the attempt records go to a separate JSONL history that routine runs
never read.

Usage:

    python decomp/tools/compact_ledger.py \
        --state decomp/build/retail-functions.results.json \
        --history decomp/build/retail-functions.history.jsonl \
        --archive decomp/build/history/retail-functions.legacy.json.gz
"""

import argparse
import gzip
import json
import shutil
import tempfile
from pathlib import Path

import run_matches as rm


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--state", type=Path, required=True,
                        help="ledger to compact in place")
    parser.add_argument("--history", type=Path, required=True,
                        help="JSONL file receiving the old attempt records")
    parser.add_argument("--archive", type=Path,
                        help="optional gzip archive of the original ledger")
    parser.add_argument("--no-archive", action="store_true",
                        help="delete the original ledger without archiving it")
    args = parser.parse_args()

    before = args.state.stat().st_size
    state = json.loads(args.state.read_text(encoding="utf-8"))
    entries = state.get("functions", [])

    current = {key: value for key, value in state.items() if key != "functions"}
    current["functions"] = [rm.compact_entry(entry) for entry in entries]

    args.history.parent.mkdir(parents=True, exist_ok=True)
    records = 0
    with args.history.open("w", encoding="utf-8") as handle:
        for entry in entries:
            for attempt in entry.get("attempts", []):
                record = {"id": entry["id"], "symbol": entry["symbol"],
                          **rm.attempt_summary(attempt)}
                handle.write(json.dumps(record, separators=(",", ":")) + "\n")
                records += 1
            for summary in entry.get("attempt_history", []):
                record = {"id": entry["id"], "symbol": entry["symbol"], **summary}
                handle.write(json.dumps(record, separators=(",", ":")) + "\n")
                records += 1

    if args.archive and not args.no_archive:
        args.archive.parent.mkdir(parents=True, exist_ok=True)
        with args.state.open("rb") as source, \
                gzip.open(args.archive, "wb", compresslevel=6) as target:
            shutil.copyfileobj(source, target, 1 << 20)

    with tempfile.NamedTemporaryFile(mode="w", encoding="utf-8",
                                     dir=args.state.parent, delete=False) as handle:
        json.dump(current, handle, indent=2)
        temporary = Path(handle.name)
    try:
        temporary.replace(args.state)
    finally:
        temporary.unlink(missing_ok=True)

    after = args.state.stat().st_size
    print(f"current ledger: {before} -> {after} bytes "
          f"({len(entries)} ranges, {records} history records)")


if __name__ == "__main__":
    main()
