"""Attempt diary for matching work.

One JSONL record per hypothesis, so a person or agent can see what was already
tried on a function and stop repeating it. This is deliberately small; the
compiler/byte gate remains the only judge of a match.

    python -B decomp/tools/attempts.py log --address 0x2aa590 --tool regsearch \
      --hypothesis "swap the table-index operand order" --result CLOSER --diff 2 --of 256
    python -B decomp/tools/attempts.py show --address 0x2aa590
    python -B decomp/tools/attempts.py summary --limit 20
"""

from __future__ import annotations

import argparse
from collections import Counter, defaultdict
from datetime import datetime, timezone
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LOG = ROOT / "decomp" / "build" / "attempts.jsonl"
RESULTS = ("MATCH", "CLOSER", "NO", "BLOCKED", "ERROR")


def normalize(value: str) -> str:
    return re.sub(r"[^a-z0-9]+", " ", value.lower()).strip()


def load():
    if not LOG.is_file():
        return []
    rows = []
    for line in LOG.read_text(encoding="utf-8").splitlines():
        try:
            row = json.loads(line)
        except ValueError:
            continue
        if isinstance(row, dict):
            rows.append(row)
    return rows


def address(value: str) -> str:
    try:
        return f"{int(value, 16):#x}"
    except ValueError:
        raise SystemExit(f"bad address: {value}")


def command_log(args):
    rows = load()
    address = globals()["address"](args.address)
    key = normalize(args.hypothesis)
    similar = [row for row in rows
               if row.get("address") == address and normalize(row.get("hypothesis", "")) == key]
    record = dict(
        time=datetime.now(timezone.utc).isoformat(timespec="seconds"),
        address=address, tool=args.tool, hypothesis=args.hypothesis,
        result=args.result.upper(), diff=args.diff, of=args.of,
        source=args.source or "", compiler=args.compiler or "",
        who=args.who or "", notes=args.notes or "",
    )
    LOG.parent.mkdir(parents=True, exist_ok=True)
    with LOG.open("a", encoding="utf-8") as stream:
        stream.write(json.dumps(record) + "\n")
    print(f"logged {address} {record['result']}")
    if similar:
        print(f"warning: this hypothesis was already tried {len(similar)} time(s) on {address}")
        for row in similar[-3:]:
            print(f"  {row.get('time')}  {row.get('tool')}  {row.get('result')}  {row.get('diff')}")


def command_show(args):
    rows = load()
    if args.address:
        address = globals()["address"](args.address)
        rows = [row for row in rows if row.get("address") == address]
    rows = rows[-args.limit:]
    for row in rows:
        diff = ""
        if row.get("diff") is not None:
            diff = f" diff={row['diff']}"
            if row.get("of") is not None:
                diff += f"/{row['of']}"
        print(f"{row.get('time','?')}  {row.get('address','?'):<10} {row.get('result','?'):<7} "
              f"{row.get('tool','?'):<10}{diff}  {row.get('hypothesis','')}")
    print(f"{len(rows)} record(s)")


def command_summary(args):
    rows = load()
    counts = Counter(row.get("result") for row in rows)
    print("results:", dict(sorted(counts.items())))
    per = defaultdict(list)
    for row in rows:
        per[row.get("address", "?")].append(row)
    ranked = sorted(per.items(), key=lambda item: (-len(item[1]), item[0]))[:args.limit]
    for address, entries in ranked:
        last = entries[-1]
        print(f"{address:<10} {len(entries):>3} attempt(s)  last={last.get('result','?'):<7} "
              f"{last.get('hypothesis','')[:80]}")
    print(f"{len(rows)} record(s) across {len(per)} function(s)")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)
    log = sub.add_parser("log")
    log.add_argument("--address", required=True)
    log.add_argument("--tool", default="manual")
    log.add_argument("--hypothesis", required=True)
    log.add_argument("--result", choices=RESULTS, default="NO")
    log.add_argument("--diff", type=int, default=None)
    log.add_argument("--of", type=int, default=None)
    log.add_argument("--source", default="")
    log.add_argument("--compiler", default="")
    log.add_argument("--who", default="")
    log.add_argument("--notes", default="")
    show = sub.add_parser("show")
    show.add_argument("--address", default=None)
    show.add_argument("--limit", type=int, default=40)
    summary = sub.add_parser("summary")
    summary.add_argument("--limit", type=int, default=20)
    args = parser.parse_args()
    if args.command == "log":
        command_log(args)
    elif args.command == "show":
        command_show(args)
    else:
        command_summary(args)


if __name__ == "__main__":
    main()
