// Dir_move  0x131f20  (128 bytes)  from calc.cpp
// Rotates *pDir toward tgt_dir by add_dir, 12-bit angle wrap.  d is the signed
// shortest-step distance; if it is inside one add_dir step the direction snaps
// to tgt_dir and the function returns 0, otherwise it steps by add_dir (and by
// two steps while d < 2049) and returns 1.
//
// The critical source detail is `unsigned short d` with the mask folded into
// the initializer:
//     unsigned short d = ((tgt_dir - *pDir) + add_dir) & 0xfff;
// A plain `int d` (with a separate `d &= 0xfff;`) produces exactly the same
// instruction sequence except that MWCC swaps the add and d temporaries
// (v0/v1), leaving five words off.  Declaring d as a 16-bit unsigned local
// makes the allocator pick retail's t0=tgt, v1=add, a3=2*add, v0=result,
// v1=d chain, while the inline mask keeps the full `andi 0xfff` (unlike
// `unsigned char`, which folds the mask to 0xff).  A separate `d &= 0xfff;`
// after a 16-bit declaration also works but emits truncation instructions.
// The expression must be the left-associative `(tgt - *pDir) + add_dir`.

int Dir_move(short *pDir, short tgt_dir, short add_dir)
{
    unsigned short d = ((tgt_dir - *pDir) + add_dir) & 0xfff;
    if (d < add_dir + add_dir) {
        *pDir = tgt_dir & 0xfff;
        return 0;
    }
    *pDir -= add_dir;
    if (d < 2049) {
        *pDir += add_dir + add_dir;
    }
    *pDir &= 0xfff;
    return 1;
}
