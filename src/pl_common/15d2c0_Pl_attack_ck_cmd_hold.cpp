// Recovered from pl_common.cpp: Pl_attack_ck_cmd_hold at 0x15d2c0, 2520 bytes.
// Pl_attack_ck_cmd_hold

// Pl_attack_ck_cmd_hold at 0x15d2c0, 2520 bytes (pl_common.cpp).

#ifndef RECOVERED_PL_ATTACK_CK_CMD_HOLD_CPP
#define RECOVERED_PL_ATTACK_CK_CMD_HOLD_CPP

#include "include/vu0.h"

class classWORK_CORE;
class classMOTION_SPLINE;

class classWEAPON {
public:
    unsigned char _pad_0[0x397];
    signed char mParent_jnt_status;    // +0x397
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long mAttr;               // +0x4e8
};

class classCHARACTER {
public:
    unsigned char mBe_flag;            // +0x000
    unsigned char mGroup;              // +0x001
    unsigned char _pad_2[0x8 - 2];
    unsigned char m8;                  // +0x008
    unsigned char m9;                  // +0x009
    unsigned char _pad_a[0x20 - 0xa];
    unsigned long mCondition;          // +0x020
    unsigned char _pad_28[8];
    unsigned long mCondition2;         // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;                // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                      // +0x0b2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];              // +0x0e0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE * mpMotion;     // +0x21c
    unsigned char _pad_220[0x380 - 0x220];
    short mLife_max;                   // +0x380
    short mLife;                       // +0x382
    unsigned char _pad_384[0x448 - 0x384];
    unsigned long mAttribute;          // +0x448
    unsigned char _pad_450[0x451 - 0x450];
    unsigned char m451;                // +0x451
    unsigned char _pad_452[0x48e - 0x452];
    signed char mHold_disable_flag;    // +0x48e
    unsigned char _pad_48f[0x4ca - 0x48f];
    signed char mCarry_flag;           // +0x4ca
    unsigned char _pad_4cb[0x4cd - 0x4cb];
    signed char mMuteki_flag;          // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classCHARACTER * mpTarget;         // +0x514
    unsigned char _pad_518[0x51c - 0x518];
    classWEAPON * mpWeapon[4];         // +0x51c
    unsigned char _pad_52c[0x6e0 - 0x52c];
    classCHARACTER * mpLockon_manual;  // +0x6e0
    unsigned char _pad_6e4[0x710 - 0x6e4];
    unsigned int m710;                 // +0x710
    unsigned char _pad_714[0x7f4 - 0x714];
    unsigned int mPad_trg;             // +0x7f4
};

class classPLAYER : public classCHARACTER {
};

class classEMNPC_CORE : public classCHARACTER {
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST * mpNext;
    classCHARACTER * mpWork;
};

extern WORK_MAN_LIST * DAT_004e69e8;
extern unsigned int DAT_004ea16c;
extern unsigned char ** DAT_00432c40[];

