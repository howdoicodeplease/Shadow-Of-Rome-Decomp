// Recovered from calc.cpp: Vu0_inter_vector_matrix at 0x132510, 376 bytes.
// group3 clean C

// Vu0_inter_vector_matrix at 0x132510 (calc.cpp).
// Rotation matrix that turns unit vector v0 onto unit vector v1.

#ifndef RECOVERED_VU0_INTER_VECTOR_MATRIX_CPP
#define RECOVERED_VU0_INTER_VECTOR_MATRIX_CPP

#include "include/vu0.h"

void Vu0_inter_vector_matrix(sceVu0FMATRIX m, float *v0, float *v1)
{
    sceVu0FVECTOR vn;
    float c0;
    float c1;
    float xy;
    float yz;
    float zx;

    c0 = sceVu0InnerProduct(v0, v1);
    if (c0 == -1.0f) {
        sceVu0UnitMatrix(m);
        return;
    }
    c1 = 1.0f / (1.0f + c0);
    sceVu0OuterProduct(vn, v0, v1);
    xy = c1 * (vn[0] * vn[1]);
    yz = c1 * (vn[1] * vn[2]);
    zx = c1 * (vn[2] * vn[0]);
    m[0][0] = c0 + c1 * (vn[0] * vn[0]);
    m[1][0] = xy - vn[2];
    m[2][0] = zx + vn[1];
    m[3][0] = 0.0f;
    m[0][1] = xy + vn[2];
    m[1][1] = c0 + c1 * (vn[1] * vn[1]);
    m[2][1] = yz - vn[0];
    m[3][1] = 0.0f;
    m[0][2] = zx - vn[1];
    m[1][2] = yz + vn[0];
    m[2][2] = c0 + c1 * (vn[2] * vn[2]);
    m[3][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}

#endif
