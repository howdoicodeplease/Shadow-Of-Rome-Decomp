#!/usr/bin/env python3
"""Cluster remaining retail functions and rank the next targets.

Usage:
    python decomp/tools/family_scan.py scan [--refresh] [--limit-units 12]
    python decomp/tools/family_scan.py next [--limit 30] [--unit NAME]
    python decomp/tools/family_scan.py unit <unit>

The scan writes:
    decomp/build/family-cache.json     static disassembly features
    decomp/build/family-report.json    clusters, scores and recommendations
    decomp/build/FAMILIES.md           human-readable report

Scores are prioritisation hints only.  A candidate is a match only when
metrics.py --verify returns exit 0.
"""

from __future__ import annotations

import argparse
import json
import sys
import time
from collections import Counter, defaultdict
from datetime import datetime, timezone
from pathlib import Path

import family_lib as fl


def _slim(feature: dict, templates: dict[str, bool]) -> dict:
    seed = feature.get("display_seed")
    detectors = list(feature.get("detectors", []))
    if detectors:
        family = detectors[0]
    elif seed is not None:
        family = f"near:{fl.short_name(seed)}"
    else:
        family = "generic"
    return {
        "address": fl.fmt_addr(feature["address"]),
        "size": feature["size"],
        "unit": feature["unit"],
        "symbol": feature["symbol"],
        "name": fl.short_name(feature),
        "score": feature.get("score", 0.0),
        "seed_sim": round(feature.get("seed_sim_display", 0.0), 3),
        "unit_seed_sim": round(feature.get("seed_sim", 0.0), 3),
        "global_sim": round(feature.get("global_sim", 0.0), 3),
        "seed": None if seed is None else {
            "address": fl.fmt_addr(seed["address"]),
            "symbol": fl.short_name(seed),
            "source": seed.get("source", ""),
            "size": seed["size"],
            "sim": round(feature.get("seed_sim_display", 0.0), 3),
            "scope": feature.get("seed_scope", ""),
        },
        "global_seed": None if feature.get("global_seed") is None else {
            "address": fl.fmt_addr(feature["global_seed"]["address"]),
            "symbol": fl.short_name(feature["global_seed"]),
            "source": feature["global_seed"].get("source", ""),
        },
        "detectors": detectors,
        "family": family,
        "blockers": [item for item in detectors if templates.get(item)],
        "branches": feature["counts"].get("branches", 0),
        "calls": feature["counts"].get("calls", 0),
        "stores": feature["counts"].get("stores", 0),
        "insns": feature["insn_count"],
        "tractability": round(feature.get("tractability", 1.0), 3),
        "source": feature.get("source", ""),
    }


class UnionFind:
    def __init__(self, size: int):
        self.parent = list(range(size))

    def find(self, value: int) -> int:
        while self.parent[value] != value:
            self.parent[value] = self.parent[self.parent[value]]
            value = self.parent[value]
        return value

    def union(self, left: int, right: int) -> None:
        left = self.find(left)
        right = self.find(right)
        if left != right:
            self.parent[right] = left


def _cluster_items(items: list[dict], threshold: float) -> list[list[dict]]:
    union = UnionFind(len(items))
    blocked = set(fl.BLOCKED_DETECTORS)
    for index, left in enumerate(items):
        for other in range(index):
            right = items[other]
            small = min(left["size"], right["size"])
            large = max(left["size"], right["size"])
            ratio = small / large if large else 0.0
            if ratio < 0.5:
                continue
            shared = (
                (set(left.get("detectors", [])) & set(right.get("detectors", [])))
                - blocked
            )
            value = fl.similarity(left, right)
            if value >= threshold or (shared and value >= 0.35 and ratio >= 0.6):
                union.union(index, other)
    groups: dict[int, list[dict]] = defaultdict(list)
    for index, item in enumerate(items):
        groups[union.find(index)].append(item)
    return list(groups.values())


def _detector_rank(detector: str) -> int:
    try:
        return fl.DETECTOR_PRIORITY.index(detector)
    except ValueError:
        return len(fl.DETECTOR_PRIORITY)


