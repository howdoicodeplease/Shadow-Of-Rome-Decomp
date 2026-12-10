// Recovered from emfa.cpp: emfa_move_spear_attack_kick at 0x403610, 492 bytes.
// emfa spear kick

#ifndef RECOVERED_EMFA_MOVE_SPEAR_ATTACK_KICK_CPP
#define RECOVERED_EMFA_MOVE_SPEAR_ATTACK_KICK_CPP

// Recovered from emfa.cpp: emfa_move_spear_attack_kick at 0x403610,
// 492 bytes. Three-state version of emfa_move_spear_attack_rush: state 0
// starts motion 0xa59; state 1 waits for frame 36, then puts a chain effect
// at the weapon tip and plays sound 0x29fa0900; state 2 marks the second
// condition word and returns 1 once the motion ends.

#include "include/vu0.h"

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

struct WEP_MODEL {
    char pad0[0xe0];
    char *mpWork;                   // +0xe0
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad28[8];
    unsigned long mCondition2;      // +0x30
    char pad38[0x90 - 0x38];
    sceVu0FVECTOR mPos;             // +0x90
    char pad1[0xb2 - 0xa0];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;
    char pad21c[0x51c - 0x220];
    WEP_MODEL *mpWeapon;            // +0x51c
    char pad3[0x651 - 0x520];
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
extern "C" unsigned int ext_0023e530(classMOTION_SPLINE *, int);
extern "C" unsigned int ext_001cdf60(float *);
extern "C" int Dir_move(short *, short, short);
void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg,
             signed char Par0, unsigned char Par1);

unsigned char emfa_move_spear_attack_kick(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)((char *)pEm + 0x9a0);
    pEm->mCondition |= 0x40000000;
    pEm->m651 = 1;
    switch (pEm->m73a) {
    case 0:
        pFree->m17 = 0;
        pEm->mCondition |= 0x80000000UL;
        ext_001b9b10(pEm, 0, 0);
        int r = ext_001b6aa0(pEm, 0);
        ext_001b6e60(pEm, r, 0);
        pEm->mpMotion_spline->v2(0xa59, 64);
        pEm->m73a++;
        break;
    case 1:
        if (ext_0023e530(pEm->mpMotion_spline, 0) >= 36) {
            sceVu0FVECTOR pos = { 0.0f, 0.0f, 90.0f, 0.0f };

            sceVu0ApplyMatrix(pos, (float (*)[4])(pEm->mpWeapon->mpWork + 0xc0), pos);
            sceVu0AddVector(pos, (float *)(pEm->mpWeapon->mpWork + 0xf0), pos);
            ext_001cdf60(pos);
            se_call(0x29fa0900, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
            pEm->m73a++;
        }
        break;
    case 2:
        pEm->mCondition2 |= 0x4000000000000UL;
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
