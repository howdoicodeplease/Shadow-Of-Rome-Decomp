// get_all_damage_attr  0x1731c0  (104 bytes)  from c_hit.cpp
// classHIT::get_all_damage_attr.  ORs the 64-bit attribute word at +0x78 of
// every live 192-byte work record (records whose byte 0 is non-zero) and
// returns the accumulated mask, or 0 when the count/base are zero.
//
// `attr` must be declared *after* the guard returns: declaring it at the top
// makes MWCC sink `move v0,zero` into the first branch delay.  The counter is
// an `unsigned long` compared against `(unsigned long)mNum`, which produces the
// `dsll32/dsra32` sign extension and the 64-bit `sltu`/`daddiu` loop.

struct HIT_WORK {
    unsigned char m0;
    char pad[0x78 - 1];
    unsigned long m78;
    char pad2[0xc0 - 0x80];
};

class classHIT {
public:
    int mNum;
    int mBase;

    unsigned long get_all_damage_attr();
};

unsigned long classHIT::get_all_damage_attr()
{
    if (mNum == 0 || mBase == 0) {
        return 0;
    }
    unsigned long attr = 0;
    HIT_WORK *pWk = (HIT_WORK *)mBase;
    unsigned long i;
    for (i = 0; i < (unsigned long)mNum; i++) {
        if (pWk->m0 != 0) {
            attr |= pWk->m78;
        }
        pWk = (HIT_WORK *)((char *)pWk + 192);
    }
    return attr;
}
