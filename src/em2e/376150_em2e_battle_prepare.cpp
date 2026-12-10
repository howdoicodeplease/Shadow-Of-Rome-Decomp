// em2e_battle_prepare  0x376150  (948 B)  from em2e.cpp
// Per-frame distance/target bookkeeping for enemy 2e, ending with
// em2e_target_info_get (0x376090), which turns the target distance into the
// attack type at +0x9c5 (1..4 by 170/500/1200 units, 0 with no target).
// Same-file build (tu_build_function.py --callee em2e_target_info_get): with
// the static callee in the unit MWCC keeps v0 free and uses v1 for the
// temps, as retail does. A one-function build is 74 words off.
// Verified byte-exact.

#ifndef RECOVERED_EM2E_BATTLE_PREPARE_CPP
#define RECOVERED_EM2E_BATTLE_PREPARE_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classPLAYER : public classOBJ_MODEL {
};

class classEMNPC_CORE : public classOBJ_MODEL {
};

struct EM2E_FREE {
    float mDist_tgt;                // +0x00
    float mDist_pl;                 // +0x04
    float mDist_em;                 // +0x08
    unsigned char _pad_c[0x24 - 0xc];
    unsigned char mTgt_type;        // +0x24
    unsigned char _pad_25[0x2f - 0x25];
    unsigned char mDir_flag;        // +0x2f
    unsigned char _pad_30[0x35 - 0x30];
    unsigned char mNear;            // +0x35
    unsigned char _pad_36[0x3c - 0x36];
    short mTimer0;                  // +0x3c
    short mTimer1;                  // +0x3e
    unsigned char _pad_40;
    unsigned char mToggle;          // +0x41
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x514 - 0xb4];
    classOBJ_MODEL * mpTarget;      // +0x514
    unsigned char _pad_518[0x9a0 - 0x518];
    EM2E_FREE mFree;                // +0x9a0
    unsigned char _pad_9e4[0x9e8 - 0x9e4];
    classEMNPC_CORE * mpEm2;        // +0x9e8
};

extern classPLAYER * DAT_004e6e60;

extern "C" short Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);
static void em2e_target_info_get(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;
    float dist;

    switch (pFree->mTgt_type) {
    case 0:
        *((unsigned char *)pFree + 0x25) = 0;
        return;
    case 1:
        dist = pFree->mDist_pl;
        break;
    case 2:
        dist = pFree->mDist_em;
        break;
    default:
        dist = 0.0f;
        break;
    }
    if (dist > 1200.0f) {
        *((unsigned char *)pFree + 0x25) = 4;
    } else if (dist > 500.0f) {
        *((unsigned char *)pFree + 0x25) = 3;
    } else if (dist > 170.0f) {
        *((unsigned char *)pFree + 0x25) = 2;
    } else {
        *((unsigned char *)pFree + 0x25) = 1;
    }
}

static inline unsigned char em2e_dir_type(short dir, short target_dir)
{
    unsigned char type;
    int ret;

    if ((ret = Dir_ck(dir, target_dir, 1536)) == 0) {
        if ((ret = Dir_ck(dir, target_dir, 768)) != 0) {
            if ((short)ret < 0) {
                type = 3;
            } else {
                type = 2;
            }
        } else {
            type = 0;
        }
    } else {
        type = 1;
    }
    return type;
}

void em2e_battle_prepare(classEMNPC_EX * pEm)
{
    EM2E_FREE * pFree = &pEm->mFree;
    classPLAYER * pPl = DAT_004e6e60;
    classEMNPC_CORE * pEm2 = pEm->mpEm2;
    float dist_old;
    short target_dir;

    if (pFree->mTimer0 != 0 && !(pEm->mCondition & 0x40000000)) {
        pFree->mTimer0--;
    }
    if (pFree->mTimer1 != 0) {
        pFree->mTimer1--;
    }
    if (pFree->mToggle == 0) {
        dist_old = pFree->mDist_pl;
        pFree->mDist_pl = sqrtf((pPl->mPos[0] - pEm->mPos[0]) * (pPl->mPos[0] - pEm->mPos[0])
                              + (pPl->mPos[2] - pEm->mPos[2]) * (pPl->mPos[2] - pEm->mPos[2]));
        if (dist_old > 500.0f && pFree->mDist_pl < 500.0f) {
            pFree->mNear = 1;
        } else if (dist_old < 500.0f && pFree->mDist_pl > 500.0f) {
            pFree->mNear = 0;
        }
        pFree->mDir_flag &= 0xf0;
        target_dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pPl->mPos[0], pPl->mPos[2]);
        pFree->mDir_flag |= 1 << em2e_dir_type(pEm->mDir_y, target_dir);
    }
    if (pFree->mToggle != 0) {
        if (pEm2 != 0) {
            pFree->mDir_flag &= 0x0f;
            pFree->mDist_em = sqrtf((pEm2->mPos[0] - pEm->mPos[0]) * (pEm2->mPos[0] - pEm->mPos[0])
                                  + (pEm2->mPos[2] - pEm->mPos[2]) * (pEm2->mPos[2] - pEm->mPos[2]));
            target_dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pEm2->mPos[0], pEm2->mPos[2]);
            pFree->mDir_flag |= 1 << (em2e_dir_type(pEm->mDir_y, target_dir) + 4);
        } else {
            pFree->mDist_em = 10000.0f;
        }
    }
    if (pEm->mpTarget != 0) {
        if (pEm->mpTarget == pPl) {
            pFree->mTgt_type = 1;
            pFree->mDist_tgt = pFree->mDist_pl;
        } else if (pEm->mpTarget == pEm2) {
            pFree->mTgt_type = 2;
            pFree->mDist_tgt = pFree->mDist_em;
        } else {
            pFree->mTgt_type = 3;
            pFree->mDist_tgt = sqrtf((pEm->mpTarget->mPos[0] - pEm->mPos[0]) * (pEm->mpTarget->mPos[0] - pEm->mPos[0])
                                   + (pEm->mpTarget->mPos[2] - pEm->mPos[2]) * (pEm->mpTarget->mPos[2] - pEm->mPos[2]));
        }
    } else {
        pFree->mTgt_type = 0;
    }
    em2e_target_info_get(pEm);
    if (pFree->mToggle == 0) {
        pFree->mToggle = 1;
    } else {
        pFree->mToggle = 0;
    }
}

#endif
