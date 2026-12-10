"""Build and compare candidate variants from a local JSON manifest."""

import argparse
import concurrent.futures
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import threading
import time

from dwarf1 import inventory
from match import Elf, compare


def dependency_hashes(root, variant):
    inputs = variant.get("inputs", [])
    if not isinstance(inputs, list) or not all(isinstance(item, str) for item in inputs):
        raise ValueError("inputs must be an array of file paths")
    if len(inputs) != len(set(inputs)):
        raise ValueError("inputs must not contain duplicate paths")
    return {item: hashlib.sha256((root / item).read_bytes()).hexdigest() for item in inputs}


def build(root, source, digest, dependencies, variant, command, timeout):
    with tempfile.TemporaryDirectory(prefix="match-") as folder:
        output = Path(folder) / "candidate.elf"
        arguments = [
            argument.replace("{source}", str(source)).replace("{output}", str(output))
            for argument in command
        ]
        try:
            process = subprocess.run(
                arguments, cwd=root, timeout=timeout, capture_output=True,
                text=True, errors="replace",
            )
            if process.returncode:
                return {"error": f"build exited {process.returncode}",
                        "diagnostics": (process.stdout + process.stderr)[-4000:]}
            if hashlib.sha256(source.read_bytes()).hexdigest() != digest:
                return {"error": "source changed during build"}
            if dependency_hashes(root, variant) != dependencies:
                return {"error": "declared build input changed during build"}
            return Elf(output)
        except subprocess.TimeoutExpired:
            return {"error": "build timed out"}
        except (ValueError, OSError, IndexError, struct.error) as error:
            return {"error": str(error)}


CACHE_LOCK = threading.Lock()


def evaluate(root, variant, timeout, original, address, size, symbol, cache, objdump, deadline,
             align, max_diffs, cache_dir=None):
    source = (root / variant["source"]).resolve()
    digest = hashlib.sha256(source.read_bytes()).hexdigest()
    dependencies = dependency_hashes(root, variant)
    command = variant["command"]
    if not isinstance(command, list) or not command or not all(
        isinstance(argument, str) for argument in command
    ):
        raise ValueError("command must be a nonempty array of argument strings")
    key = (source, digest, tuple(command), tuple(sorted(dependencies.items())))
    cache_file = None
    if cache_dir is not None:
        material = json.dumps({
            "source": str(source), "source_sha256": digest,
            "command": command,
            "dependencies": sorted(dependencies.items()),
        }, sort_keys=True).encode()
        cache_file = Path(cache_dir) / (hashlib.sha256(material).hexdigest() + ".elf")
    with CACHE_LOCK:
        reused = key in cache
        cached = cache.get(key)
    if not reused and cache_file is not None and cache_file.is_file():
        try:
            cached = Elf(str(cache_file))
        except (OSError, ValueError, IndexError, struct.error):
            cached = None
            cache_file.unlink(missing_ok=True)
        if cached is not None:
            with CACHE_LOCK:
                cache.setdefault(key, cached)
            reused = True
    build_seconds = 0.0
    if not reused:
        started = time.perf_counter()
        result = build(root, source, digest, dependencies, variant, command, timeout)
        build_seconds = time.perf_counter() - started
        if isinstance(result, dict):
            return {**result, "source_sha256": digest, "build_reused": False,
                    "build_seconds": build_seconds, "dependency_sha256": dependencies}
        if cache_file is not None:
            temporary = None
            try:
                cache_file.parent.mkdir(parents=True, exist_ok=True)
                temporary = cache_file.with_suffix(".tmp")
                temporary.write_bytes(result.data)
                temporary.replace(cache_file)
            except OSError:
                if temporary is not None:
                    temporary.unlink(missing_ok=True)
        with CACHE_LOCK:
            cache.setdefault(key, result)
            cached = cache[key]
    started = time.perf_counter()
    try:
        result = compare(original, cached, address, size, symbol, objdump,
                         diagnostic_deadline=deadline, align=align, max_diffs=max_diffs)
    except (ValueError, IndexError, struct.error) as error:
        result = {"error": str(error)}
    return {
        "source_sha256": digest, "build_reused": reused, "build_seconds": build_seconds,
        "dependency_sha256": dependencies,
        "comparison_seconds": time.perf_counter() - started, **result,
    }


