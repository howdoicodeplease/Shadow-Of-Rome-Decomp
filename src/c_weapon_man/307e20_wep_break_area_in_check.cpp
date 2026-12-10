// Recovered from c_weapon_man.cpp: wep_break_area_in_check at 0x307e20, 724 bytes.

#ifndef RECOVERED_WEP_BREAK_AREA_IN_CHECK_CPP
#define RECOVERED_WEP_BREAK_AREA_IN_CHECK_CPP

// Recovered from c_weapon_man.cpp: classWEAPON_MAN::wep_break_area_in_check at 0x307e20, 724 bytes.
// Checks whether a position lies in one of the weapon break areas. Each area
// has its own matrix; the position is moved into the area's space and tested
// by its shape: 0 inside a box, 1 outside a box, 2 inside a cylinder, 3
// outside a cylinder. Returns 1 for the first area that matches, else 0.

#include "include/vu0.h"

struct WEP_BREAK_AREA_WORK {
    unsigned int mType;             // +0x0
    unsigned char _pad_4[0x1c];
    float mSize[3];                 // +0x20
    unsigned char _pad_2c[4];
    sceVu0FMATRIX mMat;             // +0x30
};

class classWEAPON_MAN {
public:
    unsigned char _pad_0[4];
    int mWep_break_area_num;        // +0x4
    WEP_BREAK_AREA_WORK *mpWep_break_area_adr; // +0x8
    int wep_break_area_in_check(float *pos);
};

extern "C" void sceVu0InversMatrix(float (*m0)[4], float (*m1)[4]);
extern "C" void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);

static inline float wep_fabs(float x)
{
    return x < 0.0f ? -x : x;
}

int classWEAPON_MAN::wep_break_area_in_check(float *pos)
{
    sceVu0FVECTOR vec0;
    sceVu0FMATRIX invmat;
    WEP_BREAK_AREA_WORK *pWork;
    int i;

    pWork = mpWep_break_area_adr;
    if (pWork == 0 || mWep_break_area_num == 0) {
        return 0;
    }
    for (i = 0; i < mWep_break_area_num; i++, pWork++) {
        sceVu0InversMatrix(invmat, pWork->mMat);
        sceVu0ApplyMatrix(vec0, invmat, pos);
        switch (pWork->mType & 0xf) {
        case 0:
            if (wep_fabs(vec0[0]) <= pWork->mSize[0] && wep_fabs(vec0[1]) <= pWork->mSize[1]
                && wep_fabs(vec0[2]) <= pWork->mSize[2]) {
                return 1;
            }
            break;
        case 1:
            if (!(wep_fabs(vec0[0]) <= pWork->mSize[0]) || !(wep_fabs(vec0[1]) <= pWork->mSize[1])
                || !(wep_fabs(vec0[2]) <= pWork->mSize[2])) {
                return 1;
            }
            break;
        case 2:
            if (wep_fabs(vec0[0]) <= pWork->mSize[0]
                && vec0[0] * vec0[0] + vec0[2] * vec0[2] <= pWork->mSize[0] * pWork->mSize[0]) {
                return 1;
            }
            break;
        case 3:
            if (!(wep_fabs(vec0[0]) <= pWork->mSize[0])) {
                return 1;
            }
            if (!(vec0[0] * vec0[0] + vec0[2] * vec0[2] <= pWork->mSize[0] * pWork->mSize[0])) {
                return 1;
            }
            break;
        }
    }
    return 0;
}

#endif
