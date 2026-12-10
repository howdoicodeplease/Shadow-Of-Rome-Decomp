#!/usr/bin/env python3
"""Per-unit ladder, offset hints and callee readiness.

Usage:
    python decomp/tools/unit_report.py --list
    python decomp/tools/unit_report.py --unit c_emnpc_core.cpp
    python decomp/tools/unit_report.py --unit c_emnpc_core.cpp --top 40

This reads decomp/build/family-report.json (written by family_scan.py) and the
feature cache.  It never edits the manifest; verification remains metrics.py.
"""

from __future__ import annotations

import argparse
import json
import sys
from collections import Counter, defaultdict
from pathlib import Path

import family_lib as fl


def _load_report() -> dict:
    if not fl.REPORT_PATH.exists():
        print("family report missing; run: python decomp/tools/family_scan.py scan", file=sys.stderr)
        raise SystemExit(1)
    return json.loads(fl.REPORT_PATH.read_text(encoding="utf-8"))


def _resolve_unit(report: dict, name: str) -> list[dict]:
    wanted = name.lower()
    matches = []
    for unit in report["units"]:
        full = unit["unit"].lower()
        stem = Path(full).stem
        if full == wanted or stem == wanted or wanted in full:
            matches.append(unit)
    return matches


def _unit_map(unit: dict) -> dict[str, dict]:
    result = {}
    for item in unit.get("recommended", []):
        result[item["address"]] = item
    for cluster in unit.get("clusters", []):
        for item in cluster.get("members", []):
            result[item["address"]] = item
    return result


def _seed_features(features: dict[int, dict], unit_name: str) -> list[dict]:
    return [
        feature for feature in features.values()
        if feature.get("c_recovered") and feature["unit"] == unit_name
    ]


def _known_offsets(seeds: list[dict]) -> dict[tuple[int, int], dict]:
    known: dict[tuple[int, int], dict] = defaultdict(
        lambda: {"count": 0, "seeds": []}
    )
    for seed in seeds:
        for offset, base, width, is_store in seed.get("mem_refs", []):
            if base in (28, 29):
                continue
            key = (offset, width)
            known[key]["count"] += 1
            known[key]["seeds"].append(seed)
    return dict(known)


def _callee_status(
    feature: dict,
    features: dict[int, dict],
    unit_name: str,
) -> tuple[int, int, list[str]]:
    in_unit = [
        call for call in feature.get("calls", [])
        if call in features and features[call]["unit"] == unit_name
    ]
    ready = [
        call for call in in_unit if features[call].get("recovered")
    ]
    blocked = [
        fl.fmt_addr(call) for call in in_unit if not features[call].get("recovered")
    ]
    return len(ready), len(in_unit), blocked


def _fmt_offsets(keys: list[tuple[int, int]], limit: int = 4) -> str:
    parts = [
        f"{'0x%x' % offset}/{width}"
        for offset, width in sorted(keys)[:limit]
    ]
    if len(keys) > limit:
        parts.append("...")
    return " ".join(parts) or "-"


def cmd_list(args: argparse.Namespace) -> int:
    report = _load_report()
    units = list(report["units"])
    if args.sort == "bytes":
        units.sort(key=lambda item: (-item["rem_bytes"], item["unit"]))
    elif args.sort == "remaining":
        units.sort(key=lambda item: (-item["remaining"], item["unit"]))
    rows = []
    for unit in units[:args.limit]:
        best = unit["recommended"][0] if unit["recommended"] else None
        rows.append([
            unit["unit"], unit["verified"], unit["remaining"], unit["rem_bytes"],
            unit.get("opportunity", 0),
            "-" if best is None else f"{best['address']} {best['name']}",
            "-" if best is None else best["score"],
        ])
    print(fl.table(
        ["unit", "verified", "remaining", "bytes", "opportunity",
         "next target", "score"],
        rows,
    ))
    return 0


