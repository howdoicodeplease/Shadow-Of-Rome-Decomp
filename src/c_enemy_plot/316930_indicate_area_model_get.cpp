// Recovered from c_enemy_plot.cpp: indicate_area_model_get at 0x316930, 404 bytes.
// group2: list walk with inlined indicate_area_in_check

#ifndef RECOVERED_INDICATE_AREA_MODEL_GET_CPP
#define RECOVERED_INDICATE_AREA_MODEL_GET_CPP

#include "include/vu0.h"

struct EMPLOT_INDICATE_AREA_WORK {
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR mPos;        // +0x10
    float mSize[3];            // +0x20
    float mRad;                // +0x2c
    sceVu0FMATRIX mMat;        // +0x30
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;       // +0x0
    unsigned char m1;
    unsigned char mId;         // +0x2
    unsigned char _pad_3[0x8d];
    sceVu0FVECTOR mPos;        // +0x90
};

struct OBJ_LIST {
    OBJ_LIST *pNext;
    classOBJ_MODEL *pObj;
};

extern OBJ_LIST *DAT_004e69e0[];

class classENEMY_PLOT {
public:
    int indicate_area_in_check(float *pos, EMPLOT_INDICATE_AREA_WORK *pWork);
    classOBJ_MODEL *indicate_area_model_get(EMPLOT_INDICATE_AREA_WORK *pWork, int group, int id);
};

extern "C" float Vu0_distance(float *, float *);

#define FABS(x) ((x) < 0.0f ? -(x) : (x))

inline int classENEMY_PLOT::indicate_area_in_check(float *pos, EMPLOT_INDICATE_AREA_WORK *pWork)
{
    sceVu0FVECTOR vec0;
    sceVu0FMATRIX invmat;

    if (!(Vu0_distance(pos, pWork->mPos) <= pWork->mRad))
        return 0;
    sceVu0InversMatrix(invmat, pWork->mMat);
    sceVu0ApplyMatrix(vec0, invmat, pos);
    if (FABS(vec0[0]) <= pWork->mSize[0] && FABS(vec0[1]) <= pWork->mSize[1] && FABS(vec0[2]) <= pWork->mSize[2])
        return 1;
    return 0;
}

classOBJ_MODEL *classENEMY_PLOT::indicate_area_model_get(EMPLOT_INDICATE_AREA_WORK *pWork, int group, int id)
{
    OBJ_LIST *pList;
    classOBJ_MODEL *pObj;

    for (pList = DAT_004e69e0[group]; pList; pList = pList->pNext) {
        pObj = pList->pObj;
        if (pObj->mFlag & 8) continue;
        if (pObj->mId != id && id != -1) continue;
        if (indicate_area_in_check(pObj->mPos, pWork)) return pObj;
    }
    return 0;
}

#endif
