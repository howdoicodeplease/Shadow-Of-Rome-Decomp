#!/usr/bin/env python3
"""Detect known codegen/source families and explain a single function.

Usage:
    python decomp/tools/template_scan.py scan [--refresh]
    python decomp/tools/template_scan.py explain 0x291fe0

The registry lives in decomp/config/templates.json.  Built-in fallbacks are
defined in family_lib.py.  Labels are hints, not matches; verification remains
metrics.py --verify.
"""

from __future__ import annotations

import argparse
import json
import sys
from collections import Counter
from datetime import datetime, timezone

import family_lib as fl


def _target_features(refresh: bool) -> dict[int, dict]:
    features = fl.load_dataset(refresh=refresh, verbose=True)
    templates = fl.load_templates()
    for feature in features.values():
        feature["detectors"] = fl.detect(feature, templates)
    return features


def _is_target(feature: dict) -> bool:
    return (
        not feature.get("recovered")
        and not feature["unit"].endswith(".s")
        and feature["size"] >= 16
    )


def build_report(features: dict[int, dict], templates: list[dict]) -> dict:
    rows = []
    for template in templates:
        members = [
            feature for feature in features.values()
            if _is_target(feature) and template["id"] in feature["detectors"]
        ]
        members.sort(key=lambda item: (item["size"], item["address"]))
        units = Counter(feature["unit"] for feature in members)
        rows.append({
            "id": template["id"],
            "description": template.get("description", ""),
            "blocked": bool(template.get("blocked")),
            "count": len(members),
            "bytes": sum(feature["size"] for feature in members),
            "units": [
                {"unit": unit, "count": count}
                for unit, count in units.most_common(8)
            ],
            "examples": [
                {
                    "address": fl.fmt_addr(feature["address"]),
                    "size": feature["size"],
                    "unit": feature["unit"],
                    "name": fl.short_name(feature),
                }
                for feature in members[:8]
            ],
        })
    rows.sort(key=lambda item: (-item["bytes"], -item["count"], item["id"]))
    return {
        "generated": datetime.now(timezone.utc).isoformat(timespec="seconds"),
        "targets": sum(1 for feature in features.values() if _is_target(feature)),
        "templates": rows,
    }


def write_markdown(report: dict) -> str:
    lines = [
        "# Template report",
        "",
        f"Generated: `{report['generated']}`",
        "",
        f"Targets scanned: **{report['targets']}** remaining functions.",
        "",
        "Label counts overlap; a function can match more than one family.",
        "",
        "| family | count | bytes | blocked | units | examples |",
        "|---|---:|---:|---|---|---|",
    ]
    for row in report["templates"]:
        units = ", ".join(
            f"{item['unit']} ({item['count']})" for item in row["units"][:3]
        )
        examples = ", ".join(item["address"] for item in row["examples"][:3]) or "-"
        lines.append(
            f"| {row['id']} | {row['count']} | {row['bytes']} | "
            f"{'yes' if row['blocked'] else ''} | {units} | {examples} |"
        )
    lines.append("")
    lines.append("## Descriptions")
    lines.append("")
    for row in report["templates"]:
        lines.append(f"### {row['id']}")
        lines.append("")
        lines.append(row["description"] or "-")
        lines.append("")
        if row["examples"]:
            lines.append("Examples:")
            for item in row["examples"]:
                lines.append(
                    f"- `{item['address']}` {item['name']} ({item['size']} B, "
                    f"{item['unit']})"
                )
            lines.append("")
    return "\n".join(lines)


def cmd_scan(args: argparse.Namespace) -> int:
    features = _target_features(args.refresh)
    templates = fl.load_templates()
    report = build_report(features, templates)
    fl.TEMPLATE_REPORT.write_text(json.dumps(report, indent=1) + "\n", encoding="utf-8")
    (fl.BUILD / "TEMPLATES.md").write_text(write_markdown(report), encoding="utf-8")
    rows = []
    for row in report["templates"]:
        if row["count"] == 0:
            continue
        rows.append([
            row["id"], row["count"], row["bytes"],
            "yes" if row["blocked"] else "", row["description"],
        ])
    print(fl.table(["family", "count", "bytes", "blocked", "note"], rows))
    print(f"\nwrote {fl.TEMPLATE_REPORT}")
    print(f"wrote {fl.BUILD / 'TEMPLATES.md'}")
    return 0


def _nearest_from_report(features: dict[int, dict], address: int) -> dict | None:
    if not fl.REPORT_PATH.exists():
        return None
    report = json.loads(fl.REPORT_PATH.read_text(encoding="utf-8"))
    wanted = fl.fmt_addr(address)
    for item in report.get("next", []):
        if item["address"] == wanted:
            return item
    for unit in report.get("units", []):
        for item in unit.get("recommended", []):
            if item["address"] == wanted:
                return item
    return None