def merged_size(ranges):
    end = total = 0
    for start, stop in sorted(ranges):
        total += max(0, stop - max(start, end))
        end = max(end, stop)
    return total


def saved_result(entry):
    return entry.get("retained_best") or entry.get("best") or {}


def difference_count(result):
    if "differing_words" in result:
        return result["differing_words"]
    return len(result["word_differences"])


def score(result):
    return not result["match"], difference_count(result)


def inputs_match(root, result):
    try:
        variant = result["variant"]
        source = root / variant["source"]
        return (hashlib.sha256(source.read_bytes()).hexdigest() == result["source_sha256"]
                and dependency_hashes(root, variant) == result.get("dependency_sha256", {}))
    except OSError:
        return False


def attempt_summary(attempt):
    result = {
        "variant": attempt["variant"],
        "source_sha256": attempt.get("source_sha256"),
    }
    if attempt.get("dependency_sha256"):
        result["dependency_sha256"] = attempt["dependency_sha256"]
    if "match" in attempt:
        result["outcome"] = "exact" if attempt["match"] else "mismatch"
        result["differing_words"] = difference_count(attempt)
        result["candidate_function_sha256"] = attempt["candidate_function_sha256"]
    else:
        result["outcome"] = "error"
        result["error"] = attempt["error"]
    if "build_seconds" in attempt:
        result["build_seconds"] = attempt["build_seconds"]
    return result


def compact_attempt(attempt):
    """A persisted attempt: enough to re-verify and score, without code dumps."""
    result = {
        "variant": attempt["variant"],
        "source_sha256": attempt.get("source_sha256"),
    }
    if attempt.get("dependency_sha256"):
        result["dependency_sha256"] = attempt["dependency_sha256"]
    if "match" in attempt:
        result["match"] = bool(attempt["match"])
        result["differing_words"] = difference_count(attempt)
        if attempt.get("candidate_function_sha256"):
            result["candidate_function_sha256"] = attempt["candidate_function_sha256"]
    else:
        result["match"] = False
        result["error"] = attempt.get("error", "unknown build error")
    for key in ("build_seconds", "build_reused", "comparison_seconds"):
        if key in attempt:
            result[key] = attempt[key]
    return result


def compact_entry(entry):
    """Persist only the current verdict for one range, not its run history."""
    row = {"id": entry["id"], "symbol": entry["symbol"]}
    if "best" in entry:
        row["best"] = compact_attempt(entry["best"])
    if "retained_best" in entry:
        row["retained_best"] = compact_attempt(entry["retained_best"])
    if "error" in entry:
        row["error"] = entry["error"]
    return row


