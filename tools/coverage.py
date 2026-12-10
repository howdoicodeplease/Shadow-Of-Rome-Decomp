"""Combined coverage report: byte-exact C plus verified assembly transcriptions.

The two corpora are counted separately because they are different artefacts:
`decomp/config/retail-functions.json` is recovered C, while
`decomp/config/asm-functions.json` holds assembly transcriptions. Both are
verified against the retail bytes by their own gates.

    python decomp/tools/coverage.py
"""

import json
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
RETAIL = DECOMP / 'build' / 'retail-functions.json'
C_MANIFEST = DECOMP / 'config' / 'retail-functions.json'
ASM_MANIFEST = DECOMP / 'config' / 'asm-functions.json'


def main():
    retail = json.loads(RETAIL.read_text(encoding='utf-8'))['functions']
    sizes = {entry['address']: int(entry['size']) for entry in retail}
    total_bytes = sum(sizes.values())
    c_entries = json.loads(C_MANIFEST.read_text(encoding='utf-8'))['functions']
    c_addresses = {entry['address'] for entry in c_entries}
    asm_entries = []
    if ASM_MANIFEST.exists():
        asm_entries = json.loads(ASM_MANIFEST.read_text(encoding='utf-8'))['functions']
    asm_addresses = {entry['address'] for entry in asm_entries} - c_addresses
    c_bytes = sum(sizes.get(address, 0) for address in c_addresses)
    asm_bytes = sum(sizes.get(address, 0) for address in asm_addresses)
    combined = len(c_addresses) + len(asm_addresses)
    combined_bytes = c_bytes + asm_bytes
    print('retail ranges      %5d  %9d bytes' % (len(retail), total_bytes))
    print('verified C         %5d  %9d bytes  (%.4f%% / %.4f%%)' % (
        len(c_addresses), c_bytes, 100.0 * len(c_addresses) / len(retail),
        100.0 * c_bytes / total_bytes))
    print('assembly verified  %5d  %9d bytes  (%.4f%% / %.4f%%)' % (
        len(asm_addresses), asm_bytes, 100.0 * len(asm_addresses) / len(retail),
        100.0 * asm_bytes / total_bytes))
    print('combined           %5d  %9d bytes  (%.4f%% / %.4f%%)' % (
        combined, combined_bytes, 100.0 * combined / len(retail),
        100.0 * combined_bytes / total_bytes))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
