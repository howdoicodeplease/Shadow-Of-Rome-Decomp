"""Compare CodeWarrior optimisation levels on the standalone probe corpus."""

import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

from build_probe import build
from check_all import CORPUS, EXPECTED_SHA256
from match import Elf


PROFILES = [(f"-O{level}",) for level in range(5)] + [("-O3", "-Op"), ("-O3", "-Os")]


def profile(compiler, linker):
    compiler_hash = hashlib.sha256(compiler.read_bytes()).hexdigest()
    linker_hash = hashlib.sha256(linker.read_bytes()).hexdigest()
    results = []
    errors = []
    with tempfile.TemporaryDirectory(prefix="ps2-profile-") as temporary:
        output = Path(temporary) / "probe.elf"
        for filename, functions in CORPUS:
            source = Path(__file__).with_name(filename).resolve()
            by_symbol = defaultdict(list)
            for flags in PROFILES:
                level, *extra_flags = flags
                profile_name = " ".join(flags)
                try:
                    build(compiler, linker, source, output, level, functions[0][0],
                          extra_flags=extra_flags, diagnostics=sys.stderr)
                    elf = Elf(output)
                    measurements = []
                    for symbol, expected_address, _ in functions:
                        address, size = elf.function(symbol)
                        digest = hashlib.sha256(elf.code(address, size)).hexdigest()
                        measurements.append((symbol, {
                            "level": profile_name, "address": hex(address), "size": size,
                            "sha256": digest,
                            "matches_o3_baseline": address == expected_address
                            and digest == EXPECTED_SHA256[symbol],
                        }))
                except (OSError, ValueError, subprocess.SubprocessError) as error:
                    errors.append({"source": filename, "level": profile_name, "error": str(error)})
                    continue
                for symbol, measurement in measurements:
                    by_symbol[symbol].append(measurement)
            for symbol, measurements in by_symbol.items():
                results.append({
                    "source": filename, "function": symbol,
                    "distinct_byte_outputs": len({item["sha256"] for item in measurements}),
                    "levels": measurements,
                })
    builds = len(CORPUS) * len(PROFILES)
    return {"compiler_sha256": compiler_hash, "linker_sha256": linker_hash,
            "builds_attempted": builds, "successful_profiles": builds - len(errors),
            "function_measurements": sum(len(item["levels"]) for item in results),
            "functions": results, "errors": errors}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("compiler", type=Path)
    parser.add_argument("linker", type=Path)
    args = parser.parse_args()
    try:
        report = profile(args.compiler.resolve(), args.linker.resolve())
    except OSError as error:
        parser.exit(2, f"error: {error}\n")
    print(json.dumps(report, indent=2))
    sys.exit(1 if report["errors"] else 0)