extern "C" float sqrtf(float);
extern "C" int Obstruct_check(classWORK_CORE *, float *, float *, unsigned int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" int weapon_equip_able_check(classCHARACTER *, classWEAPON *);
extern "C" void com_damage_hold_param_set(classCHARACTER *, classCHARACTER *, int, int);
extern "C" void Pl_attack_param_set(classPLAYER *, unsigned int, unsigned int);
extern "C" int Dir_diff_get(int, int);
extern "C" short Dir_get(float, float, float, float);

#define ABS(x) ((x) < 0 ? -(x) : (x))
static inline unsigned char jnt_get(classCHARACTER *c, int no) { return DAT_00432c40[c->m8][c->m9][no]; }
#define JNT(c) jnt_get((c), 10)

inline int hold_seq_check(classCHARACTER * pEm)
{
    switch (pEm->mAttribute & 0x300000000UL) {
    case 0:
        if (seq_get(pEm->mpMotion, 0) & 0x2000000) return 1;
        break;
    case 0x100000000UL:
        if (seq_get(pEm->mpMotion, 0) & 0x8000) return 1;
        break;
    case 0x200000000UL:
        if (seq_get(pEm->mpMotion, 0) & 0x4000) return 1;
        break;
    }
    return 0;
}

unsigned int Pl_attack_ck_cmd_hold(classPLAYER * pPl)
{
    WORK_MAN_LIST * pList;
    classCHARACTER * pChar = pPl->mpLockon_manual;
    classEMNPC_CORE * pEm;
    classWEAPON * pWep;
    classWEAPON * pWep_rh = pPl->mpWeapon[0];
    classWEAPON * pWep_lh = pPl->mpWeapon[1];
    classWEAPON * pWep_rb = pPl->mpWeapon[2];
    classWEAPON * pWep_lb = pPl->mpWeapon[3];

    if (pPl->mCarry_flag) return 0;
    if (pPl->mCondition & 0x2000000000UL) return 0;
    if ((pPl->mPad_trg & 0x20000) && (pList = DAT_004e69e8)) {
        do {
            pEm = (classEMNPC_CORE *)pList->mpWork;
            if ((pEm->mBe_flag & 4) && !(pEm->mBe_flag & 8)
                && pEm->mpMotion
                && pEm->mLife >= 0
                && sqrtf((pEm->mPos[0] - pPl->mPos[0]) * (pEm->mPos[0] - pPl->mPos[0])
                       + (pEm->mPos[2] - pPl->mPos[2]) * (pEm->mPos[2] - pPl->mPos[2])) < 200.0f
                && !pEm->mHold_disable_flag
                && !Obstruct_check((classWORK_CORE *)pPl, pEm->mpMtx[JNT(pEm)][3], pPl->mpMtx[JNT(pPl)][3], 1)) {
                pWep = pEm->mpWeapon[0];
                if (hold_seq_check(pEm) && pEm->mpTarget == pPl) {
                    if (!pWep_rh && !pWep_lh && !pWep_rb && !pWep_lb
                        && !(pEm->mAttribute & 0x4000000000UL)
                        && pWep && (pWep->mAttr & 0x1000000)
                        && pWep->mParent_jnt_status == 2
                        && weapon_equip_able_check(pPl, pWep)) {
                        com_damage_hold_param_set(pPl, pEm, 1, 2);
                    } else {
                        pPl->mpTarget = pEm;
                        Pl_attack_param_set(pPl, 10, 3089);
                    }
                    return 1;
                }
                if (!pWep_rh && !pWep_lh && !pWep_rb && !pWep_lb
                    && !(DAT_004ea16c & 8)
                    && !(pEm->mAttribute & 0x2000000000UL)
                    && pWep && (pWep->mAttr & 0x1000000)
                    && pWep->mParent_jnt_status == 2
                    && weapon_equip_able_check(pPl, pWep)
                    && (pEm->mCondition & 0x5b)
                    && (pEm->m451 & 1)
                    && !(pEm->mCondition2 & 0xc)
                    && !pEm->mMuteki_flag
                    && ABS(pPl->mPos[1] - pEm->mPos[1]) < 15.0f
                    && ABS(Dir_diff_get(pPl->mDir_y, pEm->mDir_y)) > 1024
                    && ABS(Dir_diff_get(pPl->mDir_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pEm->mPos[0], pEm->mPos[2]))) < 1024
                    && ((pEm->mAttribute & 7) == 1 || (pEm->mAttribute & 7) == 2)) {
                    com_damage_hold_param_set(pPl, pEm, 1, 1);
                    return 1;
                }
            }
        } while ((pList = pList->mpNext));
    }
    if (pPl->mPad_trg & 0x40000) {
        if (!pChar) return 0;
        if (pChar->mGroup != 2) return 0;
        if (pChar->mCondition2 & 0x1400000000UL) return 0;
        if (!pChar->mHold_disable_flag
            && !(pChar->mCondition2 & 0x1400000000UL)
            && (pChar->mAttribute & 7) < 4
            && sqrtf((pChar->mPos[0] - pPl->mPos[0]) * (pChar->mPos[0] - pPl->mPos[0])
                   + (pChar->mPos[2] - pPl->mPos[2]) * (pChar->mPos[2] - pPl->mPos[2])) < 180.0f
            && ABS(pPl->mPos[1] - pChar->mPos[1]) < 15.0f
            && !Obstruct_check((classWORK_CORE *)pPl, pChar->mPos, pPl->mPos, 1)
            && !(pChar->m710 & 0x20000)) {
            if (!(pChar->mAttribute & 0x40000000000UL)
                && pWep_lh && (pWep_lh->mAttr & 0x10000000000000UL)
                && (pChar->mLife < pChar->mLife_max * 30 / 100 || (pChar->mCondition2 & 0x20))
                && !(pChar->mCondition2 & 0xc)
                && ABS(Dir_diff_get(pPl->mDir_y, pChar->mDir_y)) < 1024
                && ABS(Dir_diff_get(pPl->mDir_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pChar->mPos[0], pChar->mPos[2]))) < 1024) {
                com_damage_hold_param_set(pPl, pChar, 1, 6);
                return 2;
            }
            if (!(pChar->mAttribute & 0x8000000000UL) && (pChar->mCondition2 & 0x100000000UL)) {
                com_damage_hold_param_set(pPl, pChar, 1, 3);
                return 2;
            }
            if (!(pChar->mAttribute & 0x10000000000UL)
                && (pChar->mLife < pChar->mLife_max * 30 / 100 || (pChar->mCondition2 & 0x20))
                && !(pChar->mCondition2 & 0xc)
                && ABS(Dir_diff_get(pPl->mDir_y, pChar->mDir_y)) < 1024
                && ABS(Dir_diff_get(pPl->mDir_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pChar->mPos[0], pChar->mPos[2]))) < 1024) {
                com_damage_hold_param_set(pPl, pChar, 1, 4);
                return 2;
            }
        }
    }
    return 0;
}

#endif