def _primary_detector(members: list[dict], templates: dict[str, bool]) -> str:
    counter = Counter()
    for member in members:
        for detector in member.get("detectors", []):
            counter[detector] += 1
    if not counter:
        return "generic"
    ranked = sorted(
        counter.items(),
        key=lambda item: (
            _detector_rank(item[0]),
            templates.get(item[0], False),
            -item[1],
            item[0],
        ),
    )
    return ranked[0][0]


def build_report(features: dict[int, dict], threshold: float, limit_units: int) -> dict:
    templates = fl.load_templates()
    blocked_map = fl.template_blocked_map(templates)
    lsh = fl.LSHIndex([
        feature for feature in features.values() if feature.get("c_recovered")
    ])
    by_unit: dict[str, list[dict]] = defaultdict(list)
    for feature in features.values():
        by_unit[feature["unit"]].append(feature)

    units = []
    all_next = []
    skipped_units: list[dict] = []
    excluded_tiny = 0
    excluded_tiny_bytes = 0
    raw_remaining_count = 0
    raw_remaining_bytes = 0
    for unit, items in by_unit.items():
        seeds = [item for item in items if item.get("c_recovered")]
        raw_remaining = [item for item in items if not item.get("recovered")]
        raw_remaining_count += len(raw_remaining)
        raw_remaining_bytes += sum(item["size"] for item in raw_remaining)
        if unit.endswith(".s"):
            if raw_remaining:
                skipped_units.append({
                    "unit": unit,
                    "count": len(raw_remaining),
                    "bytes": sum(item["size"] for item in raw_remaining),
                })
            continue
        remaining = [item for item in raw_remaining if item["size"] >= 16]
        excluded_tiny += len(raw_remaining) - len(remaining)
        excluded_tiny_bytes += sum(
            item["size"] for item in raw_remaining if item["size"] < 16
        )
        if not remaining:
            continue
        for feature in remaining:
            unit_sim, unit_seed, global_sim, global_seed = fl.nearest_seed(
                feature, seeds, lsh
            )
            feature["seed_sim"] = unit_sim
            feature["global_sim"] = global_sim
            feature["unit_seed"] = unit_seed
            feature["global_seed"] = global_seed
            if unit_seed is not None and (
                global_seed is None or unit_sim >= global_sim * 0.95
            ):
                feature["display_seed"] = unit_seed
                feature["seed_scope"] = "unit"
                feature["seed_sim_display"] = unit_sim
            elif global_seed is not None:
                feature["display_seed"] = global_seed
                feature["seed_scope"] = "global"
                feature["seed_sim_display"] = global_sim
            elif unit_seed is not None:
                feature["display_seed"] = unit_seed
                feature["seed_scope"] = "unit"
                feature["seed_sim_display"] = unit_sim
            else:
                feature["display_seed"] = None
                feature["seed_scope"] = ""
                feature["seed_sim_display"] = 0.0
            feature["detectors"] = fl.detect(feature, templates)
            feature["tractability"] = fl.tractability(feature, blocked_map)
            feature["score"] = fl.priority_score(
                feature, unit_sim, global_sim, blocked_map
            )

        groups = _cluster_items(remaining, threshold)
        clusters = []
        for group in groups:
            members = sorted(group, key=lambda item: (-item["score"], item["size"]))
            seed = max(group, key=lambda item: item.get("seed_sim", 0.0))
            display = seed.get("display_seed")
            primary = _primary_detector(group, blocked_map)
            counters = Counter(
                detector for member in group for detector in member.get("detectors", [])
            )
            clusters.append({
                "id": "",
                "primary": primary,
                "detectors": dict(counters),
                "members_count": len(members),
                "bytes": sum(item["size"] for item in group),
                "score": round(max(item["score"] for item in group), 2),
                "blocked": primary in blocked_map and blocked_map[primary],
                "seed": None if display is None else {
                    "address": fl.fmt_addr(display["address"]),
                    "symbol": fl.short_name(display),
                    "source": display.get("source", ""),
                    "size": display["size"],
                },
                "seed_sim": round(seed.get("seed_sim_display", 0.0), 3),
                "members": [_slim(item, blocked_map) for item in members],
            })
        clusters.sort(key=lambda item: (-item["score"], -item["bytes"]))
        for index, cluster in enumerate(clusters, 1):
            cluster["id"] = f"{unit}#{index}"

        recommended = sorted(
            remaining, key=lambda item: (-item["score"], item["size"], item["address"])
        )[:12]
        unit_entry = {
            "unit": unit,
            "verified": len(seeds),
            "remaining": len(remaining),
            "rem_bytes": sum(item["size"] for item in remaining),
            "seeds": [
                {
                    "address": fl.fmt_addr(seed["address"]),
                    "symbol": fl.short_name(seed),
                    "source": seed.get("source", ""),
                    "size": seed["size"],
                }
                for seed in sorted(seeds, key=lambda item: item["address"])
            ],
            "clusters": clusters,
            "recommended": [_slim(item, blocked_map) for item in recommended],
        }
        unit_entry["opportunity"] = round(
            sum(item["score"] for item in unit_entry["recommended"][:12])
            + len(seeds) * 2.0,
            2,
        )
        units.append(unit_entry)
        all_next.extend(remaining)

    units.sort(key=lambda item: (-item["opportunity"], -item["rem_bytes"]))
    all_next.sort(key=lambda item: (-item["score"], item["size"], item["address"]))

    blocked_summary = []
    for template in templates:
        if not template.get("blocked"):
            continue
        matched = [
            feature for feature in all_next
            if template["id"] in feature.get("detectors", [])
        ]
        blocked_summary.append({
            "id": template["id"],
            "description": template.get("description", ""),
            "count": len(matched),
            "bytes": sum(item["size"] for item in matched),
        })
    blocked_summary.sort(key=lambda item: -item["bytes"])

    c_count = sum(1 for feature in features.values() if feature.get("c_recovered"))
    asm_count = sum(1 for feature in features.values() if feature.get("asm"))
    return {
        "generated": datetime.now(timezone.utc).isoformat(timespec="seconds"),
        "threshold": threshold,
        "totals": {
            "features": len(features),
            "c_recovered": c_count,
            "asm": asm_count,
            "remaining": raw_remaining_count,
            "rem_bytes": raw_remaining_bytes,
            "family_targets": len(all_next),
            "family_bytes": sum(item["size"] for item in all_next),
            "units": len(units),
            "excluded_tiny": excluded_tiny,
            "excluded_tiny_bytes": excluded_tiny_bytes,
            "skipped_units": skipped_units,
        },
        "blocked": blocked_summary,
        "units": units,
        "next": [_slim(item, blocked_map) for item in all_next],
    }


