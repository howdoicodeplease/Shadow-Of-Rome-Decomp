// Recovered from c_adj_obj.cpp: work_set at 0x171ef0, 476 bytes.

#ifndef RECOVERED_WORK_SET_CPP
#define RECOVERED_WORK_SET_CPP

// Recovered from c_adj_obj.cpp: classADJ_OBJ::work_set at 0x171ef0, 476 bytes.
// Adds one adjust work: size, matrix (the parent's own matrix when none is
// given) and offset (origin when none is given). Without a matrix, places
// the work at the parent position plus the offset rotated by the parent's
// Y direction; otherwise transforms the offset by the matrix, optionally
// keeping the parent's height. Returns the work, or 0 when the table is full.

#include "include/vu0.h"

struct ADJ_OBJ_WORK {
    signed char mFlag;              // +0x0
    signed char mHit_flag;          // +0x1
    signed char mHit_flag_old;      // +0x2
    unsigned char _pad_3;
    float (*pMat)[4][4];            // +0x4
    short mHit_cnt;                 // +0x8
    unsigned char _pad_a[6];
    sceVu0FVECTOR mSize;            // +0x10
    sceVu0FVECTOR mSize_org;        // +0x20
    float mScale_x;                 // +0x30
    float mScale_y;                 // +0x34
    float mScale_z;                 // +0x38
    unsigned char _pad_3c[4];
    sceVu0FVECTOR mPos;             // +0x40
    sceVu0FVECTOR mOld;             // +0x50
    sceVu0FVECTOR mOffset;          // +0x60
    unsigned char _pad_70[0x10];
    sceVu0FVECTOR mOffset_org;      // +0x80
    unsigned char _pad_90[0x10];
};

class classWORK_CORE {
public:
    unsigned char _pad_0[0x60];
    sceVu0FMATRIX mMat;             // +0x60
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
};

class classOBJ_POS {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classADJ_OBJ {
public:
    signed char mWork_num;          // +0x0
    signed char mEntry_num;         // +0x1
    unsigned char _pad_2[2];
    ADJ_OBJ_WORK *mpWork_adr;       // +0x4
    classWORK_CORE *mpParent;       // +0x8
    unsigned int mAttr;             // +0xc

    ADJ_OBJ_WORK *work_set(float (*pSize)[4], float (*pMat)[4][4], float (*pOffset)[4]);
};

extern float DAT_0042bca0[4];
void Vu0_make_matrix_Y(float (*m)[4], short ry);
extern "C" void sceVu0AddVector(float *v0, float *v1, float *v2);

ADJ_OBJ_WORK *classADJ_OBJ::work_set(float (*pSize)[4], float (*pMat)[4][4], float (*pOffset)[4])
{
    ADJ_OBJ_WORK *pWk;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR vec;

    if (mpWork_adr == 0) return 0;
    if (!(mEntry_num < mWork_num)) return 0;
    pWk = &mpWork_adr[mEntry_num];
    pWk->mFlag = 1;
    pWk->mHit_flag = 0;
    pWk->mHit_flag_old = 0;
    pWk->pMat = pMat ? pMat : &mpParent->mMat;
    pWk->mScale_x = 1.0f;
    pWk->mScale_y = 1.0f;
    pWk->mScale_z = 1.0f;
    pWk->mHit_cnt = 0;
    sceVu0CopyVector(pWk->mOffset, pOffset ? *pOffset : DAT_0042bca0);
    pWk->mOffset[3] = 1.0f;
    sceVu0CopyVector(pWk->mOffset_org, pWk->mOffset);
    pWk->mOffset_org[3] = 1.0f;
    sceVu0CopyVector(pWk->mSize, *pSize);
    pWk->mSize[3] = 1.0f;
    sceVu0CopyVector(pWk->mSize_org, *pSize);
    pWk->mSize_org[3] = 1.0f;
    if (pWk->pMat == 0) {
        Vu0_make_matrix_Y(mat, mpParent->mDir_y);
        sceVu0ApplyMatrix(vec, mat, pWk->mOffset_org);
        sceVu0AddVector(pWk->mPos, vec, ((classOBJ_POS *)mpParent)->mPos);
        pWk->mPos[3] = 1.0f;
    } else {
        pWk->mOffset[3] = 1.0f;
        sceVu0ApplyMatrix(pWk->mPos, *pWk->pMat, pWk->mOffset_org);
        if ((mAttr & 0x200) && mpParent != 0) {
            pWk->mPos[1] = ((classOBJ_POS *)mpParent)->mPos[1];
        }
    }
    sceVu0CopyVector(pWk->mOld, pWk->mPos);
    pWk->mOld[3] = 1.0f;
    mEntry_num++;
    return pWk;
}

#endif