def run(manifest, limit, seconds, rebuild, state_path=None, objdump=None, align=False,
        max_diffs=None, jobs=1, require_previous=False, report_callback=None,
        history_path=None, cache_dir=None, use_cache=True):
    root = manifest.parent
    if not use_cache:
        cache_dir = None
    elif cache_dir is None:
        cache_dir = root.parent / "build" / "build-cache"
    config = json.loads(manifest.read_text(encoding="utf-8"))
    original_path = (root / config["original"]).resolve()
    original = Elf(original_path)
    if original.sha256 != config["sha256"].lower():
        raise ValueError("original ELF SHA-256 differs from the manifest")
    functions = config["functions"]
    reference = inventory(original) if ".debug" in original.names else None
    known = {
        (int(item["address"], 0), item["size"])
        for item in reference["functions"]
    } if reference else None
    state_path = state_path or manifest.with_suffix(".results.json")
    if state_path in (manifest, original_path):
        raise ValueError("result ledger must be separate from the manifest and original ELF")
    configured = set()
    targets = []
    for function in functions:
        address, size = int(function["address"], 0), function["size"]
        identifier = f"{address:#x}:{size}"
        if identifier in configured:
            raise ValueError(f"duplicate function range {identifier}")
        configured.add(identifier)
        if known is not None and (address, size) not in known:
            raise ValueError(f"{identifier} is absent from the reference DWARF inventory")
        original.code(address, size)
        for variant in function["variants"]:
            inputs = [variant["source"], *variant.get("inputs", [])]
            if any((root / item).resolve() == state_path for item in inputs):
                raise ValueError("result ledger must be separate from candidate build inputs")
        targets.append((identifier, address, size, function))
    saved_entries = {}
    if state_path.exists():
        state = json.loads(state_path.read_text(encoding="utf-8"))
        if state["original_sha256"] == original.sha256:
            saved_entries = {entry["id"]: entry for entry in state["functions"]}
    previous = {}
    if rebuild or require_previous:
        previous = {entry["id"]: entry for entry in saved_entries.values()
                    if saved_result(entry).get("match")}
        if rebuild and not previous:
            raise ValueError("saved results contain no exact matches to rebuild")
    if previous.keys() - configured:
        raise ValueError("a previously verified range is absent from the manifest")

    started = time.perf_counter()
    deadline = time.monotonic() + seconds
    entries = []
    failure = False
    verified = []
    cache = {}

    def process(identifier, address, size, function):
        entry = {"id": identifier, "symbol": function["symbol"], "attempts": []}
        verified_local = []
        failed = False
        variants = function["variants"]
        prior_entry = saved_entries.get(identifier, {})
        saved = saved_result(prior_entry)
        saved_variant = saved.get("variant")
        can_reuse = (
            saved_variant in variants
            and prior_entry.get("symbol", function["symbol"]) == function["symbol"]
            and inputs_match(root, saved)
        )
        if rebuild:
            if not can_reuse or variants.count(saved_variant) != 1:
                entry["error"] = "verified variant, source, or declared build input changed"
                return entry, verified_local, True
            variants = [saved_variant]
        elif can_reuse:
            variants = [saved_variant] + [variant for variant in variants if variant != saved_variant]
        results = []
        for variant in variants[:limit]:
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                entry["error"] = "run time budget exhausted"
                break
            try:
                result = evaluate(root, variant, min(remaining, seconds / limit),
                                  original, address, size, function["symbol"], cache, objdump,
                                  deadline, align, max_diffs, cache_dir=cache_dir)
            except OSError as error:
                result = {"error": str(error)}
            attempt = {"variant": variant, **result}
            entry["attempts"].append(attempt)
            if "match" in result:
                results.append(attempt)
                if result["match"]:
                    verified_local.append((address, address + size))
                    break
        if results:
            entry["best"] = min(results, key=score)
        if not rebuild and can_reuse and (
            "best" not in entry or score(saved) < score(entry["best"])
        ):
            entry["retained_best"] = saved
        failed = not entry.get("best", {}).get("match", False)
        return entry, verified_local, failed

    work = [item for item in targets
            if not (rebuild and item[0] not in previous)]
    if jobs <= 1:
        outputs = [process(*item) for item in work]
    else:
        with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
            outputs = list(pool.map(lambda item: process(*item), work))
    for entry, ranges, failed in outputs:
        entries.append(entry)
        verified.extend(ranges)
        failure |= failed
    total = len(known) if known is not None else len(configured)
    total_bytes = reference["function_range_bytes"] if reference else merged_size(
        (address, address + size) for _, address, size, _ in targets
    )
    matched_bytes = merged_size(verified)
    attempts = [attempt for entry in entries for attempt in entry["attempts"]]
    report = {
        "original_sha256": original.sha256,
        "total_ranges": total,
        "total_range_bytes": total_bytes,
        "ranges_with_candidate_sources": sum(bool(item["variants"]) for item in functions),
        "partial_ranges": sum(
            bool(entry.get("best")) and not entry["best"]["match"] for entry in entries
        ),
        "verified_ranges": len(verified),
        "verified_bytes": matched_bytes,
        "builds_started": sum(attempt.get("build_reused") is False for attempt in attempts),
        "builds_reused": sum(attempt.get("build_reused") is True for attempt in attempts),
        "build_seconds": sum(attempt.get("build_seconds", 0) for attempt in attempts),
        "comparison_seconds": sum(
            attempt.get("comparison_seconds", 0) for attempt in attempts
        ),
        "verification_elapsed_seconds": time.perf_counter() - started,
        "verified_range_percent": 100 * len(verified) / total if total else 0,
        "verified_byte_percent": 100 * matched_bytes / total_bytes if total_bytes else 0,
        "functions": entries,
    }
    # Preserve the discovery ledger if a rebuild fails or only covers a subset.
    if not rebuild and (not require_previous or (not failure and verified)):
        persisted = {key: value for key, value in report.items() if key != "functions"}
        persisted["functions"] = [compact_entry(entry) for entry in entries]
        state_path.parent.mkdir(parents=True, exist_ok=True)
        with tempfile.NamedTemporaryFile(mode="w", encoding="utf-8", dir=state_path.parent,
                                         delete=False) as handle:
            json.dump(persisted, handle, indent=2)
            temporary = Path(handle.name)
        try:
            temporary.replace(state_path)
        finally:
            temporary.unlink(missing_ok=True)
    if history_path is not None:
        records = []
        for entry in entries:
            for attempt in entry["attempts"]:
                records.append({
                    "id": entry["id"],
                    "symbol": entry["symbol"],
                    **attempt_summary(attempt),
                })
        if records:
            history_path.parent.mkdir(parents=True, exist_ok=True)
            with history_path.open("a", encoding="utf-8") as handle:
                for record in records:
                    handle.write(json.dumps(record, separators=(",", ":")) + "\n")
    if report_callback is None:
        summary = {key: value for key, value in report.items() if key != "functions"}
        summary["failed_ranges"] = sum(
            1 for entry in entries if not entry.get("best", {}).get("match")
        )
        summary["errored_ranges"] = sum(1 for entry in entries if entry.get("error"))
        print(json.dumps(summary, indent=2))
    else:
        report_callback(report)
    return int(failure or not verified)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("manifest", type=Path)
    parser.add_argument("--attempts", type=int, default=5)
    parser.add_argument("--seconds", type=float, default=120)
    parser.add_argument("--rebuild", action="store_true")
    parser.add_argument("--state", type=Path, help="read or write the results ledger at this path")
    parser.add_argument("--history", type=Path,
                        help="append compact attempt records to this JSONL file "
                             "(not read by routine runs)")
    parser.add_argument("--objdump", type=Path, help="annotate differing instructions")
    parser.add_argument("--align", action="store_true", help="group inserted, deleted and replaced words")
    parser.add_argument("--max-diffs", type=int, help="limit listed word differences per attempt")
    parser.add_argument("--jobs", type=int, default=8,
                        help="functions evaluated in parallel")
    parser.add_argument("--cache-dir", type=Path,
                        help="persistent candidate ELF cache "
                             "(default: decomp/build/build-cache)")
    parser.add_argument("--no-cache", action="store_true",
                        help="disable the persistent candidate ELF cache")
    args = parser.parse_args()
    if not 1 <= args.attempts or not 0 < args.seconds < float("inf"):
        parser.error("attempt and time budgets must be positive and finite")
    if args.max_diffs is not None and args.max_diffs < 0:
        parser.error("--max-diffs must be nonnegative")
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    try:
        sys.exit(run(args.manifest.resolve(), args.attempts, args.seconds, args.rebuild,
                     args.state.resolve() if args.state else None,
                     args.objdump.resolve() if args.objdump else None, args.align,
                     args.max_diffs, args.jobs,
                     history_path=args.history.resolve() if args.history else None,
                     cache_dir=args.cache_dir.resolve() if args.cache_dir else None,
                     use_cache=not args.no_cache))
    except (OSError, ValueError, KeyError, TypeError) as error:
        print(f"error: {error}", file=sys.stderr)
        sys.exit(2)
