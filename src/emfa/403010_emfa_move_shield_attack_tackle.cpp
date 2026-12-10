#ifndef RECOVERED_EMFA_MOVE_SHIELD_ATTACK_TACKLE_CPP
#define RECOVERED_EMFA_MOVE_SHIELD_ATTACK_TACKLE_CPP

// Recovered from emfa.cpp: emfa_move_shield_attack_tackle at 0x403010,
// 292 bytes.
// Two-state attack starter.  The entry always sets bit 0x40000000 of the
// 64-bit condition at pEm+0x20 and the byte at +0x651.  State m73a == 0
// clears pFree->m17, sets bit 31 of the condition, calls
// 0x1b9b10(pEm, 2, 10) and 0x1b6e60(pEm, 4, 183), plays motion 0xaff with
// blend 64 through the third spline virtual (+0x10) and advances m73a.
// State 1 returns 1 when the second spline virtual (+0xc) answers non-zero.
// All other paths call 0x1b9920(pEm), and then Dir_move(&pEm->mB2,
// pFree->mc, 96) unless bit 23 of 0x23e470(mpMotion_spline, 0) is set,
// finally returning 0.
//
// The two condition bits differ in materialisation on purpose: retail loads
// 0x40000000 with lui+or, and 0x80000000 with li 0x8000 + dsll 16, which is
// what the 32-bit constant and the 64-bit UL constant produce respectively.
// The m73a dispatch is a switch listing 0,1 (probe 1,0; bodies ascending).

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
    char pad3[0x651 - 0x220];
    unsigned char m651;
    char pad4[0x73a - 0x652];
    unsigned char m73a;
    char pad5[0x9a0 - 0x73b];
    unsigned char mEmnpc_free[96];
};

extern "C" void ext_001b9b10(classEMNPC_EX *, int, int);
extern "C" void ext_001b6e60(classEMNPC_EX *, int, int);
extern "C" void ext_001b9920(classEMNPC_EX *);
extern "C" int ext_0023e470(classMOTION_SPLINE *, int);
extern "C" int Dir_move(short *, short, short);

unsigned char emfa_move_shield_attack_tackle(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)((char *)pEm + 0x9a0);
    pEm->mCondition |= 0x40000000;
    pEm->m651 = 1;
    switch (pEm->m73a) {
    case 0:
        pFree->m17 = 0;
        pEm->mCondition |= 0x80000000UL;
        ext_001b9b10(pEm, 2, 10);
        ext_001b6e60(pEm, 4, 183);
        pEm->mpMotion_spline->v2(0xaff, 64);
        pEm->m73a++;
        break;
    case 1:
        if (pEm->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    ext_001b9920(pEm);
    if ((ext_0023e470(pEm->mpMotion_spline, 0) & 0x800000) == 0)
        Dir_move(&pEm->mB2, pFree->mc, 96);
    return 0;
}

#endif
