#!/usr/bin/env python3
"""Build the best decompress draft (bzip2) and compare it with retail.

Defaults to mwcps2 3.0.1-020123, the compiler that matches the 13 other bzip2
functions; set COMP to try another. See README.md.
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[1]
sys.path.insert(0, str(DECOMP / "tools"))
import workbench as wb

SOURCE = HERE / '2a13c0_decompress.cpp'
CONFIG = {
    "compiler": str(DECOMP / 'build/toolchains' / __import__('os').environ.get('COMP','mwcps2-3.0.1-020123') / 'mwccps2.exe'),
    "opt": '-O3',
    "flags": ['-Cpp_exceptions=off', '-sdatathreshold=0', '-opt', 'full', '-O3', '-Cpp_exceptions=off', '-sdatathreshold=0'],
    "defsyms": ['makeMaps_d__FP6DState=0x2a1370', 'hbCreateDecodeTables__FPiPiPiPUciii=0x2a3920', 'indexsintoF__FiPi=0x2a08d0', 'retail_random=0x126fe8'],
    "gp": None,
    "rodata": None,
    "sdata": None,
    "data": None,
}

function = wb.resolve('0x2a13c0')
result = wb.build_score(SOURCE, function, CONFIG,
                        work=DECOMP / "build" / "third_party" / "2a13c0")
print(wb.score_text(result))
if result.get("error"):
    raise SystemExit(2)
for row in result["mismatches"][:40]:
    print("  %08x retail %08x %-32s build %08x %s" % (
        row["address"], row["expected"],
        wb.instruction_text(row["expected"]), row["actual"],
        wb.instruction_text(row["actual"])))
raise SystemExit(0 if result["ok"] else 1)
