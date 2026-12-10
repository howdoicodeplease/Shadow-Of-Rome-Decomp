import json
import sys
from pathlib import Path

sys.path.insert(0, 'decomp/tools')
sys.path.insert(0, 'decomp/build')
import match_lab as lab  # noqa: E402
import match_batch as mb  # noqa: E402
from decode import decode_word  # noqa: E402
from match import Elf  # noqa: E402

if len(sys.argv) < 3:
    raise SystemExit('usage: inspect_diff.py DIFFS.json ADDRESS [ADDRESS...]')
rows = json.loads(Path(sys.argv[1]).read_text())
retail = json.loads(lab.RETAIL.read_text())
elf = Elf('SLES_529.50')
for token in sys.argv[2:]:
    address = int(token, 16)
    row = next(r for r in rows if r['address'] == address)
    entry = mb.load_entry(retail, address)
    work = Path('decomp/build/match-batch/inspect') / ('%x' % address)
    work.mkdir(parents=True, exist_ok=True)
    result = lab.compare(Path(row['source']), entry, work, lab.TOOLCHAINS['3.0b38'],
                         '-O3', tuple(row['defsyms']),
                         extra_flags=('-Cpp_exceptions=off', '-opt', 'full'))
    print('=== %#x %s diff %d' % (address, row['retail_name'], result['diff']))
    actual = result['actual']
    expected = result['expected']
    for i in range(0, max(len(actual), len(expected)), 4):
        a = actual[i:i + 4]
        e = expected[i:i + 4]
        if a == e:
            continue
        aw = int.from_bytes(a, 'little') if len(a) == 4 else 0
        ew = int.from_bytes(e, 'little') if len(e) == 4 else 0
        print('  %#x retail %08x %-30s build %08x %s' % (
            address + i, ew, decode_word(ew), aw, decode_word(aw)))
    print()
