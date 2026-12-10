// Recovered from emfa.cpp: emfa_move_sude_attack_jab at 0x407080, 1080 bytes.
// big10 clean C

// emfa_move_sude_attack_jab at 0x407080, 1080 bytes (emfa.cpp).

#ifndef RECOVERED_EMFA_MOVE_SUDE_ATTACK_JAB_CPP
#define RECOVERED_EMFA_MOVE_SUDE_ATTACK_JAB_CPP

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
    unsigned int frame_no_get(unsigned int);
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
    char pad4[0x651 - 0x272];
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
extern "C" unsigned char around_wall_check(classEMNPC_EX *, int, float, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);

static inline void emfa_mode_set(classEMNPC_EX *pEm, unsigned char mode)
{
    pEm->mFree.mLook = 0;
    pEm->mEmnpc_rno0 = mode;
    pEm->mEmnpc_rno1 = 0;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

static inline void emfa_mode_set2(classEMNPC_EX *pEm, unsigned char mode, unsigned char sub)
{
    pEm->mFree.mLook = 0;
    pEm->mEmnpc_rno0 = mode;
    pEm->mEmnpc_rno1 = sub;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

static inline unsigned char emfa_range_ck(classEMNPC_EX *pEm)
{
    EMFA_FREE *p = &pEm->mFree;
    unsigned char flag = 0;
    if (!(p->mDist <= 300.0f)) flag |= 1;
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
        if (pFree->mDist < 180.0f) {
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

unsigned char emfa_move_sude_attack_jab(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    pEm->mCondition |= 0x40000000;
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
            com_attack_param_init(pEm, 0, 3);
            com_wep_ex_motion_set(pEm, 4, 186);
            pEm->mpMotion_spline->v2(1517, 64);
            pEm->mEmnpc_rno2++;
        }
        break;
    case 2:
        if (pEm->mpMotion_spline->frame_no_get(0) > 24) {
            pEm->mpMotion_spline->v2(0x605ed, 64);
            pEm->mEmnpc_rno2++;
        }
        break;
    case 3:
        if (pEm->mpMotion_spline->frame_no_get(0) > 24) {
            unsigned char flag = emfa_range_ck(pEm);
            if (RAND_STEP() % 100 < 30) {
                flag = 0;
            }
            if (!flag) {
                emfa_mode_set(pEm, 26);
                break;
            }
            if (pFree->mDist < 500.0f) {
                unsigned char wall = around_wall_check(pEm, 14, 200.0f, 68);
                if (!(wall & 4)) {
                    emfa_mode_set2(pEm, 1, 2);
                } else if (!(wall & 0x40)) {
                    emfa_mode_set2(pEm, 1, 1);
                } else {
                    emfa_mode_set(pEm, 4);
                }
                break;
            }
            pEm->mEmnpc_rno2++;
        }
        break;
    case 4:
        if (pEm->mpMotion_spline->v1(0)) {
            return 1;
        }
        break;
    }
    com_attack_param_set(pEm);
    if ((pEm->mpMotion_spline->seq_get(0) & 0x800000) == 0)
        Dir_move(&pEm->mB2, pFree->mc, 96);
    return 0;
}

#endif
