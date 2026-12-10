// Recovered from calc.cpp: Set_spline_param_direct at 0x132930, 244 bytes.
// group1 clean C

#ifndef RECOVERED_SET_SPLINE_PARAM_DIRECT_CPP
#define RECOVERED_SET_SPLINE_PARAM_DIRECT_CPP

// Recovered from calc.cpp: Set_spline_param_direct at 0x132930, 244 bytes.
// Spline coefficients from four control points given one by one: each of
// x, y, z across the points is multiplied by the basis matrix.

#include "include/vu0.h"

extern sceVu0FMATRIX DAT_00427470;

void Set_spline_param_direct(sceVu0FMATRIX vParam, sceVu0FVECTOR vData0, sceVu0FVECTOR vData1, sceVu0FVECTOR vData2, sceVu0FVECTOR vData3)
{
    sceVu0FVECTOR v;
    int i;

    for (i = 0; i < 3; i++) {
        v[0] = vData0[i];
        v[1] = vData1[i];
        v[2] = vData2[i];
        v[3] = vData3[i];
        sceVu0ApplyMatrix(v, DAT_00427470, v);
        vParam[0][i] = v[0];
        vParam[1][i] = v[1];
        vParam[2][i] = v[2];
        vParam[3][i] = v[3];
    }
}

#endif
