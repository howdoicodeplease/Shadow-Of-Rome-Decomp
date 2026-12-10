// Recovered from emfa.cpp: emfa_move_great_sword_attack_kiriage at 0x404b70, 808 bytes.
// big10 clean C

// emfa_move_great_sword_attack_kiriage at 0x404b70, 808 bytes (emfa.cpp).

#ifndef RECOVERED_EMFA_MOVE_GREAT_SWORD_ATTACK_KIRIAGE_CPP
#define RECOVERED_EMFA_MOVE_GREAT_SWORD_ATTACK_KIRIAGE_CPP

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

struct TARGET_W {
    char pad0[0x30];
    unsigned long mCondition2;      // +0x30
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
    char pad4[0x514 - 0x272];
    TARGET_W *mpTarget;             // +0x514
    char pad518[0x651 - 0x518];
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
    if (!(p->mDist <= 700.0f)) flag |= 1;
    if (Dir_ck(pEm->mB2, p->mc, 512)) flag |= 2;
    return flag;
}

static inline unsigned char emfa_spear_ready(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    switch (pEm->mEmnpc_rno3) {
    case 0:
        pFree->m17 = 1;
        com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
        pEm->mpMotion_spline->v2(0xa02, 64);
        pEm->mEmnpc_rno3++;
        break;
    case 1:
        if (pFree->mDist < 290.0f) {
            return 1;
        }
        if (pEm->mpMotion_spline->v1(0)) {
            break;
        }
        break;
    }
    Dir_move(&pEm->mB2, pFree->mc, 80);
    return 0;
}

unsigned char emfa_move_great_sword_attack_kiriage(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    pEm->mCondition |= 0x40000000;
    pEm->m651 = 1;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        com_attack_param_init(pEm, 0, 0);
        pEm->mTimer0 = 300;
        pEm->mEmnpc_rno2++;
    case 1:
        if (pEm->mTimer0) {
            pEm->mTimer0--;
        } else {
            return 1;
        }
        pEm->mCondition |= 8;
        if (emfa_spear_ready(pEm)) {
            pFree->m17 = 0;
            pEm->mCondition |= 0x80000000UL;
            com_attack_param_init(pEm, 1, 24);
            com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
            pEm->mpMotion_spline->v2(2639, 64);
            frame_add_set(pEm->mpMotion_spline, 288, 0);
            pEm->mEmnpc_rno2++;
        }
        break;
    case 2:
        if (pEm->mpMotion_spline->v1(0)) {
            if (pEm->mpTarget && !(pEm->mpTarget->mCondition2 & 8)) {
                if (!emfa_range_ck(pEm)) {
                    if (!(pFree->mDist <= 500.0f)) {
                        emfa_mode_set(pEm, 35);
                        return 0;
                    }
                }
            }
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            return 1;
        }
        break;
    }
    com_attack_param_set(pEm);
    if ((pEm->mpMotion_spline->seq_get(0) & 0x800000) != 0)
        Dir_move(&pEm->mB2, pFree->mc, 96);
    return 0;
}

#endif