def cmd_explain(args: argparse.Namespace) -> int:
    address = fl.parse_addr(args.address)
    features = _target_features(False)
    feature = features.get(address)
    if feature is None:
        print(f"address not found in the retail range table: {args.address}", file=sys.stderr)
        return 1
    templates = fl.load_templates()
    blocked = fl.template_blocked_map(templates)
    detectors = fl.detect(feature, templates)
    feature["detectors"] = detectors

    print(f"# {fl.fmt_addr(address)} {feature['name']}")
    print(f"unit: {feature['unit']}")
    print(f"symbol: {feature['symbol']}")
    print(f"size: {feature['size']} B, instructions: {feature['insn_count']}")
    print(f"recovered: {feature.get('recovered')} (C: {feature.get('c_recovered')}, "
          f"asm: {feature.get('asm')})")
    if feature.get("source"):
        print(f"source: {feature['source']}")
    print()

    counts = feature["counts"]
    print("## Shape")
    print(", ".join(
        f"{key}={counts.get(key, 0)}"
        for key in ("branches", "calls", "loads", "stores", "fpu", "cop2", "lq", "sq")
    ))
    flags = [key for key, value in feature["flags"].items() if value]
    print(f"flags: {', '.join(flags) or '-'}")
    print(f"gp refs: {feature.get('gp_refs', 0)}")
    print()

    print("## Families")
    if not detectors:
        print("- generic (no detector fired)")
    for detector in detectors:
        row = next((item for item in templates if item["id"] == detector), {})
        print(
            f"- **{detector}**"
            f"{' (blocked)' if blocked.get(detector) else ''}: "
            f"{row.get('description', '')}"
        )
    print()

    report_item = _nearest_from_report(features, address)
    print("## Nearest seeds")
    if report_item and report_item.get("seed"):
        seed = report_item["seed"]
        print(
            f"- {seed['symbol']} `{seed['address']}` "
            f"({seed['source'] or 'source unknown'}) sim {seed['sim']:.3f} "
            f"[{seed['scope']}]"
        )
    else:
        # Fall back to same-unit seeds.
        seeds = [
            item for item in features.values()
            if item.get("c_recovered") and item["unit"] == feature["unit"]
            and item["address"] != address
        ]
        ranked = sorted(
            ((fl.similarity(feature, seed), seed) for seed in seeds),
            key=lambda item: -item[0],
        )[:5]
        for value, seed in ranked:
            print(
                f"- {fl.short_name(seed)} `{fl.fmt_addr(seed['address'])}` "
                f"({seed.get('source', '')}) sim {value:.3f}"
            )
        if not ranked:
            print("- no recovered seed in this unit")
    print()

    print("## Memory offsets")
    offsets = [f"0x{value:x}" for value in feature["offsets"][:24]]
    print(" ".join(offsets) or "-")
    if feature["gp_offsets"]:
        print("gp-relative: " + " ".join(
            f"0x{value:x}" for value in feature["gp_offsets"][:16]
        ))
    if feature["calls"]:
        print("calls: " + " ".join(
            fl.fmt_addr(value) for value in feature["calls"][:16]
        ))
    if feature["constants"]:
        print("constants: " + " ".join(
            f"0x{value:x}" if value >= 0 else f"-0x{-value:x}"
            for value in feature["constants"][:24]
        ))
    print()

    print("## Template examples")
    for detector in detectors:
        examples = [
            item for item in features.values()
            if item.get("c_recovered") and detector in fl.detect(item, templates)
        ][:3]
        for item in examples:
            print(
                f"- {detector}: {fl.short_name(item)} "
                f"`{fl.fmt_addr(item['address'])}` {item.get('source', '')}"
            )
    if not detectors:
        print("- no detector; use similarity and unit seed as the guide")
    print()

    print("## Disassembly")
    elf = fl.Elf(str(fl.ELF_PATH))
    instructions = fl.disassemble(elf, address, feature["size"])
    limit = args.instructions
    for pc, word, text in instructions[:limit]:
        print(f"{pc:08x}  {word:08x}  {text}")
    if len(instructions) > limit:
        print(f"... {len(instructions) - limit} more instructions")
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)

    scan = sub.add_parser("scan", help="group remaining functions by template")
    scan.add_argument("--refresh", action="store_true")
    scan.set_defaults(func=cmd_scan)

    explain = sub.add_parser("explain", help="explain one function")
    explain.add_argument("address")
    explain.add_argument("--instructions", type=int, default=80)
    explain.set_defaults(func=cmd_explain)

    args = parser.parse_args(argv)
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
