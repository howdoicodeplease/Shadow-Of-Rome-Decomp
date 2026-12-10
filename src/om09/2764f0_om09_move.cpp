// om09_move  0x2764f0  (120 bytes)  from om09.cpp
// classOM::om09_move.  Copies the global short at 0x4c8b62 into classOM's
// mB2, then when m18 is set ticks down the classTEX_FIX frame counter and,
// on the tick that was zero, advances the Z phase and re-arms the counter.
//
// The pFree pointer must be declared *before* the m18 test.  MWCC then forms
// it in the `beqz` delay slot (`addiu s0,a0,0x780`) and addresses mC/mE as
// 0xc/0xe(s0) like retail; declaring it after the test folds the first
// accesses to a0+0x78c/a0+0x78e and is 18 words off.  The counter test is a
// post-decrement (`if (pFree->mC-- != 0)`) so the old value drives the branch
// and mC-1 is stored in the branch delay.

struct classTEX_FIX {
    char padC[0xc];
    short mC;
    short mE;
    void tex_pos_set(int, int, int);
};

class classOM {
public:
    char pad18[0x18];
    unsigned char m18;
    char padB2[0xb2 - 0x19];
    short mB2;
    char pad780[0x780 - 0xb4];
    classTEX_FIX m780;
};

extern short DAT_004c8b62;

void om09_move(classOM *pOm)
{
    pOm->mB2 = DAT_004c8b62;
    classTEX_FIX *pFree = &pOm->m780;
    if (pOm->m18 == 0)
        return;
    if (pFree->mC-- != 0)
        return;
    pFree->tex_pos_set(pFree->mE << 10, 0, -1);
    pFree->mE = (pFree->mE + 1) & 3;
    pFree->mC = 4;
}
