"""Keep the assembly corpus limited to functions C cannot produce.

Assembly is legitimate only for the genuine tail-call bucket: functions with a
direct jump out of the function, or with a jump-table dispatch as their last
control transfer.  A normal `switch` also contains `jr v0`, but its case bodies
follow the dispatch and the compiler can reproduce it from C; transcribing those
would be copying the binary, not decompiling it.

This tool rebuilds `decomp/config/asm-functions.json` from the tail-call bucket
alone and deletes any transcription outside it.

    python decomp/tools/asm_manifest.py
"""

import argparse
import json
import shutil
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))

from match import Elf  # noqa: E402
import tail_classify  # noqa: E402

TRACK = DECOMP / 'build' / 'asm-track'
OUT = DECOMP / 'config' / 'asm-functions.json'
SRC = DECOMP / 'src' / 'asm'
RETAIL = DECOMP / 'build' / 'retail-functions.json'
ELF_PATH = DECOMP.parent / 'SLES_529.50'


def blocked_addresses():
    elf = Elf(str(ELF_PATH))
    blocked = set()
    for entry in json.loads(RETAIL.read_text(encoding='utf-8'))['functions']:
        address = int(entry['address'], 16)
        is_blocked, _kind, _detail = tail_classify.classify(
            address, int(entry['size']), tail_classify.words_of(
                elf, address, int(entry['size'])))
        if is_blocked:
            blocked.add(address)
    return blocked


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    args = parser.parse_args(argv)
    retail = {entry['address']: int(entry['size']) for entry in
              json.loads(RETAIL.read_text(encoding='utf-8'))['functions']}
    blocked = blocked_addresses()
    recovered = {int(entry['address'], 16) for entry in
                 json.loads((DECOMP / 'config' / 'retail-functions.json')
                            .read_text(encoding='utf-8'))['functions']}
    entries = []
    SRC.mkdir(parents=True, exist_ok=True)
    keep = set()
    for address in sorted(blocked - recovered):
        source = TRACK / ('0x%x' % address) / 'function.s'
        if not source.exists():
            continue
        target = SRC / ('%x.s' % address)
        shutil.copyfile(source, target)
        keep.add(target.name)
        entries.append({
            'address': '0x%x' % address,
            'size': retail.get('0x%x' % address, 0),
            'symbol': 'func_%x' % address,
            'source': '../src/asm/%s' % target.name,
        })
    for leftover in SRC.glob('*.s'):
        if leftover.name not in keep:
            leftover.unlink()
    OUT.write_text(json.dumps({'functions': entries}, indent=1) + '\n',
                   encoding='utf-8')
    print('assembly entries (genuine tail calls only):', len(entries), '->', OUT)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
