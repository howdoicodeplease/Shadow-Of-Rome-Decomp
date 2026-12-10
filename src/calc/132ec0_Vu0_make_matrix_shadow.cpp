// Recovered from calc.cpp: Vu0_make_matrix_shadow at 0x132ec0, 376 bytes.
// big10 clean C

// Recovered from calc.cpp: Vu0_make_matrix_shadow at 0x132ec0.
// Planar projection (shadow) matrix for plane (a, b, c, d) and light
// direction: m = I - (dir / (plane . dir)) * plane, column per light axis.

#ifndef RECOVERED_VU0_MAKE_MATRIX_SHADOW_CPP
#define RECOVERED_VU0_MAKE_MATRIX_SHADOW_CPP

#include "include/vu0.h"

void Vu0_make_matrix_shadow(float (*m)[4], float *plane, float *light_dir)
{
    sceVu0FVECTOR dir;

    sceVu0ScaleVector(dir, light_dir, 1.0f / sceVu0InnerProduct(plane, light_dir));
    m[0][0] = 1.0f - dir[0] * plane[0];
    m[1][0] = -dir[0] * plane[1];
    m[2][0] = -dir[0] * plane[2];
    m[3][0] = -dir[0] * plane[3];
    m[0][1] = -dir[1] * plane[0];
    m[1][1] = 1.0f - dir[1] * plane[1];
    m[2][1] = -dir[1] * plane[2];
    m[3][1] = -dir[1] * plane[3];
    m[0][2] = -dir[2] * plane[0];
    m[1][2] = -dir[2] * plane[1];
    m[2][2] = 1.0f - dir[2] * plane[2];
    m[3][2] = -dir[2] * plane[3];
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}

#endif
