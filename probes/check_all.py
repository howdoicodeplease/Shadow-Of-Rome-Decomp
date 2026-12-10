"""Rebuild and byte-check every standalone CodeWarrior probe."""

import argparse
import json
from pathlib import Path
import subprocess
import sys
import tempfile

from build_probe import build
from check_relocations import PROBES, check
from match import Elf, compare


CORPUS = (
    ("probe.c", (("probe_value", 0x100000, 12), ("probe_store", 0x100010, 8))),
    ("member.cpp", (("advance__12ProbeCounterFUi", 0x100000, 28),)),
    ("virtual_dispatch.cpp", (("probe_dispatch__FR14ProbeTransformUi", 0x100000, 40),)),
    ("virtual_slots.cpp", (("probe_second__FR10ProbeSlotsUi", 0x100000, 40),
                           ("probe_third__FR10ProbeSlotsUi", 0x100030, 40))),
    ("indexed_dispatch.c", (("probe_indexed", 0x100030, 72),)),
    ("mixed_float.c", (("probe_mixed_float", 0x100000, 28),)),
    ("aggregate_return.c", (("probe_aggregate", 0x100000, 104),)),
    ("fixed_sum.c", (("probe_fixed_sum", 0x100000, 48),)),
)

# Linked function bytes measured with CodeWarrior 3.0 (2001-11-26) and GNU ld 2.45.1.
EXPECTED_SHA256 = {
    "probe_value": "75ae216d0fb4bf38259c90db8ca1744ff0acff996aed568838ecf2b196650a60",
    "probe_store": "eb145aa2915f561839a1eff7c9da12adc93c631a1d0f8f08f1581bd859231e5f",
    "advance__12ProbeCounterFUi": "7bf2f55e63130e163b5ba214dad897020abd28382701ae46f611336e7861ec9b",
    "probe_dispatch__FR14ProbeTransformUi": "5b4ea979f8945a5bf158ceb674b0f97228e96245f40538b15ef40f6575690201",
    "probe_second__FR10ProbeSlotsUi": "b8b717c7e19f6564ccd90a5af7a557b6081aee7b6240f30503db29f582864a45",
    "probe_third__FR10ProbeSlotsUi": "a4bdcba7150a1b7806ce559a21d3e9271dc56fe7086e2b22e6d2204bd1f38191",
    "probe_read_external": "f9ea0a569259e573c776b8e71a3afde0011b31457effe76c5976c14a48223468",
    "probe_call_external": "17eb3a3e06d26775e099435066bf90146c6ab468de3eb9c5145c60f7408187e7",
    "probe_indexed": "2414f503ed142ffa11904ea7dcd7f767b0a131d98209e3a5b9b202954c47304a",
    "probe_mixed_float": "d842dd31f79674e4a018c8b793fddb6c766d93e1586231de127a20216f688225",
    "probe_aggregate": "99b565b92baca6753de2d3719bb1c3330227b965b21aff658e445391482e8055",
    "probe_fixed_sum": "bae574be61397eb33001dcfc4dbf38a36f169fe9188b887f415b4df0a07bbd9f",
}


def verify_baseline(results):
    for item in results:
        function = item["function"]
        observed = item["function_sha256"]
        expected = EXPECTED_SHA256[function]
        if observed != expected:
            raise ValueError(f"{function} SHA-256 changed from {expected} to {observed}")


def check_source(compiler, linker, directory, source_name, functions):
    source = Path(__file__).with_name(source_name)
    executables = []
    for index, optimisation in enumerate(("-O3", "-O3", "-O2")):
        output = directory / f"build-{index}.elf"
        build(compiler, linker, source, output, optimisation, functions[0][0],
              diagnostics=sys.stderr)
        executables.append(Elf(output))
    reference, repeat, alternate = executables
    results = []
    for symbol, address, size in functions:
        exact = compare(reference, repeat, address, size, symbol)
        changed = compare(reference, alternate, address, size, symbol)
        if not exact["match"] or changed["match"]:
            raise ValueError(f"unexpected byte comparison result for {symbol}")
        results.append({
            "function": symbol, "verified_bytes": size,
            "function_sha256": exact["original_function_sha256"],
            "alternate_differing_words": len(changed["word_differences"]),
        })
    return results


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("compiler", type=Path)
    parser.add_argument("linker", type=Path)
    args = parser.parse_args()
    compiler, linker = args.compiler.resolve(), args.linker.resolve()
    results = []
    try:
        with tempfile.TemporaryDirectory(prefix="ps2-probe-suite-") as temporary:
            directory = Path(temporary)
            for source, functions in CORPUS:
                results.extend(check_source(compiler, linker, directory, source, functions))
            results.extend(check(compiler, linker, directory, probe) for probe in PROBES)
        verify_baseline(results)
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        parser.exit(2, f"error: {error}\n")
    print(json.dumps({"verified_functions": len(results),
                      "verified_bytes": sum(item["verified_bytes"] for item in results),
                      "functions": results}, indent=2))


if __name__ == "__main__":
    main()