def cmd_unit(args: argparse.Namespace) -> int:
    report = _load_report()
    matches = _resolve_unit(report, args.unit)
    if not matches:
        print(f"unit not found: {args.unit}", file=sys.stderr)
        return 1
    if len(matches) > 1 and not any(item["unit"].lower() == args.unit.lower() for item in matches):
        print("ambiguous unit; matches:", file=sys.stderr)
        for item in matches[:12]:
            print(f"  {item['unit']}", file=sys.stderr)
        return 1
    unit = next(
        (item for item in matches if item["unit"].lower() == args.unit.lower()),
        matches[0],
    )
    unit_name = unit["unit"]

    features = fl.load_dataset(False)
    report_items = _unit_map(unit)
    seeds = _seed_features(features, unit_name)
    known = _known_offsets(seeds)

    print(f"# {unit_name}")
    print()
    print(f"verified seeds: **{unit['verified']}**; "
          f"remaining: **{unit['remaining']}**; "
          f"bytes: **{unit['rem_bytes']}**; "
          f"opportunity: **{unit.get('opportunity', 0)}**")
    print()

    print("## Seeds")
    print()
    rows = []
    for seed in sorted(seeds, key=lambda item: item["address"])[:args.top]:
        rows.append([
            fl.fmt_addr(seed["address"]), fl.short_name(seed),
            seed["size"], seed.get("source", ""),
        ])
    if rows:
        print(fl.table(["address", "name", "size", "source"], rows))
    else:
        print("No verified C seed in this unit.  Cross-unit similarity still applies.")
    print()

    if known:
        print("## Class offsets seen in verified functions")
        print()
        rows = []
        for (offset, width), info in sorted(
            known.items(), key=lambda item: (-item[1]["count"], item[0])
        )[:args.offsets]:
            examples = []
            seen = set()
            for seed in info["seeds"]:
                if seed["address"] in seen:
                    continue
                seen.add(seed["address"])
                examples.append(fl.short_name(seed))
                if len(examples) >= 2:
                    break
            rows.append([f"0x{offset:x}", width, info["count"], ", ".join(examples)])
        print(fl.table(["offset", "width", "seen", "examples"], rows))
        print()
        print("Treat these as layout hints, not proof: the same offset can belong to "
              "different classes.")
        print()

    # Ladder.  Prefer functions whose in-unit callees are already recovered.
    ladder = []
    for feature in features.values():
        if feature.get("recovered") or feature["unit"] != unit_name:
            continue
        if feature["size"] < 16:
            continue
        item = report_items.get(fl.fmt_addr(feature["address"]), {})
        ready, total, blocked = _callee_status(feature, features, unit_name)
        matched = [
            key for key in known
            if key in {(offset, width) for offset, base, width, _ in feature.get("mem_refs", [])
                       if base not in (28, 29)}
        ]
        score = item.get("score", 0.0)
        ladder.append({
            "feature": feature,
            "item": item,
            "ready": ready,
            "total": total,
            "blocked_callees": blocked,
            "matched": matched,
            "ladder": score + (12.0 if total and ready == total else 0.0)
                      - feature["size"] / 100.0,
        })
    ladder.sort(key=lambda entry: (-entry["ladder"], entry["feature"]["size"]))
    print(f"## Ladder (top {args.top})")
    print()
    rows = []
    for entry in ladder[:args.top]:
        fe = entry["feature"]
        item = entry["item"]
        callees = "-"
        if entry["total"]:
            callees = f"{entry['ready']}/{entry['total']}"
        rows.append([
            fl.fmt_addr(fe["address"]), fl.short_name(fe), fe["size"],
            item.get("score", 0.0),
            f"{item.get('seed_sim', 0.0):.2f}" if item.get("seed") else "-",
            callees,
            ",".join(item.get("detectors", [])) or "generic",
            _fmt_offsets(entry["matched"]),
        ])
    print(fl.table(
        ["address", "name", "size", "score", "sim", "callees", "detectors",
         "known offsets"], rows
    ))
    print()

    ready_now = [
        entry for entry in ladder
        if entry["total"] == 0 or entry["ready"] == entry["total"]
    ]
    if ready_now:
        print("### Start here (all in-unit callees recovered)")
        print()
        rows = []
        for entry in ready_now[:10]:
            fe = entry["feature"]
            item = entry["item"]
            rows.append([
                fl.fmt_addr(fe["address"]), fl.short_name(fe), fe["size"],
                item.get("score", 0.0),
                ",".join(item.get("detectors", [])) or "generic",
            ])
        print(fl.table(["address", "name", "size", "score", "detectors"], rows))
        print()

    print("## Clusters")
    print()
    rows = []
    for cluster in unit["clusters"][:12]:
        seed = cluster["seed"]
        seed_text = "-" if not seed else f"{seed['symbol']} ({cluster['seed_sim']:.2f})"
        rows.append([
            cluster["id"], cluster["members_count"], cluster["bytes"],
            cluster["primary"], seed_text, cluster["score"],
            "yes" if cluster["blocked"] else "",
        ])
    print(fl.table(
        ["cluster", "members", "bytes", "family", "seed (sim)", "score", "blocked"],
        rows,
    ))
    print()

    if args.json:
        payload = {
            "unit": unit_name,
            "verified": unit["verified"],
            "remaining": unit["remaining"],
            "rem_bytes": unit["rem_bytes"],
            "opportunity": unit.get("opportunity", 0),
            "known_offsets": [
                {
                    "offset": offset,
                    "width": width,
                    "count": info["count"],
                    "examples": [
                        fl.short_name(seed)
                        for seed in info["seeds"][:2]
                    ],
                }
                for (offset, width), info in known.items()
            ],
            "ladder": [
                {
                    "address": fl.fmt_addr(entry["feature"]["address"]),
                    "name": fl.short_name(entry["feature"]),
                    "size": entry["feature"]["size"],
                    "score": entry["item"].get("score", 0.0),
                    "ready_callees": entry["ready"],
                    "total_callees": entry["total"],
                    "unverified_callees": entry["blocked_callees"],
                    "matched_offsets": [
                        {"offset": offset, "width": width}
                        for offset, width in entry["matched"]
                    ],
                }
                for entry in ladder
            ],
        }
        print(json.dumps(payload, indent=1))
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--list", action="store_true", help="list units")
    parser.add_argument("--unit", help="unit name or unique substring")
    parser.add_argument("--top", type=int, default=25)
    parser.add_argument("--offsets", type=int, default=20)
    parser.add_argument("--sort", choices=("opportunity", "bytes", "remaining"),
                        default="opportunity")
    parser.add_argument("--limit", type=int, default=30,
                        help="units shown by --list")
    parser.add_argument("--json", action="store_true",
                        help="append the unit ladder as JSON")
    args = parser.parse_args(argv)
    if args.list:
        return cmd_list(args)
    if args.unit:
        return cmd_unit(args)
    parser.print_help()
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
