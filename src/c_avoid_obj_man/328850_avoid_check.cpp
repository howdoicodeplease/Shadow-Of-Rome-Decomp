// Recovered from c_avoid_obj_man.cpp: avoid_check at 0x328850, 620 bytes.
// avoid_check

#ifndef RECOVERED_AVOID_CHECK_CPP
#define RECOVERED_AVOID_CHECK_CPP

// Recovered from c_avoid_obj_man.cpp: classAVOID_OBJ_MAN::avoid_check at
// 0x328850, 620 bytes. Checks an avoider against last frame's queue of
// obstacles (the queue not being filled this frame). An obstacle counts
// when its vertical span overlaps the avoider's, the avoider is inside its
// radius across the ground, and the avoider faces it (within 1024 of the
// direction to it). Each one adds the way to the obstacle turned a quarter
// turn away from the avoider's facing. When any counts, the summed
// direction is normalised into the avoider and it proposes to avoid for
// 60 frames. Returns whether it does.

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
};

struct AVOID_OBJ_QUE {
    classOBJ_MODEL * pObj;         // +0x00
    signed char flag;              // +0x04
    unsigned char _pad_5[0x10 - 5];
    sceVu0FVECTOR pos;             // +0x10
    float radius;                  // +0x20
    float height;                  // +0x24
    unsigned char _pad_28[8];
};

class classAVOID_OBJ {
public:
    classOBJ_MODEL * mpParent;     // +0x00
    signed char mEnable_flag;      // +0x04
    unsigned char _pad_5[0x54 - 5];
    float mHeight;                 // +0x54
    unsigned char _pad_58[0x60 - 0x58];
    int mAvoid_propose;            // +0x60
    short mPropose_time;           // +0x64
    unsigned char _pad_66[0x70 - 0x66];
    sceVu0FVECTOR mAvoid_vec;      // +0x70
};

class classAVOID_OBJ_MAN {
public:
    AVOID_OBJ_QUE mQue[2][64];     // +0x0000
    short mQue_num[2];             // +0x1800
    signed char mQue_index;        // +0x1804
    int avoid_check(classAVOID_OBJ * pAvoid);
};

extern "C" float sqrtf(float);
extern "C" short Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);
extern "C" int Dir_diff_get(int, int);
extern "C" void Vu0_make_matrix_Y(void *, short);

int classAVOID_OBJ_MAN::avoid_check(classAVOID_OBJ * pAvoid)
{
    AVOID_OBJ_QUE * pQue;
    classOBJ_MODEL * pObj;
    sceVu0FVECTOR avoid_vec0 = {0};
    sceVu0FVECTOR avoid_vec1;
    sceVu0FMATRIX mat;
    int i;
    int propose = 0;
    int local_propose;
    short dir;

    if (!pAvoid->mEnable_flag) {
        return 0;
    }
    pQue = mQue[mQue_index ^ 1];
    for (i = 0; i < mQue_num[mQue_index ^ 1]; i++, pQue++) {
        pObj = pAvoid->mpParent;
        if (pQue->pObj == pObj) {
            continue;
        }
        local_propose = 0;
        switch (pQue->flag) {
        case 0:
            if (pObj->mPos[1] <= pQue->pos[1] + pQue->height
                && !(pObj->mPos[1] + pAvoid->mHeight < pQue->pos[1])
                && sqrtf((pQue->pos[0] - pObj->mPos[0]) * (pQue->pos[0] - pObj->mPos[0])
                       + (pQue->pos[2] - pObj->mPos[2]) * (pQue->pos[2] - pObj->mPos[2])) <= pQue->radius) {
                local_propose = 1;
                dir = Dir_get(pObj->mPos[0], pObj->mPos[2], pQue->pos[0], pQue->pos[2]);
                if (Dir_ck(pObj->mDir_y, dir, 1024)) {
                    local_propose = 0;
                }
                if (local_propose == 1) {
                    sceVu0SubVector(avoid_vec1, pQue->pos, pObj->mPos);
                    Vu0_make_matrix_Y(mat, Dir_diff_get(pObj->mDir_y, dir) < 0 ? 1024 : -1024);
                    sceVu0ApplyMatrix(avoid_vec1, mat, avoid_vec1);
                }
            }
            break;
        }
        switch (local_propose) {
        case 1:
            sceVu0AddVector(avoid_vec0, avoid_vec0, avoid_vec1);
            break;
        }
        propose |= local_propose;
    }
    pAvoid->mAvoid_propose = propose;
    if (propose) {
        pAvoid->mPropose_time = 60;
        sceVu0Normalize(pAvoid->mAvoid_vec, avoid_vec0);
    }
    return propose;
}

#endif