def write_markdown(report: dict, limit_units: int, next_count: int) -> str:
    lines = []
    totals = report["totals"]
    lines.append("# Family workbench report")
    lines.append("")
    lines.append(f"Generated: `{report['generated']}`")
    lines.append("")
    lines.append(
        f"Features: **{totals['features']}**; C recovered **{totals['c_recovered']}**; "
        f"assembly **{totals['asm']}**; remaining **{totals['remaining']}** "
        f"({totals['rem_bytes']} bytes)."
    )
    lines.append("")
    lines.append(
        f"Family targets: **{totals['family_targets']}** functions / "
        f"**{totals['family_bytes']}** bytes (>=16 B, excluding `.s` units). "
        f"Excluded tiny: {totals['excluded_tiny']} "
        f"({totals['excluded_tiny_bytes']} B); skipped asm units: "
        f"{len(totals['skipped_units'])}."
    )
    lines.append("")
    lines.append("Scores are prioritisation hints, not matches. A candidate is verified only")
    lines.append("when `metrics.py --verify` returns exit 0.")
    lines.append("")

    lines.append("## Next targets")
    lines.append("")
    rows = []
    for index, item in enumerate(report["next"][:next_count], 1):
        seed = item["seed"]
        seed_text = "-" if not seed else f"{seed['symbol']} ({seed['sim']:.2f})"
        family = item.get("family") or "generic"
        blockers = ",".join(item["blockers"]) or "-"
        rows.append([
            index, item["address"], item["size"], item["unit"],
            item["score"], seed_text, family, blockers,
        ])
    lines.append(fl.table(
        ["#", "address", "size", "unit", "score", "seed (sim)", "family", "blocked"],
        rows,
    ))
    lines.append("")

    lines.append("## Units by opportunity")
    lines.append("")
    rows = []
    for unit in report["units"][:limit_units]:
        best = unit["recommended"][0] if unit["recommended"] else None
        rows.append([
            unit["unit"], unit["verified"], unit["remaining"], unit["rem_bytes"],
            unit.get("opportunity", 0),
            "-" if best is None else f"{best['address']} {best['name']}",
            "-" if best is None else best["score"],
        ])
    lines.append(fl.table(
        ["unit", "verified", "remaining", "bytes", "opportunity",
         "next target", "score"],
        rows,
    ))
    lines.append("")

    lines.append("## Largest remaining units")
    lines.append("")
    rows = []
    for unit in sorted(report["units"], key=lambda item: -item["rem_bytes"])[:10]:
        best = unit["recommended"][0] if unit["recommended"] else None
        rows.append([
            unit["unit"], unit["verified"], unit["remaining"], unit["rem_bytes"],
            "-" if best is None else f"{best['address']} {best['name']}",
        ])
    lines.append(fl.table(
        ["unit", "verified", "remaining", "bytes", "next target"], rows
    ))
    lines.append("")

    lines.append("## Clusters")
    lines.append("")
    for unit in report["units"][:limit_units]:
        if not unit["clusters"]:
            continue
        lines.append(f"### {unit['unit']} — {unit['remaining']} remaining / {unit['rem_bytes']} bytes")
        lines.append("")
        rows = []
        for cluster in unit["clusters"][:8]:
            seed = cluster["seed"]
            seed_text = "-" if not seed else f"{seed['symbol']} ({cluster['seed_sim']:.2f})"
            rows.append([
                cluster["id"], cluster["members_count"], cluster["bytes"],
                cluster["primary"], seed_text, cluster["score"],
                "yes" if cluster["blocked"] else "",
            ])
        lines.append(fl.table(
            ["cluster", "members", "bytes", "family", "seed (sim)", "score", "blocked"],
            rows,
        ))
        lines.append("")
        top_cluster = unit["clusters"][0]
        rows = []
        for member in top_cluster["members"][:8]:
            rows.append([
                member["address"], member["name"], member["size"], member["score"],
                f"{member['seed_sim']:.2f}" if member["seed"] else "-",
                ",".join(member["detectors"]) or "generic",
            ])
        lines.append(f"Largest/highest-score cluster: `{top_cluster['id']}`")
        lines.append("")
        lines.append(fl.table(
            ["address", "name", "size", "score", "sim", "detectors"], rows
        ))
        lines.append("")

    lines.append("## Blocked families")
    lines.append("")
    rows = [
        [item["id"], item["count"], item["bytes"], item["description"]]
        for item in report["blocked"]
    ]
    lines.append(fl.table(["family", "count", "bytes", "note"], rows))
    lines.append("")
    return "\n".join(lines)


