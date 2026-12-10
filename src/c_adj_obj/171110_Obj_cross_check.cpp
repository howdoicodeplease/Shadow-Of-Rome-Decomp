// Recovered from c_adj_obj.cpp: Obj_cross_check at 0x171110, 556 bytes.

#ifndef RECOVERED_OBJ_CROSS_CHECK_CPP
#define RECOVERED_OBJ_CROSS_CHECK_CPP

// Recovered from c_adj_obj.cpp: Obj_cross_check at 0x171110, 556 bytes.
// Tests the segment pos0-pos1 against every other live object's adjust
// works: objects with attribute bit 0x2000 (and not bit 0) are checked as
// boxes (attribute bit 1) or as cylinders, each work placed by its matrix
// and offset. Returns 1 on the first hit.

#include "include/vu0.h"

class classWORK_CORE;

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

class classADJ_OBJ {
public:
    signed char mWork_num;          // +0x0
    signed char mEntry_num;         // +0x1
    unsigned char _pad_2[2];
    ADJ_OBJ_WORK *mpWork_adr;       // +0x4
    classWORK_CORE *mpParent;       // +0x8
    unsigned int mAttr;             // +0xc
};

class classOBJ_MODEL {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char _pad_1[0x27f];
    classADJ_OBJ mAdj;              // +0x280
};

class WORK_MAN_LIST {
public:
    WORK_MAN_LIST *mpNext;          // +0x0
    classOBJ_MODEL *mpWork;         // +0x4
};

class classWORK_MAN {
public:
    unsigned char _pad_0[0x20];
    WORK_MAN_LIST *mpList;          // +0x20
};

extern classWORK_MAN DAT_004e69e0;
extern "C" void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
extern "C" void sceVu0TransMatrix(float (*m0)[4], float (*m1)[4], float *tv);
extern "C" int Cube_cross_check(void *, float *, float *, float *, int);
extern "C" int Cylinder_segment_cross_check(void *, float *, float *, float *);

int Obj_cross_check(classWORK_CORE * pMain_work, float * pos0, float * pos1)
{
    WORK_MAN_LIST * pList;
    classADJ_OBJ * pAdj_om;
    classOBJ_MODEL * pOm;
    sceVu0FVECTOR hpos;
    sceVu0FVECTOR dpos;
    sceVu0FVECTOR size;
    sceVu0FVECTOR vec;
    sceVu0FMATRIX m;
    ADJ_OBJ_WORK * pAdj_wk;
    int i;

    sceVu0CopyVector(hpos, pos0);
    sceVu0CopyVector(dpos, pos1);
    hpos[3] = dpos[3] = 1.0f;
    for (pList = DAT_004e69e0.mpList; pList != 0; pList = pList->mpNext) {
        pOm = pList->mpWork;
        pAdj_om = &pOm->mAdj;
        if ((classWORK_CORE *)pOm == pMain_work) continue;
        if (!pOm->mBe_flag) continue;
        if (!pAdj_om->mEntry_num) continue;
        if ((pAdj_wk = pAdj_om->mpWork_adr) == 0) continue;
        if (pAdj_om->mAttr & 1) continue;
        if (!(pAdj_om->mAttr & 0x2000)) continue;
        if (pAdj_om->mAttr & 2) {
            for (i = 0; i < pAdj_om->mEntry_num; i++, pAdj_wk++) {
                Vu0CopyVectorMove(vec, pAdj_wk->mOffset_org);
                vec[3] = 0.0f;
                sceVu0ApplyMatrix(vec, *pAdj_wk->pMat, vec);
                sceVu0TransMatrix(m, *pAdj_wk->pMat, vec);
                size[0] = pAdj_wk->mSize[0];
                size[1] = pAdj_wk->mSize[1];
                size[2] = pAdj_wk->mSize[2];
                if (Cube_cross_check(m, size, hpos, dpos, 1)) return 1;
            }
        } else {
            for (i = 0; i < pAdj_om->mEntry_num; i++, pAdj_wk++) {
                Vu0CopyVectorMove(vec, pAdj_wk->mOffset_org);
                vec[3] = 0.0f;
                sceVu0ApplyMatrix(vec, *pAdj_wk->pMat, vec);
                sceVu0TransMatrix(m, *pAdj_wk->pMat, vec);
                size[0] = pAdj_wk->mSize[0];
                size[1] = pAdj_wk->mSize[1];
                size[2] = pAdj_wk->mSize[2];
                if (Cylinder_segment_cross_check(m, size, hpos, dpos)) return 1;
            }
        }
    }
    return 0;
}

#endif
