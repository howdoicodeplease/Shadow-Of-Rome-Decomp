// Recovered from ctrl1d.cpp: ctrl1d_move_chase at 0x38bb10, 928 bytes.

#ifndef RECOVERED_CTRL1D_MOVE_CHASE_CPP
#define RECOVERED_CTRL1D_MOVE_CHASE_CPP

// Recovered from ctrl1d.cpp: ctrl1d_move_chase at 0x38bb10, 928 bytes.
// The guard dog chases its target. While the target is down (or gone) it
// looks for a closer live target. A thrown bone within 500 units of home
// makes it go for the bone; a target that dies, is untouchable or gets
// beyond 250 (500 when the target is carrying) is dropped and it goes back
// to waiting. Otherwise it climbs or drops to the target's head height, turns
// toward the target, runs forward, and sets the chase-music flag while the
// target is standing. The target's "being chased" mark follows the change of
// target.

#include "include/vu0.h"

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x34];
    float mBase_y;                  // +0x34
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;            // +0x0
    unsigned char mDown;            // +0x1
    unsigned char mKind;            // +0x2
    unsigned char _pad_3[0x1d];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x58];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x40];
    classMODEL_BASE *mpModel;       // +0xe0
    unsigned char _pad_e4[0x21c];
    float mHeight;                  // +0x300
    unsigned char _pad_304[0xa2];
    short mMark;                    // +0x3a6
};

struct WORK_LINK {
    WORK_LINK * mpNext;             // +0x0
    classOBJ_MODEL * mpObj;         // +0x4
};

struct CTRL1D_FREE {
    sceVu0FVECTOR mPos;             // +0x0
    classOBJ_MODEL * mpTarget;      // +0x10
    classOBJ_MODEL * mpNear;        // +0x14
};

class classCTRL {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x78];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2f0];
    CTRL1D_FREE * mpFree;           // +0x3a4
    unsigned char _pad_3a8[8];
    classOBJ_MODEL * mpMark;        // +0x3b0
};

extern WORK_LINK * DAT_004e6a10;
extern unsigned int DAT_00552230[];
extern "C" float sqrtf(float);
classOBJ_MODEL * ctrl1d_near_work_search(classCTRL *pCtrl, float dist0, float dist1);
short Calc_homing_dir_y(float *pos0, float *pos1, short dir, short spd);
void Pos_set(classOBJ_MODEL *pObj, float spd_x, float spd_y, float spd_z);

static inline float ctrl1d_fabs(float x)
{
    return x < 0.0f ? -x : x;
}

static inline float ctrl1d_xz_dist(float * pos0, float * pos1)
{
    float dx;
    float dz;

    dz = pos0[2] - pos1[2];
    dx = pos0[0] - pos1[0];
    return sqrtf(dx * dx + dz * dz);
}

static inline classOBJ_MODEL * ctrl1d_obj_search(CTRL1D_FREE * pCf)
{
    WORK_LINK * pLink;
    classOBJ_MODEL * pNear = 0;
    classOBJ_MODEL * pObj;
    float dist_min = 500.0f;
    float dist;

    for (pLink = DAT_004e6a10; pLink != 0; pLink = pLink->mpNext) {
        pObj = pLink->mpObj;
        if ((pObj->mFlag & 4) && pObj->mKind == 28) {
            dist = ctrl1d_xz_dist(pObj->mPos, pCf->mPos);
            if (dist_min > dist) {
                dist_min = dist;
                pNear = pObj;
            }
        }
    }
    return pNear;
}

static inline classOBJ_MODEL * ctrl1d_obj_search2(classCTRL * pCtrl)
{
    WORK_LINK * pLink;
    CTRL1D_FREE * pCf = pCtrl->mpFree;
    classOBJ_MODEL * pNear = 0;
    classOBJ_MODEL * pObj;
    float dist_min = 500.0f;
    float dist;

    for (pLink = DAT_004e6a10; pLink != 0; pLink = pLink->mpNext) {
        pObj = pLink->mpObj;
        if ((pObj->mFlag & 4) && pObj->mKind == 28) {
            dist = ctrl1d_xz_dist(pObj->mPos, pCf->mPos);
            if (dist_min > dist) {
                dist_min = dist;
                pNear = pObj;
            }
        }
    }
    return pNear;
}

void ctrl1d_move_chase(classCTRL * pCtrl)
{
    CTRL1D_FREE * pCf;
    classOBJ_MODEL * pObj;
    float dist_max;

    pCf = pCtrl->mpFree;
    if (pCf->mpTarget->mCondition & 0x80000000000UL) {
        dist_max = 500.0f;
    } else {
        dist_max = 250.0f;
    }
    if (pCf->mpTarget == 0 || pCf->mpTarget->mDown != 0) {
        pObj = ctrl1d_near_work_search(pCtrl, 250.0f, 500.0f);
        if (pObj != 0 && !(pObj->mCondition2 & 0x100000000UL) ) {
            if (pObj->mDown == 0 || sqrtf((pObj->mPos[0] - pCf->mPos[0]) * (pObj->mPos[0] - pCf->mPos[0]) + (pObj->mPos[2] - pCf->mPos[2]) * (pObj->mPos[2] - pCf->mPos[2]))
                < sqrtf((pCf->mpTarget->mPos[0] - pCf->mPos[0]) * (pCf->mpTarget->mPos[0] - pCf->mPos[0]) + (pCf->mpTarget->mPos[2] - pCf->mPos[2]) * (pCf->mpTarget->mPos[2] - pCf->mPos[2]))) {
                pCf->mpTarget = pObj;
            }
        }
    }
    if ((pCf->mpNear = ctrl1d_obj_search2(pCtrl)) != 0) {
        pCtrl->mRno2 = 2;
        pCtrl->mRno3 = 0;
    } else if (!(pCf->mpTarget->mFlag & 8) && !(pCf->mpTarget->mCondition2 & 0x100000000UL)
               && ctrl1d_xz_dist(pCf->mpTarget->mPos, pCf->mPos) <= dist_max) {
        float y = pCf->mpTarget->mpModel->mBase_y + pCf->mpTarget->mHeight / 2.0f;
        if (ctrl1d_fabs(pCtrl->mPos[1] - y) < 2.0f) {
            pCtrl->mPos[1] = y;
        } else if (pCtrl->mPos[1] - y > 0.0f) {
            pCtrl->mPos[1] -= 2.0f;
        } else {
            pCtrl->mPos[1] += 2.0f;
        }
        pCtrl->mDir_y = (pCtrl->mDir_y + Calc_homing_dir_y(pCtrl->mPos, pCf->mpTarget->mPos, pCtrl->mDir_y, 192)) & 0xfff;
        Pos_set((classOBJ_MODEL *)pCtrl, 0.0f, 0.0f, 4.0f);
        if (pCf->mpTarget->mDown != 0) {
            DAT_00552230[0] &= ~0x20000000;
        } else {
            DAT_00552230[0] |= 0x20000000;
        }
    } else {
        pCf->mpTarget = 0;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
    }
    if (pCtrl->mpMark != 0 && pCtrl->mpMark != pCf->mpTarget) {
        if (pCtrl->mpMark->mMark & 0x200) {
            pCtrl->mpMark->mMark &= ~0x200;
        }
    }
    pCtrl->mpMark = pCf->mpTarget;
}

#endif
