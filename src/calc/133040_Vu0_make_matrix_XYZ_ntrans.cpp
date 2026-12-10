// Recovered from calc.cpp: Vu0_make_matrix_XYZ_ntrans at 0x133040, 248 bytes.
// XYZ rotation, keeps translation

// Recovered from calc.cpp: Vu0_make_matrix_XYZ_ntrans at 0x133040, 248 bytes.
// Vu0_make_matrix_XYZ_ntrans: builds the rotation part (rows 0-2) of m from
// the X, Y and Z angles in ang; row 3 (the translation) is left as it is.

#ifndef RECOVERED_VU0_MAKE_MATRIX_XYZ_NTRANS_CPP
#define RECOVERED_VU0_MAKE_MATRIX_XYZ_NTRANS_CPP

extern float DAT_004232f0[];

void Vu0_make_matrix_XYZ_ntrans(float (*m)[4], short *ang)
{
    float sx, cx, sy, sz, cy, cz;
    sx = DAT_004232f0[ang[0] & 0xfff];
    cx = DAT_004232f0[(ang[0] + 0x400) & 0xfff];
    sy = DAT_004232f0[ang[1] & 0xfff];
    cy = DAT_004232f0[(ang[1] + 0x400) & 0xfff];
    sz = DAT_004232f0[ang[2] & 0xfff];
    cz = DAT_004232f0[(ang[2] + 0x400) & 0xfff];

    m[0][0] = cz * cy;
    m[0][1] = sz * cy;
    m[0][2] = -sy;
    m[0][3] = 0.0f;
    m[1][0] = -sz * cx + sx * (cz * sy);
    m[1][1] = cz * cx + sx * (sz * sy);
    m[1][2] = cy * sx;
    m[1][3] = 0.0f;
    m[2][0] = sz * sx + cx * (cz * sy);
    m[2][1] = -cz * sx + cx * (sz * sy);
    m[2][2] = cy * cx;
    m[2][3] = 0.0f;
}

#endif
