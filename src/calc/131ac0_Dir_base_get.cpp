// Recovered from calc.cpp: Dir_base_get at 0x131ac0, 272 bytes.
// facing test of a matrix vs angle

// Recovered from calc.cpp: Dir_base_get at 0x131ac0, 272 bytes.
// Dir_base_get: returns 1 when the facing of matrix mat (its local +Z axis
// seen from its position, on the XZ plane) is more than a quarter turn
// from ang2, and 0 when it is within a quarter turn.

#ifndef RECOVERED_DIR_BASE_GET_CPP
#define RECOVERED_DIR_BASE_GET_CPP

#include "include/vu0.h"

extern "C" float FUN_0011f840(float, float);

inline short Dir_get(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    return (short)((short)(int)(FUN_0011f840(dx, dy) * 651.8986206054688f) & 0xfff);
}

inline int Dir_face_get(int ang1, int ang2)
{
    int uVar1;
    int iVar2;
    uVar1 = (((int)(short)ang2 - (int)(short)ang1) + 0x400) & 0xfff;
    if (uVar1 < 0x800) {
        iVar2 = 0;
    }
    else if (((uVar1 - 0x400) & 0xfff) >= 0x800) {
        iVar2 = 0x400;
    }
    else {
        iVar2 = -0x400;
    }
    if (iVar2 != 0) return 1;
    return 0;
}

int Dir_base_get(float (*mat)[4], int ang2)
{
    sceVu0FVECTOR vec0;
    sceVu0FVECTOR vec1 = {0.0f, 0.0f, 1.0f, 1.0f};
    short ang1;

    sceVu0CopyVector(vec0, mat[3]);
    sceVu0ApplyMatrix(vec1, mat, vec1);
    ang1 = Dir_get(vec0[0], vec0[2], vec1[0], vec1[2]);
    return Dir_face_get(ang1, ang2);
}

#endif
