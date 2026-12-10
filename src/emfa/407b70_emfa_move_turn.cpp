#ifndef RECOVERED_EMFA_MOVE_TURN_CPP
#define RECOVERED_EMFA_MOVE_TURN_CPP

// Recovered from emfa.cpp: emfa_move_turn at 0x407b70, 312 bytes.
// Turn starter.  Sets bit 0x40000000 and bit 1 of the 64-bit condition at
// pEm+0x20 in two separate statements (retail keeps two ld/sd pairs).  State
// m73a == 0 picks motion 6 when pFree+8 < 500.0f and 5 otherwise, runs the
// 0x1b6aa0/0x1b6e60 pair, plays mot_no | 0xa00 with blend 64 and advances
// m73a.  State 1 returns 1 when the second spline virtual (+0xc) is non-zero.
// Otherwise Dir_move(&mB2, pFree->mc, 96) runs unless bit 23 of
// 0x23e470(mpMotion_spline, 0) is set; the function returns 0.

struct EMFA_FREE {
    int m0;
    int m4;
    int m8;
    short mc;
    short me;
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
    char pad3[0x73a - 0x220];
    unsigned char m73a;
    char pad4[0x9a0 - 0x73b];
    unsigned char mEmnpc_free[96];
};

extern "C" int ext_001b6aa0(classEMNPC_EX *, int);
extern "C" void ext_001b6e60(classEMNPC_EX *, int, int);
extern "C" int ext_0023e470(classMOTION_SPLINE *, int);
extern "C" int Dir_move(short *, short, short);

unsigned char emfa_move_turn(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)((char *)pEm + 0x9a0);
    unsigned int mot_no;
    pEm->mCondition |= 0x40000000;
    pEm->mCondition |= 2;
    switch (pEm->m73a) {
    case 0:
        mot_no = (*(float *)((char *)pFree + 8) < 500.0f) ? 6 : 5;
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
    if ((ext_0023e470(pEm->mpMotion_spline, 0) & 0x800000) == 0)
        Dir_move(&pEm->mB2, pFree->mc, 96);
    return 0;
}

#endif
