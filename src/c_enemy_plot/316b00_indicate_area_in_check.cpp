// Recovered from c_enemy_plot.cpp: indicate_area_in_check at 0x316b00, 260 bytes.
// indicate_area_in_check

#ifndef RECOVERED_INDICATE_AREA_IN_CHECK_CPP
#define RECOVERED_INDICATE_AREA_IN_CHECK_CPP

// classENEMY_PLOT::indicate_area_in_check at 0x316b00 (260 bytes, c_enemy_plot.cpp).

#include "include/vu0.h"

struct EMPLOT_INDICATE_AREA_WORK {
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR mPos;        // +0x10
    float mSize[3];            // +0x20
    float mRad;                // +0x2c
    sceVu0FMATRIX mMat;        // +0x30
};

class classENEMY_PLOT {
public:
    int indicate_area_in_check(float * pos, EMPLOT_INDICATE_AREA_WORK * pWork);
};

extern "C" float Vu0_distance(float *, float *);

#define FABS(x) ((x) < 0.0f ? -(x) : (x))

int classENEMY_PLOT::indicate_area_in_check(float * pos, EMPLOT_INDICATE_AREA_WORK * pWork)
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

#endif
