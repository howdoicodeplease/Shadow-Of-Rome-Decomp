#ifndef RECOVERED_EMFA_MOVE_STEP_CPP
#define RECOVERED_EMFA_MOVE_STEP_CPP

// Recovered from emfa.cpp: emfa_move_step at 0x4088b0, 304 bytes.
// Two-state motion starter.  Every call sets bit 1 of the 64-bit condition at
// pEm+0x20.  State m73a (+0x73a) == 0 sets pFree->m17 (+0x17), picks a motion
// id from m739 (+0x739): 0->6, 1->7, 2->8, runs 0x1b6aa0(pEm, 0) and passes
// its result to 0x1b6e60(pEm, result, 0), plays motion `mot_no | 0xa00` with
// blend 64 through the third spline virtual (+0x10), and advances m73a.
// State 1 asks the second spline virtual (+0xc) with 0; a non-zero answer
// returns 1 immediately.  All other paths call Dir_move(&pEm->mB2,
// pFree->mc, 96) and return 0.
//
// The m739 selection must be a switch listing 0, 1, 2 (probe order 2, 1, 0
// with bodies ascending, matching retail); mot_no is left uninitialised for
// other values exactly as retail does.  The classMOTION_SPLINE vtable base is
// +0x8, so v1/v2 land at +0xc/+0x10.  mCondition is 8 bytes, so mB2's pad
// starts at +0x28, not +0x24.

struct EMFA_FREE {
    int m0;
    int m4;
    int m8;
    short mc;
    short me;
    char pad10[0x14 - 0x10];
    short m14;
    unsigned char m16;
    unsigned char m17;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v2(int, int);
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;
    char pad3[0x739 - 0x220];
    unsigned char m739;
    unsigned char m73a;
    char pad4[0x9a0 - 0x73b];
    unsigned char mEmnpc_free[96];
};

extern "C" int ext_001b6aa0(classEMNPC_EX *, int);
extern "C" void ext_001b6e60(classEMNPC_EX *, int, int);
extern "C" int Dir_move(short *, short, short);

unsigned char emfa_move_step(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)((char *)pEm + 0x9a0);
    unsigned int mot_no;
    pEm->mCondition |= 2;
    switch (pEm->m73a) {
    case 0:
        pFree->m17 = 1;
        switch (pEm->m739) {
        case 0:
            mot_no = 6;
            break;
        case 1:
            mot_no = 7;
            break;
        case 2:
            mot_no = 8;
            break;
        }
        int r = ext_001b6aa0(pEm, 0);
        ext_001b6e60(pEm, r, 0);
        pEm->mpMotion_spline->v2(mot_no | 0xa00, 64);
        pEm->m73a++;
        break;
    case 1:
        if (pEm->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    Dir_move(&pEm->mB2, pFree->mc, 96);
    return 0;
}

#endif
