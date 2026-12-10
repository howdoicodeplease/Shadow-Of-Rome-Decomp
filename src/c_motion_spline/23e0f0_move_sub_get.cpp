// Recovered from c_motion_spline.cpp: move_sub_get at 0x23e0f0, 112 bytes.
// move_sub_get

#ifndef RECOVERED_MOVE_SUB_GET_CPP
#define RECOVERED_MOVE_SUB_GET_CPP

#include "include/vu0.h"

struct SPLINE_MOTION_WORK {
    unsigned char _pad_0[0x20];
    sceVu0FVECTOR m20;             // +0x20
};

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[0x1d0];
    unsigned int mp1d0;            // +0x1d0
    unsigned char _pad_1d4[0x1f8 - 0x1d4];
    signed char m1f8[4];           // +0x1f8
    void move_sub_get(float * fv, unsigned int work_attr);
};

void classMOTION_SPLINE::move_sub_get(float * fv, unsigned int work_attr)
{
    SPLINE_MOTION_WORK * pSmw;
    int idx;

    idx = m1f8[work_attr & 3];
    if (idx < 0) {
        pSmw = 0;
    } else {
        pSmw = (SPLINE_MOTION_WORK *)(mp1d0 + idx * 816);
    }
    if (pSmw) {
        sceVu0CopyVector(fv, pSmw->m20);
    } else {
        fv[0] = 0.0f;
        fv[1] = 0.0f;
        fv[2] = 0.0f;
        fv[3] = 0.0f;
    }
}

#endif
