// Recovered from c_adj_scr.cpp: adj_pos_calc_rot at 0x154fc0, 588 bytes.
// adj_pos_calc_rot: clone of adj_pos_calc_XZ + cross_check

// Recovered from c_adj_scr.cpp: adj_pos_calc_rot at 0x154fc0, 588 bytes.
// The rotating-cylinder version of adj_pos_calc_XZ. After pushing the
// cylinder out of the hit, the owner model is turned to face from its pivot
// to the new position, and the new position is rebuilt as the pivot plus
// the form's offset rotated by the owner's new Y angle (for owner types 0,
// 1, 2, 4 and 8).

#ifndef RECOVERED_ADJ_POS_CALC_ROT_CPP
#define RECOVERED_ADJ_POS_CALC_ROT_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[1];
    unsigned char mType;            // +0x1
    unsigned char _pad_2[0xb0];
    short mRot_y;                   // +0xb2
};

struct ADJ_SCR_FORM_WORK {
    unsigned char _pad_0[0x10];
    float mRadius;                  // +0x10
    unsigned char _pad_14[0x2c];
    sceVu0FVECTOR mOffset;          // +0x40
};

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[0x28];
    unsigned int mFlag;             // +0x28
    unsigned char _pad_2c[4];
    sceVu0FVECTOR mNormal;          // +0x30
};

float Vu0_distance(float *v0, float *v1);
short Dir_get(float x0, float z0, float x1, float z1);
void Vu0_make_matrix_Y(float (*m)[4], short rot);

class classADJ_SCR_CYLINDER {
public:
    unsigned char _pad_0[4];
    classOBJ_MODEL *mpObj;          // +0x4
    float *mpPivot;                 // +0x8
    unsigned char _pad_c[0x24];
    sceVu0FVECTOR mPos;             // +0x30
    unsigned char _pad_40[0x10];
    sceVu0FVECTOR mPos_old;         // +0x50
    int adj_pos_calc_rot(float *new_pos, float *is_pos, ADJ_SCR_FORM_WORK *pForm, ADJ_SCR_PRIM_POLY3 *pPoly);
};

int classADJ_SCR_CYLINDER::adj_pos_calc_rot(float *new_pos, float *is_pos, ADJ_SCR_FORM_WORK *pForm, ADJ_SCR_PRIM_POLY3 *pPoly)
{
    sceVu0FVECTOR adjvec1 = {0.0f, 0.0f, 0.0f, 0.0f};
    sceVu0FVECTOR vec;
    sceVu0FVECTOR vec2;
    sceVu0FVECTOR pos_xz;
    sceVu0FVECTOR pos_old_xz;
    sceVu0FVECTOR is_pos_xz;
    float dis;
    float inner;
    int adj_flag = 0;
    classOBJ_MODEL *pObj;

    adjvec1[1] = 0.0f;
    sceVu0CopyVector(pos_xz, mPos);
    sceVu0CopyVector(pos_old_xz, mPos_old);
    sceVu0CopyVector(is_pos_xz, is_pos);
    pos_xz[1] = pos_old_xz[1] = is_pos_xz[1] = 0.0f;
    dis = Vu0_distance(is_pos_xz, pos_xz);
    sceVu0SubVector(vec, pos_xz, is_pos_xz);
    sceVu0Normalize(vec, vec);
    sceVu0SubVector(vec2, pos_old_xz, is_pos_xz);
    sceVu0Normalize(vec2, vec2);
    if (pPoly->mFlag & 0x20) {
        sceVu0CopyVector(vec2, pPoly->mNormal);
    }
    inner = sceVu0InnerProduct(vec, vec2);
    if (inner < 0.0f) {
        sceVu0ScaleVector(vec, vec, -1.0f);
    } else {
        dis = -dis;
    }
    dis = 2.0f + (pForm->mRadius + dis);
    sceVu0ScaleVector(adjvec1, vec, dis);
    sceVu0AddVector(new_pos, adjvec1, mPos);
    pObj = mpObj;
    if (pObj != 0) {
        pObj->mRot_y = Dir_get(mpPivot[0], mpPivot[2], new_pos[0], new_pos[2]);
        classOBJ_MODEL *pOwner = mpObj;
        sceVu0CopyVector(pos_xz, pForm->mOffset);
        if (pOwner != 0) {
            switch (pOwner->mType) {
            case 0:
            case 1:
            case 2:
            case 4:
            case 8: {
                sceVu0FMATRIX m;
                Vu0_make_matrix_Y(m, pOwner->mRot_y);
                sceVu0ApplyMatrix(pos_xz, m, pForm->mOffset);
                break;
            }
            }
        }
        sceVu0AddVector(new_pos, mpPivot, pos_xz);
    }
    adj_flag |= 1;
    return adj_flag;
}

#endif
