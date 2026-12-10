// Recovered from calc.cpp: Calc_point_for_segment at 0x131740, 332 bytes.
// group3 clean C

#ifndef RECOVERED_CALC_POINT_FOR_SEGMENT_CPP
#define RECOVERED_CALC_POINT_FOR_SEGMENT_CPP

#include "include/vu0.h"

int Calc_point_for_segment(float *is_point, float *vert1, float *vert2, float *point)
{
    sceVu0FVECTOR tmp1;
    sceVu0FVECTOR tmp2;
    float u;
    float t;

    sceVu0SubVector(tmp2, vert2, vert1);
    sceVu0MulVector(tmp1, tmp2, tmp2);
    u = tmp1[0] + tmp1[1] + tmp1[2];
    if (u <= 0.01f) {
        return 0;
    }
    sceVu0SubVector(tmp1, point, vert1);
    sceVu0MulVector(tmp1, tmp1, tmp2);
    t = tmp1[0] + tmp1[1] + tmp1[2];
    if (t < 0.01f || u < t) {
        return 0;
    }
    t = t / u;
    sceVu0ScaleVector(is_point, tmp2, t);
    sceVu0AddVector(is_point, is_point, vert1);
    return 1;
}

#endif
