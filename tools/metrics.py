"""Report matching metrics for the retail executable, optionally rebuilding first.

Phase 5 metrics: identified functions, functions with recovered source, verified
byte-matching functions, partially matching functions, verified code bytes and
matching percentages by function and by original code bytes, plus the recorded
unresolved toolchain issues.

Without --verify this only reads the existing result ledgers. With --verify it
first rebuilds and re-verifies every function recorded as an exact match in each
manifest (run_matches.py --rebuild), then reports.
With --refresh-manifest, the selected manifest gets a single pass that verifies
all candidates and updates its ledger only if every candidate matches.

State ledgers live in --state-dir as <manifest stem>.results.json, which is the
path run_matches.py must be given with --state for the same manifest.
"""

import argparse
import json
from pathlib import Path
import sys

from dwarf1 import inventory
from match import Elf
import run_matches


def state_path(state_dir, manifest):
    return state_dir / f"{manifest.stem}.results.json"


def discover(elf_path, config_dir):
    """Retail manifests: every JSON in config_dir whose original is this ELF."""
    manifests = []
    for manifest in sorted(Path(config_dir).glob("*.json")):
        try:
            config = json.loads(manifest.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        if not isinstance(config, dict) or "original" not in config:
            continue
        if (manifest.parent / config["original"]).resolve() == elf_path.resolve():
            manifests.append(manifest)
    return manifests


def verify(manifest, state, seconds, attempts, jobs, refresh, entries,
           use_cache=True):
    summary = {}

    def collect(report):
        summary.update({key: report[key] for key in (
            "verified_ranges", "verified_bytes", "builds_started",
            "verification_elapsed_seconds")})
        if refresh:
            entries.update({row["id"]: {
                key: row[key] for key in ("best", "retained_best", "error") if key in row
            } for row in report["functions"]})
            for row in report["functions"]:
                if not row.get("best", {}).get("match"):
                    detail = row.get("error") or next((
                        attempt["error"] for attempt in row.get("attempts", []) if "error" in attempt
                    ), "no candidate matched the retail bytes")
                    summary["error"] = f"{row['symbol']} ({row['id']}): {detail}"
                    break

    try:
        code = run_matches.run(manifest.resolve(), attempts, seconds, not refresh,
                               state.resolve(), jobs=jobs, require_previous=refresh,
                               report_callback=collect, use_cache=use_cache)
    except (OSError, ValueError, KeyError, TypeError) as error:
        return {"status": "error", "error": str(error)}
    return {"status": "verified" if code == 0 else "failed", **summary}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--manifest", action="append", type=Path, default=None,
                        help="retail manifest; repeatable (default: discover in --config-dir)")
    parser.add_argument("--config-dir", type=Path, default=Path("decomp/config"))
    parser.add_argument("--state-dir", type=Path, default=Path("decomp/build"))
    parser.add_argument("--issues", type=Path, default=Path("decomp/config/toolchain-issues.json"))
    parser.add_argument("--verify", action="store_true",
                        help="rebuild and re-verify every currently matching function")
    parser.add_argument("--refresh-manifest", type=Path,
                        help="with --verify, verify every candidate in this manifest and update its ledger on success")
    parser.add_argument("--attempts", type=int, default=5)
    parser.add_argument("--seconds", type=float, default=300.0)
    parser.add_argument("--jobs", type=int, default=8,
                        help="parallel rebuilds during --verify")
    parser.add_argument("--no-cache", action="store_true",
                        help="disable the persistent candidate ELF cache during --verify")
    parser.add_argument("--output", type=Path, help="also write the report to this file")
    args = parser.parse_args()

    elf = Elf(args.elf)
    manifests = args.manifest or discover(args.elf, args.config_dir)
    if not manifests:
        raise ValueError("no retail manifest found for this executable")
    refresh_path = args.refresh_manifest.resolve() if args.refresh_manifest else None
    if refresh_path:
        if not args.verify or refresh_path not in {manifest.resolve() for manifest in manifests}:
            parser.error("--refresh-manifest requires --verify and a selected manifest")
        config = json.loads(refresh_path.read_text(encoding="utf-8"))
        if (refresh_path.parent / config["original"]).resolve() != args.elf.resolve():
            parser.error("--refresh-manifest must reference the supplied executable")

    verification = {}
    refreshed_entries = {}
    if args.verify:
        for manifest in manifests:
            refresh = manifest.resolve() == refresh_path
            if refresh:
                refreshed_entries[manifest] = {}
            verification[str(manifest)] = verify(
                manifest, state_path(args.state_dir, manifest), args.seconds,
                args.attempts, args.jobs, refresh, refreshed_entries.get(manifest),
                use_cache=not args.no_cache)

    reference = inventory(elf) if ".debug" in elf.names else None
    if reference is None:
        raise ValueError("the executable has no DWARF inventory to measure against")
    total = reference["function_ranges"]
    total_bytes = reference["function_range_bytes"]

    functions = []
    covered = []
    for manifest in manifests:
        config = json.loads(manifest.read_text(encoding="utf-8"))
        state = state_path(args.state_dir, manifest)
        entries = refreshed_entries.get(manifest, {})
        if manifest not in refreshed_entries and state.exists():
            saved = json.loads(state.read_text(encoding="utf-8"))
            if saved.get("original_sha256") == elf.sha256:
                entries = {item["id"]: item for item in saved["functions"]}
        for function in config["functions"]:
            identifier = f"{int(function['address'], 0):#x}:{function['size']}"
            entry = entries.get(identifier, {})
            best = entry.get("best") or entry.get("retained_best") or {}
            if best.get("match"):
                status = "verified"
                covered.append((int(function["address"], 0),
                                int(function["address"], 0) + function["size"]))
            elif best:
                status = "partial"
            elif entry.get("error"):
                status = "error"
            else:
                status = "no result"
            functions.append({
                "id": identifier,
                "symbol": function["symbol"],
                "source": function["variants"][0]["source"],
                "status": status,
                "verified_bytes": function["size"] if status == "verified" else 0,
                "best_differing_words": (None if not best or best.get("match")
                                         else best.get("differing_words")),
            })

    merged = 0
    end = 0
    for start, stop in sorted(covered):
        merged += max(0, stop - max(start, end))
        end = max(end, stop)

    issues = []
    if args.issues.exists():
        issues = json.loads(args.issues.read_text(encoding="utf-8")).get("issues", [])

    report = {
        "executable": {"path": str(args.elf), "sha256": elf.sha256,
                       "file_size": len(elf.data)},
        "identified_functions": total,
        "identified_code_bytes": total_bytes,
        "functions_with_recovered_source": len(functions),
        "verified_byte_matching_functions": sum(
            item["status"] == "verified" for item in functions),
        "partially_matching_functions": sum(
            item["status"] == "partial" for item in functions),
        "functions_in_error": sum(item["status"] == "error" for item in functions),
        "verified_code_bytes": merged,
        "verified_function_percent": 100 * sum(
            item["status"] == "verified" for item in functions) / total if total else 0,
        "verified_byte_percent": 100 * merged / total_bytes if total_bytes else 0,
        "source_coverage_function_percent": 100 * len(functions) / total if total else 0,
        "manifests": [str(item) for item in manifests],
        "verification": verification,
        "unresolved_toolchain_issues": [
            {"id": issue["id"], "status": issue["status"], "summary": issue["summary"]}
            for issue in issues
        ],
        "functions": functions,
    }
    text = json.dumps(report, indent=2)
    print(text)
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(text + "\n", encoding="utf-8")
    # A partial is a candidate that was compared and found one or more words
    # short; it was never verified, so it does not make verification fail.
    # Only a recorded exact match that stopped verifying, or a build error,
    # is a failure of this command.
    failed = any(item["status"] == "error" for item in functions)
    failed |= any(item["status"] != "verified" for item in verification.values())
    return 1 if failed else 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, KeyError, TypeError) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
