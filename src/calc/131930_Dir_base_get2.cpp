// Recovered from calc.cpp: Dir_base_get2 at 0x131930, 396 bytes.
// facing class vs angle, cut remap

// Recovered from calc.cpp: Dir_base_get2 at 0x131930, 396 bytes.
// Dir_base_get2: classifies the facing of matrix mat (its local +Z axis seen
// from its position, on the XZ plane) against ang2: 0 ahead, 1 behind,
// 2 or 3 to either side (by the sign of the difference). cut_result 4 or 6 remaps the
// class through a table for a cut rotated right or left.

#ifndef RECOVERED_DIR_BASE_GET2_CPP
#define RECOVERED_DIR_BASE_GET2_CPP

#include "include/vu0.h"

extern "C" float FUN_0011f840(float, float);
extern signed char cut_rottate_r[4] __attribute__((section(".sdata")));
extern signed char cut_rottate_l[4] __attribute__((section(".sdata")));

#define ABS(x) ((x) < 0 ? -(x) : (x))

inline short Dir_get(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    return (short)((short)(int)(FUN_0011f840(dx, dy) * 651.8986206054688f) & 0xfff);
}

inline int Dir_diff_get(int ang1, int ang2)
{
  int n;
  ang1 = (ang2 & 0xfffU) - (ang1 & 0xfffU);
  if ((unsigned int)(ang1 + 0x800U) > 0x1000U) {
    n = -ang1;
    ang1 = (n ^ 0xfffU) + 1;
  }
  return ang1;
}

int Dir_base_get2(float (*mat)[4], int ang2, int cut_result)
{
    sceVu0FVECTOR vec0;
    sceVu0FVECTOR vec1 = {0.0f, 0.0f, 1.0f, 1.0f};
    short ang0;
    short ang1;
    int result;

    sceVu0CopyVector(vec0, mat[3]);
    sceVu0ApplyMatrix(vec1, mat, vec1);
    ang1 = Dir_get(vec0[0], vec0[2], vec1[0], vec1[2]);
    ang0 = Dir_diff_get(ang1, ang2);
    if (ABS(ang0) < 640) {
        result = 0;
    } else if (ABS(ang0) > 1408) {
        result = 1;
    } else if (ang0 > 0) {
        result = 2;
    } else {
        result = 3;
    }
    if (cut_result == 4) result = cut_rottate_r[result];
    if (cut_result == 6) result = cut_rottate_l[result];
    return result;
}

#endif
