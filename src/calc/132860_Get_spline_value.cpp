// Recovered from calc.cpp: Get_spline_value at 0x132860, 200 bytes.
// Horner cubic with the VU0 add helper

#ifndef RECOVERED_GET_SPLINE_VALUE_CPP
#define RECOVERED_GET_SPLINE_VALUE_CPP

#include "include/vu0.h"

extern "C" void Get_spline_value(sceVu0FVECTOR pv, sceVu0FMATRIX vParam, float ratio);

extern "C" void Get_spline_value(sceVu0FVECTOR pv, sceVu0FMATRIX vParam, float ratio)
{
    sceVu0FVECTOR t3;
    sceVu0FVECTOR t2;
    sceVu0FVECTOR t1;
    float s;

    s = ratio;
    s *= 3.0f;
    sceVu0ScaleVector(t3, vParam[3], s);
    Vu0AddVector(pv, vParam[2], t3);
    sceVu0ScaleVector(t2, pv, s);
    Vu0AddVector(pv, vParam[1], t2);
    sceVu0ScaleVector(t1, pv, s);
    Vu0AddVector(pv, vParam[0], t1);
    pv[3] = 1.0f;
}

#endif
