"""Stack-slot check: where the draft keeps its stack locals, against retail.

MWCC lays stack locals out by declaration order (the first declared local
gets the highest offset; locals of inlined functions go below the caller's).
A draft whose arrays sit at other offsets than retail's has its locals
declared in another order, or keeps an inline's local (a temporary matrix,
a vector) in the caller, or the other way round.  make_view_matF 0x1465b0
went 277 -> 40 words on this: the 64-byte matrix below all DWARF locals was
RotVectorY's, and yd/qut/ofsPos were declared in the reverse of the DWARF
order.

For both the retail function and the draft's build this lists every
sp-relative slot outside the register-save area, in order of first use:
`addr` (address taken, addiu rX,sp,N: arrays and structs), `ld`, `st`, and
pairs them by first-use order, so a shifted or swapped local shows up as a
row with a non-zero delta.  It also prints the frame sizes (a different
frame usually means one more or one fewer saved register or local).

  python -B tools/stackslots.py <build.py | draft dir>
"""
import argparse
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
sys.path.insert(0, str(TOOLS))
import shuffle  # noqa: E402
import workbench as wb  # noqa: E402

SP = 29
LOADS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37, 0x1a, 0x1b, 0x31, 0x35, 0x36, 0x1e}
STORES = {0x28, 0x29, 0x2b, 0x3f, 0x2c, 0x2d, 0x39, 0x3d, 0x3e, 0x1f}
SAVED = set(range(16, 24)) | {30, 31}


def slots(words):
    """[(offset, kind, first index)] of sp-relative accesses outside the save area; frame size."""
    frame = 0
    if words and (words[0] >> 16) == 0x27bd:
        frame = -((words[0] & 0xffff) - 0x10000 if words[0] & 0x8000 else words[0] & 0xffff)
    saves = set()
    for i, w in enumerate(words[:40]):
        op, base, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        if base == SP and op in STORES and (rt in SAVED or (op == 0x39 and rt >= 20)):
            saves.add(w & 0xffff)
    seen = {}
    for i, w in enumerate(words):
        op, base, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        imm = w & 0xffff
        off = imm - 0x10000 if imm & 0x8000 else imm
        if base != SP or imm in saves:
            continue
        if op == 0x09 and rt != SP:
            kind = 'addr'
        elif op in LOADS:
            kind = 'ld'
        elif op in STORES:
            kind = 'st'
        else:
            continue
        if off not in seen:
            seen[off] = (kind, i)
        elif kind == 'addr' and seen[off][0] != 'addr':
            seen[off] = ('addr', seen[off][1])
    return frame, sorted(((o, k, i) for o, (k, i) in seen.items()), key=lambda r: r[2])


def draft_words(target):
    work = DECOMP / 'build' / 'stackslots' / ('%x' % target.address)
    result = wb.build_score(target.source, target.function, target.config, work=work)
    if result.get('error'):
        raise SystemExit('build error: ' + result['error'][:200])
    image = wb.Elf(str(work / 'candidate.elf'))
    try:
        start, size = image.function(target.function['symbol'])
    except Exception:  # noqa: BLE001
        start, size = image.function(image.functions_at(int(target.function['address']))[0])
    code = image.code(start, size & ~3)
    return [int.from_bytes(code[i:i + 4], 'little') for i in range(0, len(code), 4)], result


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('target')
    args = parser.parse_args(argv)
    path = Path(args.target)
    if path.is_dir():
        path = path / 'build.py'
    source, config, address = shuffle.load_build_py(path)
    target = shuffle.Target(source, config, address)
    target.function = wb.resolve(hex(target.address), quiet=True)
    retail = wb.words(int(target.function['address']), int(target.function['size']))
    mine, result = draft_words(target)
    rf, rs = slots(retail)
    df, ds = slots(mine)
    print('# %s %s  draft %s (%s words off)' % (wb.hexaddr(target.address), target.function.get('name'),
                                                path, 0 if result['ok'] else result['diff']))
    print('frame: retail %d, draft %d%s' % (rf, df, '' if rf == df else '  (differs by %d)' % (df - rf)))
    print('%-22s %-22s %s' % ('retail slot (kind, first use)', 'draft slot', 'delta'))
    raddr = [r for r in rs if r[1] == 'addr']
    daddr = [r for r in ds if r[1] == 'addr']
    print('-- address-taken (arrays, structs), by first use')
    for k in range(max(len(raddr), len(daddr))):
        r = raddr[k] if k < len(raddr) else None
        d = daddr[k] if k < len(daddr) else None
        delta = '' if not (r and d) else ('' if r[0] == d[0] else '%+d' % (d[0] - r[0]))
        print('%-22s %-22s %s' % ('%d (#%d)' % (r[0], r[2]) if r else '-', '%d (#%d)' % (d[0], d[2]) if d else '-',
                                  delta))
    def outside(rows, addrs, frame):
        bounds = sorted(a[0] for a in addrs) + [frame]
        def inside(off):
            return any(lo <= off < hi for lo, hi in zip(bounds, bounds[1:]) if hi - lo <= 256)
        return [r for r in rows if r[1] != 'addr' and not inside(r[0])]
    rother = outside(rs, raddr, rf)
    dother = outside(ds, daddr, df)
    if rother or dother:
        print('-- other slots outside the arrays (spills, stack args, scalar locals)')
        for k in range(max(len(rother), len(dother))):
            r = rother[k] if k < len(rother) else None
            d = dother[k] if k < len(dother) else None
            print('%-22s %-22s' % ('%d %s (#%d)' % (r[0], r[1], r[2]) if r else '-',
                                   '%d %s (#%d)' % (d[0], d[1], d[2]) if d else '-'))
    print('Read: a constant delta on every row = frame or save-area difference; deltas that'
          ' differ by a local\'s size = declaration order; an extra low slot = an inline\'s local.')


if __name__ == '__main__':
    main()
