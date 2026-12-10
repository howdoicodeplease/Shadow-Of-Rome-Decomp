"""Audit the CodeWarrior PS2 compiler matrix.

The decomp.me archive has 21 mwcps2 releases; this project carries the same
set. This tool checks the local tree against the canonical list, reports any
missing/extra builds, and (with --smoke) compiles a tiny function with every
release to prove the executable actually runs on this machine.

    python -B decomp/tools/compiler_audit.py
    python -B decomp/tools/compiler_audit.py --smoke --jobs 6

Targets live in decomp/config/ps2-compilers.json (local directory names). The
decomp.me asset names are kept beside them for traceability.
"""

from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
import json
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
DECOMP = ROOT / "decomp"
BUILD = DECOMP / "build"
TOOLCHAINS = BUILD / "toolchains"
TARGETS = DECOMP / "config" / "ps2-compilers.json"
OUT = BUILD / "compiler-audit.json"


def load_targets():
    try:
        data = json.loads(TARGETS.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return []
    if isinstance(data, dict):
        data = data.get("compilers", [])
    return data


def smoke(compiler: Path):
    with tempfile.TemporaryDirectory(prefix="compiler-audit-") as folder:
        source = Path(folder) / "smoke.cpp"
        source.write_text("int audit_smoke(int x) { return x + 1; }\n", encoding="ascii")
        obj = Path(folder) / "smoke.o"
        log = Path(folder) / "smoke.log"
        try:
            with log.open("w", encoding="utf-8") as diagnostics:
                process = subprocess.run(
                    [str(compiler), "-c", "-O3", "-o", str(obj), str(source)],
                    stdin=subprocess.DEVNULL, stdout=diagnostics, stderr=diagnostics,
                    timeout=30,
                )
            return process.returncode == 0 and obj.is_file()
        except (OSError, subprocess.SubprocessError):
            return False


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--smoke", action="store_true", help="compile a smoke object with each build")
    parser.add_argument("--jobs", type=int, default=4)
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("jobs must be positive")

    targets = load_targets()
    target_names = [item["local"] if isinstance(item, dict) else str(item) for item in targets]
    local = {path.parent.name: path for path in TOOLCHAINS.glob("*/mwccps2.exe")
             if path.parent.name.startswith("mwcps2-") or path.parent.name[0].isdigit()}
    missing = [name for name in target_names if name not in local]
    extra = sorted(name for name in local if target_names and name not in target_names)
    rows = []
    for name in target_names or sorted(local):
        compiler = local.get(name)
        rows.append(dict(name=name, path=str(compiler) if compiler else "",
                         present=compiler is not None,
                         asset=next((item.get("asset") for item in targets
                                     if isinstance(item, dict) and item.get("local") == name), "")))
    smoke_result = {}
    if args.smoke:
        present = [row for row in rows if row["present"]]
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            futures = {pool.submit(smoke, Path(row["path"])): row["name"] for row in present}
            for future in as_completed(futures):
                name = futures[future]
                try:
                    smoke_result[name] = future.result()
                except Exception:
                    smoke_result[name] = False
                print(f"  smoke {name:<28} {'ok' if smoke_result[name] else 'FAILED'}", flush=True)

    report = dict(
        targets=len(target_names), local=len(local),
        missing=missing, extra=extra,
        smoke=smoke_result,
        rows=[dict(row, smoke=smoke_result.get(row["name"])) for row in rows],
    )
    OUT.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(f"{len(local)} local mwccps2 builds; {len(target_names)} canonical targets")
    if missing:
        print("missing:", ", ".join(missing))
    if extra:
        print("extra:", ", ".join(extra))
    if args.smoke:
        failed = [name for name, ok in smoke_result.items() if not ok]
        print(f"smoke: {len(smoke_result) - len(failed)}/{len(smoke_result)} passed")
        if failed:
            print("failed:", ", ".join(sorted(failed)))
    print("report:", OUT)


if __name__ == "__main__":
    main()