def cmd_scan(args: argparse.Namespace) -> int:
    features = fl.load_dataset(refresh=args.refresh, verbose=True)
    started = time.time()
    report = build_report(features, args.threshold, args.limit_units)
    fl.REPORT_PATH.write_text(json.dumps(report, indent=1) + "\n", encoding="utf-8")
    markdown = write_markdown(report, args.limit_units, args.next)
    (fl.BUILD / "FAMILIES.md").write_text(markdown, encoding="utf-8")
    print(
        f"remaining {report['totals']['remaining']} functions / "
        f"{report['totals']['rem_bytes']} bytes; family targets "
        f"{report['totals']['family_targets']} / "
        f"{report['totals']['family_bytes']} bytes; "
        f"{report['totals']['units']} units; "
        f"{time.time() - started:.1f}s clustering"
    )
    print(f"wrote {fl.REPORT_PATH}")
    print(f"wrote {fl.BUILD / 'FAMILIES.md'}")
    return 0


def _ensure_report() -> dict:
    if not fl.REPORT_PATH.exists():
        print("family report missing; run: python decomp/tools/family_scan.py scan")
        raise SystemExit(1)
    return json.loads(fl.REPORT_PATH.read_text(encoding="utf-8"))


def _matches_unit(item: dict, unit: str | None) -> bool:
    if not unit:
        return True
    return item["unit"] == unit or unit in item["unit"]


