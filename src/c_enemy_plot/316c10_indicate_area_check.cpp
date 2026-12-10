// Recovered from c_enemy_plot.cpp: indicate_area_check at 0x316c10, 412 bytes.
// indicate area: radius then inverse-matrix box test (absf inline)

// classENEMY_PLOT::indicate_area_check at 0x316c10, 412 bytes.

#ifndef RECOVERED_INDICATE_AREA_CHECK_CPP
#define RECOVERED_INDICATE_AREA_CHECK_CPP

#include "include/vu0.h"

struct EMPLOT_INDICATE_AREA_WORK {
    unsigned char m0;                   // +0x00
    unsigned char mId;                  // +0x01
    unsigned char mType;                // +0x02
    unsigned char _pad_3[0xd];
    sceVu0FVECTOR mPos;                 // +0x10
    float mSize[3];                     // +0x20
    float mRad;                         // +0x2c
    sceVu0FMATRIX mMtx;                 // +0x30
};

class classENEMY_PLOT {
public:
    unsigned char _pad_0[8];
    int mIndicate_area_num;                         // +0x8
    EMPLOT_INDICATE_AREA_WORK *mpIndicate_area_adr; // +0xc
    EMPLOT_INDICATE_AREA_WORK * indicate_area_check(float * pos, int id, int type);
};

float Vu0_distance(float *, float *);

static inline float absf(float f) { return f < 0.0f ? -f : f; }
static inline int area_in_check(EMPLOT_INDICATE_AREA_WORK *pWork, float *pos)
{
    sceVu0FVECTOR v;
    sceVu0FMATRIX m;

    if (!(Vu0_distance(pos, pWork->mPos) <= pWork->mRad)) {
        return 0;
    }
    sceVu0InversMatrix(m, pWork->mMtx);
    sceVu0ApplyMatrix(v, m, pos);
    if (absf(v[0]) <= pWork->mSize[0] && absf(v[1]) <= pWork->mSize[1] && absf(v[2]) <= pWork->mSize[2]) return 1;
    return 0;
}

EMPLOT_INDICATE_AREA_WORK * classENEMY_PLOT::indicate_area_check(float * pos, int id, int type)
{
    EMPLOT_INDICATE_AREA_WORK * pWork;
    int i;

    pWork = mpIndicate_area_adr;
    for (i = 0; i < mIndicate_area_num; i++, pWork++) {
        if (pWork->mId != id) {
            continue;
        }
        if (pWork->mType != type) {
            continue;
        }
        if (area_in_check(pWork, pos)) {
            return pWork;
        }
    }
    return 0;
}

#endif
