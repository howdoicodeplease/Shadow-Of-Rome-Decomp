// Recovered from ctrl1d.cpp: ctrl1d_move_wait at 0x38beb0, 612 bytes.

#ifndef RECOVERED_CTRL1D_MOVE_WAIT_CPP
#define RECOVERED_CTRL1D_MOVE_WAIT_CPP

// Recovered from ctrl1d.cpp: ctrl1d_move_wait at 0x38beb0, 612 bytes.
// Controller 1d wait state. If any active type-28 object lies within 500
// units (in XZ) of the home point, it remembers the nearest one and moves on
// to state 2. Otherwise, if a work is found near the controller (250/500) and
// is not held, it moves on to state 1. Otherwise it drifts back to the home
// height by 2 units a frame, turns towards home, steps forward by 3, and
// sets event flag 29 while within 250 units of home (clearing it otherwise).

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1;
    unsigned char mKind;            // +0x2
    unsigned char _pad_3[0x2d];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x58];
    sceVu0FVECTOR mPos;             // +0x90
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

void ctrl1d_move_wait(classCTRL * pCtrl)
{
    CTRL1D_FREE * pCf;
    classOBJ_MODEL * pNear;

    pCf = pCtrl->mpFree;
    pNear = ctrl1d_obj_search(pCf);
    pCf->mpNear = pNear;
    if (pNear != 0) {
        pCtrl->mRno2 = 2;
        pCtrl->mRno3 = 0;
        return;
    }
    if ((pCf->mpTarget = ctrl1d_near_work_search(pCtrl, 250.0f, 500.0f)) != 0 && !(pCf->mpTarget->mCondition2 & 0x100000000UL)) {
        pCtrl->mRno2 = 1;
        pCtrl->mRno3 = 0;
        return;
    }
    if (ctrl1d_fabs(pCtrl->mPos[1] - pCf->mPos[1]) < 2.0f) {
        pCtrl->mPos[1] = pCf->mPos[1];
    } else if (pCtrl->mPos[1] - pCf->mPos[1] > 0.0f) {
        pCtrl->mPos[1] -= 2.0f;
    } else {
        pCtrl->mPos[1] += 2.0f;
    }
    pCtrl->mDir_y = (pCtrl->mDir_y + Calc_homing_dir_y(pCtrl->mPos, pCf->mPos, pCtrl->mDir_y, 128)) & 0xfff;
    Pos_set((classOBJ_MODEL *)pCtrl, 0.0f, 0.0f, 3.0f);
    if (ctrl1d_xz_dist(pCtrl->mPos, pCf->mPos) < 250.0f) {
        DAT_00552230[0] |= 0x20000000;
    } else {
        DAT_00552230[0] &= ~0x20000000;
    }
}

#endif
