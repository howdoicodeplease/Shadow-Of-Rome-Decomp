// Recovered from calc.cpp: Vu0_make_matrix_XY at 0x133330, 176 bytes.
// Clean C (no inline asm outside vu0.h).

#include "include/vu0.h"
// Recovered from calc.cpp: Vu0_make_matrix_XY at 0x133330, 176 bytes.
// Retail debug line order for the four table lookups, with one inline VU store

#ifndef RECOVERED_VU0_MAKE_MATRIX_XY_CPP
#define RECOVERED_VU0_MAKE_MATRIX_XY_CPP

extern float DAT_004232f0[];

void Vu0_make_matrix_XY(float (*m)[4], short x, short y)
{
    float sx, sy, cx, cy;
    sx = DAT_004232f0[x & 0xfff];
    cx = DAT_004232f0[(x + 0x400) & 0xfff];
    sy = DAT_004232f0[y & 0xfff];
    cy = DAT_004232f0[(y + 0x400) & 0xfff];

    m[0][0] = cy;      m[0][1] = 0.0f; m[0][2] = -sy;     m[0][3] = 0.0f;
    m[1][0] = sy * sx; m[1][1] = cx;   m[1][2] = cy * sx; m[1][3] = 0.0f;
    m[2][0] = sy * cx; m[2][1] = -sx;  m[2][2] = cy * cx; m[2][3] = 0.0f;
    Vu0SetUnitRow3(m);
}

#endif
