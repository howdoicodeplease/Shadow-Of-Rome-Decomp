#ifndef RECOVERED_EMFA_MOVE_SPEAR_ATTACK_RUSH_CPP
#define RECOVERED_EMFA_MOVE_SPEAR_ATTACK_RUSH_CPP

// Recovered from emfa.cpp: emfa_move_spear_attack_rush at 0x403800,
// 316 bytes.  Same two-state template as emfa_move_shield_attack_tackle
// with: 0x1b9b10(pEm, 1, 13), the 0x1b6aa0/0x1b6e60 pair feeding the next
// state, motion 0xa58 with blend 64, and Dir_move blend 64.  State 1, when
// the second spline virtual answers non-zero, also calls
// 0x23e230(mpMotion_spline, 0, 0) before returning 1.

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
extern "C" int ext_001b6aa0(classEMNPC_EX *, int);
extern "C" void ext_001b6e60(classEMNPC_EX *, int, int);
extern "C" void ext_001b9920(classEMNPC_EX *);
extern "C" int ext_0023e470(classMOTION_SPLINE *, int);
extern "C" void ext_0023e230(classMOTION_SPLINE *, int, int);
extern "C" int Dir_move(short *, short, short);

unsigned char emfa_move_spear_attack_rush(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)((char *)pEm + 0x9a0);
    pEm->mCondition |= 0x40000000;
    pEm->m651 = 1;
    switch (pEm->m73a) {
    case 0:
        pFree->m17 = 0;
        pEm->mCondition |= 0x80000000UL;
        ext_001b9b10(pEm, 1, 13);
        int r = ext_001b6aa0(pEm, 0);
        ext_001b6e60(pEm, r, 0);
        pEm->mpMotion_spline->v2(0xa58, 64);
        pEm->m73a++;
        break;
    case 1:
        if (pEm->mpMotion_spline->v1(0) != 0) {
            ext_0023e230(pEm->mpMotion_spline, 0, 0);
            return 1;
        }
        break;
    }
    ext_001b9920(pEm);
    if ((ext_0023e470(pEm->mpMotion_spline, 0) & 0x800000) == 0)
        Dir_move(&pEm->mB2, pFree->mc, 64);
    return 0;
}

#endif
