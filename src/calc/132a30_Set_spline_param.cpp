// Recovered from calc.cpp: Set_spline_param at 0x132a30, 196 bytes.
// group1 clean C

#ifndef RECOVERED_SET_SPLINE_PARAM_CPP
#define RECOVERED_SET_SPLINE_PARAM_CPP

// Recovered from calc.cpp: Set_spline_param at 0x132a30, 196 bytes.
// Spline coefficients: each of the first three columns of the control
// matrix is multiplied by the basis matrix.

#include "include/vu0.h"

extern sceVu0FMATRIX DAT_00427430;

void Set_spline_param(sceVu0FMATRIX vParam, sceVu0FMATRIX vData)
{
    sceVu0FVECTOR v;
    int i;

    for (i = 0; i < 3; i++) {
        v[0] = vData[0][i];
        v[1] = vData[1][i];
        v[2] = vData[2][i];
        v[3] = vData[3][i];
        sceVu0ApplyMatrix(v, DAT_00427430, v);
        vParam[0][i] = v[0];
        vParam[1][i] = v[1];
        vParam[2][i] = v[2];
        vParam[3][i] = v[3];
    }
}

#endif
