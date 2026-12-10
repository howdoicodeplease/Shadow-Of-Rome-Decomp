// Recovered from c_adj_obj.cpp: work_pos_set at 0x171b20, 356 bytes.

// Recovered from c_adj_obj.cpp: classADJ_OBJ::work_pos_set at 0x171b20, 356 bytes.
// Updates each adjust work: scales its size, then places it either from the
// parent's position and heading or through its own matrix (optionally at the
// parent's height). The old position follows the new one on the first frame
// or when attribute bit 0 was just cleared.

#ifndef RECOVERED_WORK_POS_SET_CPP
#define RECOVERED_WORK_POS_SET_CPP

#include "include/vu0.h"

class classWORK_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
};

struct ADJ_OBJ_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char mFlag_old;        // +0x1
    unsigned char _pad_2[2];
    float (*mpMat)[4];              // +0x4
    unsigned char _pad_8[8];
    sceVu0FVECTOR mScale;           // +0x10
    sceVu0FVECTOR mSize;            // +0x20
    sceVu0FVECTOR mSize_base;       // +0x30
    sceVu0FVECTOR mPos;             // +0x40
    sceVu0FVECTOR mPos_old;         // +0x50
    sceVu0FVECTOR mOfs;             // +0x60
    unsigned char _pad_70[0x10];
    sceVu0FVECTOR mOfs_calc;        // +0x80
    unsigned char _pad_90[4];
    unsigned char mHit;             // +0x94
    unsigned char _pad_95[0xb];
};

class classADJ_OBJ {
public:
    unsigned char _pad_0[1];
    signed char mEntry_num;         // +0x1
    unsigned char _pad_2[2];
    ADJ_OBJ_WORK *mpWork_adr;       // +0x4
    classWORK_CORE *mpParent;       // +0x8
    unsigned int mAttr;             // +0xc
    unsigned int mAttr_old;         // +0x10

    void work_pos_set(void);
};

void Vu0_make_matrix_Y(float (*m)[4], short ang);

void classADJ_OBJ::work_pos_set(void)
{
    ADJ_OBJ_WORK *pWk;
    int i;

    pWk = mpWork_adr;
    for (i = 0; i < mEntry_num; i++, pWk++) {
        sceVu0MulVector(pWk->mSize, pWk->mScale, pWk->mSize_base);
        pWk->mSize[3] = 1.0f;
        sceVu0CopyVector(pWk->mOfs_calc, pWk->mOfs);
        pWk->mOfs_calc[3] = 1.0f;
        pWk->mHit = 0;
        if (pWk->mpMat == 0) {
            sceVu0FMATRIX mat;
            sceVu0FVECTOR ofs;

            Vu0_make_matrix_Y(mat, mpParent->mDir_y);
            sceVu0ApplyMatrix(ofs, mat, pWk->mOfs_calc);
            sceVu0AddVector(pWk->mPos, ofs, mpParent->mPos);
            pWk->mPos[3] = 1.0f;
        } else {
            pWk->mOfs[3] = 1.0f;
            sceVu0ApplyMatrix(pWk->mPos, pWk->mpMat, pWk->mOfs_calc);
            if ((mAttr & 0x200) && mpParent != 0) {
                pWk->mPos[1] = mpParent->mPos[1];
            }
        }
        if (pWk->mFlag_old == 0 || (mAttr_old & ~mAttr & 1)) {
            Vu0CopyVectorMove(pWk->mPos_old, pWk->mPos);
        }
        pWk->mFlag_old = pWk->mFlag;
    }
}

#endif
