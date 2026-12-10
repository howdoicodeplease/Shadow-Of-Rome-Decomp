// Recovered from c_adj_obj.cpp: prepare at 0x171ce0, 336 bytes.

#ifndef RECOVERED_PREPARE_CPP
#define RECOVERED_PREPARE_CPP

// Recovered from c_adj_obj.cpp: classADJ_OBJ::prepare at 0x171ce0, 336 bytes.
// Per-frame update of a collision object's entries: ages the flags, then
// places each active entry. A free entry follows the parent (its offset
// rotated by the parent's yaw); an entry bound to a matrix is transformed by
// it (optionally pinned to the parent's height). The previous position is
// then set to the new one.

#ifndef RECOVERED_ADJ_OBJ_PREPARE_CPP
#define RECOVERED_ADJ_OBJ_PREPARE_CPP

#include "include/vu0.h"

class classWORK_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;         // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;               // +0xb2
};

struct ADJ_OBJ_WORK {
    unsigned char mType;        // +0x0
    unsigned char mDisable;     // +0x1
    unsigned char _pad_2[2];
    float (*mpMat)[4];          // +0x4
    unsigned char _pad_8[0x38];
    sceVu0FVECTOR mPos;         // +0x40
    sceVu0FVECTOR mOld;         // +0x50
    sceVu0FVECTOR mOfs;         // +0x60
    unsigned char _pad_70[0x10];
    sceVu0FVECTOR mLocal;       // +0x80
    unsigned char _pad_90[0x10];
};

class classADJ_OBJ {
public:
    signed char mWork_num;          // +0x0
    signed char mEntry_num;         // +0x1
    unsigned char _pad_2[2];
    ADJ_OBJ_WORK *mpWork_adr;       // +0x4
    classWORK_CORE *mpParent;       // +0x8
    unsigned int mAttr;             // +0xc
    unsigned int mAttr_old;         // +0x10
    unsigned short mAdj_flag;       // +0x14
    unsigned short mAdj_flag_old;   // +0x16

    void prepare(void);
};

void Vu0_make_matrix_Y(float (*)[4], short);

void classADJ_OBJ::prepare(void)
{
    ADJ_OBJ_WORK *pWk;
    unsigned int i;

    mAdj_flag_old = mAdj_flag;
    mAdj_flag = 0;
    mAttr_old = mAttr;
    if (mEntry_num == 0 || mpWork_adr == 0) {
        return;
    }
    for (i = 0; i < mEntry_num; i++) {
        pWk = &mpWork_adr[i];
        if (pWk->mDisable == 0) {
            if (pWk->mpMat == 0) {
                sceVu0FMATRIX mat;
                sceVu0FVECTOR ofs;

                Vu0_make_matrix_Y(mat, mpParent->mDir_y);
                sceVu0ApplyMatrix(ofs, mat, pWk->mLocal);
                sceVu0AddVector(pWk->mPos, ofs, mpParent->mPos);
                pWk->mPos[3] = 1.0f;
            } else {
                pWk->mOfs[3] = 1.0f;
                sceVu0ApplyMatrix(pWk->mPos, pWk->mpMat, pWk->mLocal);
                if ((mAttr & 0x200) && mpParent != 0) {
                    pWk->mPos[1] = mpParent->mPos[1];
                }
            }
        }
        Vu0CopyVector(pWk->mOld, pWk->mPos);
        pWk->mOld[3] = 1.0f;
    }
}

#endif

#endif