def cmd_next(args: argparse.Namespace) -> int:
    report = _ensure_report()
    rows = []
    for item in report["next"]:
        if not _matches_unit(item, args.unit):
            continue
        if item["score"] < args.min_score:
            continue
        if item["size"] < args.min_size:
            continue
        if args.max_size and item["size"] > args.max_size:
            continue
        if args.exclude_blocked and item["blockers"]:
            continue
        rows.append(item)
        if len(rows) >= args.limit:
            break
    if args.json:
        print(json.dumps(rows, indent=1))
        return 0
    table_rows = []
    for index, item in enumerate(rows, 1):
        seed = item["seed"]
        seed_text = "-" if not seed else f"{seed['symbol']} ({seed['sim']:.2f})"
        table_rows.append([
            index, item["address"], item["size"], item["unit"], item["score"],
            seed_text, item.get("family") or "generic",
            ",".join(item["blockers"]) or "-",
        ])
    print(fl.table(
        ["#", "address", "size", "unit", "score", "seed (sim)", "family", "blocked"],
        table_rows,
    ))
    return 0


def cmd_unit(args: argparse.Namespace) -> int:
    report = _ensure_report()
    matches = [
        unit for unit in report["units"]
        if unit["unit"] == args.unit or args.unit in unit["unit"]
    ]
    if not matches:
        print(f"unit not found: {args.unit}", file=sys.stderr)
        return 1
    for unit in matches[:1]:
        print(f"# {unit['unit']}")
        print(f"verified {unit['verified']} / remaining {unit['remaining']} / "
              f"{unit['rem_bytes']} bytes")
        print("\nSeeds:")
        for seed in unit["seeds"][:20]:
            print(f"  {seed['address']} {seed['symbol']} {seed['size']}B {seed['source']}")
        print("\nRecommended:")
        rows = []
        for item in unit["recommended"][:args.limit]:
            seed = item["seed"]
            seed_text = "-" if not seed else f"{seed['symbol']} ({seed['sim']:.2f})"
            rows.append([
                item["address"], item["name"], item["size"], item["score"],
                seed_text, item.get("family") or "generic",
                ",".join(item["blockers"]) or "-",
            ])
        print(fl.table(
            ["address", "name", "size", "score", "seed (sim)", "family", "blocked"],
            rows,
        ))
        print("\nTop clusters:")
        rows = []
        for cluster in unit["clusters"][:10]:
            seed = cluster["seed"]
            seed_text = "-" if not seed else f"{seed['symbol']} ({cluster['seed_sim']:.2f})"
            rows.append([
                cluster["id"], cluster["members_count"], cluster["bytes"],
                cluster["primary"], seed_text, cluster["score"],
            ])
        print(fl.table(
            ["cluster", "members", "bytes", "family", "seed (sim)", "score"], rows
        ))
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)

    scan = sub.add_parser("scan", help="build features, clusters and the report")
    scan.add_argument("--refresh", action="store_true", help="rebuild the feature cache")
    scan.add_argument("--threshold", type=float, default=0.60,
                      help="cluster similarity threshold (default 0.60)")
    scan.add_argument("--limit-units", type=int, default=12,
                      help="units shown in FAMILIES.md (default 12)")
    scan.add_argument("--next", type=int, default=30,
                      help="next targets shown in FAMILIES.md (default 30)")
    scan.set_defaults(func=cmd_scan)

    nxt = sub.add_parser("next", help="print ranked next targets")
    nxt.add_argument("--limit", type=int, default=30)
    nxt.add_argument("--unit", default=None)
    nxt.add_argument("--min-score", type=float, default=0.0)
    nxt.add_argument("--min-size", type=int, default=16)
    nxt.add_argument("--max-size", type=int, default=0)
    nxt.add_argument("--exclude-blocked", action="store_true")
    nxt.add_argument("--json", action="store_true")
    nxt.set_defaults(func=cmd_next)

    unit = sub.add_parser("unit", help="show one unit summary")
    unit.add_argument("unit")
    unit.add_argument("--limit", type=int, default=15)
    unit.set_defaults(func=cmd_unit)

    args = parser.parse_args(argv)
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
