"""Regenerate the retail analysis reports from one local executable."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import subprocess
import sys
import tempfile


TOOLS = Path(__file__).resolve().parent


def refresh(elf, output, objdump, reviewed, jobs):
    if not elf.is_file():
        raise ValueError(f"executable does not exist: {elf}")
    output.mkdir(parents=True, exist_ok=True)
    with (tempfile.TemporaryDirectory(prefix="analysis-", dir=output) as temporary,
          ThreadPoolExecutor(max_workers=jobs) as executor):
        stage = Path(temporary)
        files = []

        def generate(name, script, *arguments):
            path = stage / f"{name}.json"
            with path.open("wb") as handle:
                subprocess.run(
                    [sys.executable, "-B", str(TOOLS / script),
                     *(str(argument) for argument in arguments)],
                    check=True, stdout=handle, timeout=60,
                )
            return path

        def batch(steps):
            results = {}
            futures = {step[0]: executor.submit(generate, *step) for step in steps}
            for name, future in futures.items():
                path = future.result()
                results[name] = path
                files.append(path)
            return results

        base = batch([
            ("retail-elf", "match.py", "inspect", elf),
            ("retail-functions", "dwarf1.py", elf),
            ("retail-variables", "variable_inventory.py", elf),
            ("retail-gp", "gp_references.py", elf),
            ("retail-call-inventory", "call_inventory.py", elf),
            ("retail-indirect-calls", "indirect_inventory.py", elf),
            ("retail-duplicates", "duplicate_ranges.py", elf),
            ("retail-pointer-candidates", "pointer_candidates.py", elf),
        ])
        calls = base["retail-call-inventory"]
        steps = [
            ("retail-pilot-with-gp", "pilot_sample.py", elf, "--gp-report", base["retail-gp"]),
            ("retail-typed-pointer-tables", "typed_pointer_tables.py", elf, "--calls", calls),
            ("retail-trace-candidates", "trace_candidates.py", elf, "--calls", calls),
        ]
        if reviewed:
            steps.append(("retail-trace-reviewed", "trace_candidates.py", elf, "--calls", calls,
                          "--reviewed-jump-tables", reviewed))
        primary = batch(steps)
        tables = primary["retail-typed-pointer-tables"]
        supplemental = batch([
            ("retail-table-references", "table_references.py", elf, "--tables", tables),
            ("retail-float-signatures", "float_signatures.py", elf, "--pilot",
             primary["retail-pilot-with-gp"]),
            ("retail-absolute-references", "absolute_references.py", elf, "--variables",
             base["retail-variables"]),
        ])
        pilot = generate("retail-pilot-with-abi", "pilot_sample.py", elf, "--gp-report",
                         base["retail-gp"], "--float-report", supplemental["retail-float-signatures"])
        files.append(pilot)
        evidence = ("--pilot", pilot, "--typed-tables", tables,
                    "--table-references", supplemental["retail-table-references"],
                    "--gp-references", base["retail-gp"],
                    "--absolute-references", supplemental["retail-absolute-references"])
        steps = [
            ("retail-pilot-summary", "function_context.py", elf, "--summary", *evidence),
            ("retail-schedule-inventory", "schedule_inventory.py", elf, "--pilot", pilot),
        ]
        if objdump:
            steps.append(("retail-pilot-context", "function_context.py", elf, "--objdump", objdump,
                          *evidence))
        batch(steps)

        digest = json.loads(base["retail-elf"].read_text(encoding="utf-8"))["sha256"]
        for path in files:
            if json.loads(path.read_text(encoding="utf-8"))["sha256"] != digest:
                raise ValueError(f"report {path.name} used a different executable revision")
        names = [path.name for path in files]
        for path in files:
            path.replace(output / path.name)
        return {"sha256": digest, "output_directory": str(output), "reports": names}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--objdump", type=Path, help="also generate full function context")
    parser.add_argument("--reviewed", type=Path, help="also run the reviewed boundary trace")
    parser.add_argument("--jobs", type=int, default=3, help="maximum concurrent report generators")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    try:
        report = refresh(args.elf.resolve(), args.output.resolve(), args.objdump, args.reviewed,
                         args.jobs)
        print(json.dumps(report, indent=2))
    except (OSError, KeyError, ValueError, subprocess.SubprocessError) as error:
        parser.exit(2, f"error: {error}\n")
