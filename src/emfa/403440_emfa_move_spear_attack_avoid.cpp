// Recovered from emfa.cpp: emfa_move_spear_attack_avoid at 0x403440, 456 bytes.
// big10 clean C

// emfa_move_spear_attack_avoid at 0x403440, 456 bytes (emfa.cpp).

#ifndef RECOVERED_EMFA_MOVE_SPEAR_ATTACK_AVOID_CPP
#define RECOVERED_EMFA_MOVE_SPEAR_ATTACK_AVOID_CPP

#include "include/vu0.h"

class classWEAPON;

struct EMFA_FREE {
    classWEAPON *mpWep;             // +0x0
    int m4;
    float mDist;                    // +0x8
    short mc;
    short me;
    char pad10[0x16 - 0x10];
    unsigned char mLook;            // +0x16
    unsigned char m17;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v2(int, int);
    unsigned int seq_get(unsigned int);
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;
    char pad3[0x270 - 0x220];
    short mTimer0;                  // +0x270
    char pad4[0x4c9 - 0x272];
    signed char mGuard_flag;        // +0x4c9
    char pad4ca[0x651 - 0x4ca];
    unsigned char m651;
    char pad652[0x738 - 0x652];
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    char pad73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;
};

extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" int com_wep_ex_motion_calc(classEMNPC_EX *, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" int Dir_ck(short, short, short);
extern "C" int Dir_move(short *, short, short);
extern "C" int around_wall_check(classEMNPC_EX *, int, float, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);

static inline void emfa_mode_set(classEMNPC_EX *pEm, unsigned char mode)
{
    pEm->mFree.mLook = 0;
    pEm->mEmnpc_rno0 = mode;
    pEm->mEmnpc_rno1 = 0;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

static inline unsigned char emfa_range_ck(classEMNPC_EX *pEm)
{
    EMFA_FREE *p = &pEm->mFree;
    unsigned char flag = 0;
    if (!(p->mDist <= 650.0f)) flag |= 1;
    if (Dir_ck(pEm->mB2, p->mc, 512)) flag |= 2;
    return flag;
}

unsigned char emfa_move_spear_attack_avoid(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    unsigned int motion;

    pEm->mCondition |= 2;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        pEm->mGuard_flag = 49;
        pFree->m17 = 0;
        motion = around_wall_check(pEm, 14, 200.0f, 16) ? 7 : 6;
        com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
        pEm->mpMotion_spline->v2(motion | 0xa00, 64);
        pEm->mEmnpc_rno2++;
        break;
    case 1:
        pEm->mGuard_flag = 49;
        if (pEm->mpMotion_spline->v1(0)) {
            if (!emfa_range_ck(pEm)) {
                if (!(pFree->mDist <= 450.0f)) {
                    emfa_mode_set(pEm, 22);
                } else {
                    emfa_mode_set(pEm, 29);
                }
            } else {
                emfa_mode_set(pEm, 21);
            }
            return 0;
        }
        break;
    }
    return 0;
}

#endif
