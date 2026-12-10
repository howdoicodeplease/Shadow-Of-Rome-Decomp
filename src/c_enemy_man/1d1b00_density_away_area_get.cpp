// Recovered from c_enemy_man.cpp: density_away_area_get at 0x1d1b00, 828 bytes.
// Fable C with vu0.h helper

#ifndef RECOVERED_DENSITY_AWAY_AREA_GET_CPP
#define RECOVERED_DENSITY_AWAY_AREA_GET_CPP

// classENEMY_MAN::density_away_area_get  0x1d1b00  (828 bytes)
// from c_enemy_man.cpp.  Returns the first on-route density cell with no
// enemy in the given one of the nine areas (3 x 3) of the density grid.

#include "include/vu0.h"

struct EM_DENSITY_WORK {
    float x;                        // +0x0
    float z;                        // +0x4
    signed char mCount[2];          // +0x8
    signed char mSum;               // +0xa
    signed char mOn_route;          // +0xb
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x1c8];
    signed char mDensity_check_flag; // +0x1c8
    signed char mDensity_side;      // +0x1c9
    short mDensity_check_timer;     // +0x1ca
    signed char mDensity_limit;     // +0x1cc
    unsigned char _pad_1cd[0x1f0 - 0x1cd];
    sceVu0FVECTOR mDensity_size;    // +0x1f0
    sceVu0FVECTOR mDensity_center;  // +0x200
    float mDensity_sample_range;    // +0x210
    short mDensity_grid_num_x;      // +0x214
    short mDensity_grid_num_z;      // +0x216
    EM_DENSITY_WORK * mpDensity;    // +0x218
    EM_DENSITY_WORK * density_away_area_get(int area_no);
    inline EM_DENSITY_WORK * density_work_get(int x, int z)
    {
        if (mpDensity == 0) return 0;
        if (x < 0 || x >= mDensity_grid_num_x || z < 0 || z >= mDensity_grid_num_z) return 0;
        return (mpDensity + z * mDensity_grid_num_x) + x;
    }
};

EM_DENSITY_WORK * classENEMY_MAN::density_away_area_get(int area_no)
{
    int sx;
    int sz;
    int ex;
    int ez;
    int x;
    int z;
    EM_DENSITY_WORK * pDens;
    sceVu0FVECTOR center;
    sceVu0FVECTOR spos;
    sceVu0FVECTOR epos;

    sceVu0DivVector(center, mDensity_size, 2.0f);
    switch (area_no % 3) {
    case 0:
        spos[0] = 0.0f;
        epos[0] = center[0] - mDensity_center[0];
        break;
    case 1:
        spos[0] = center[0] - mDensity_center[0];
        epos[0] = center[0] + mDensity_center[0];
        break;
    case 2:
        spos[0] = center[0] + mDensity_center[0];
        epos[0] = mDensity_size[0];
        break;
    }
    switch (area_no / 3) {
    case 0:
        spos[2] = 0.0f;
        epos[2] = center[2] - mDensity_center[2];
        break;
    case 1:
        spos[2] = center[2] - mDensity_center[2];
        epos[2] = center[2] + mDensity_center[2];
        break;
    case 2:
        spos[2] = center[2] + mDensity_center[2];
        epos[2] = mDensity_size[2];
        break;
    }
    sx = Vu0FloatToInt(spos[0] / mDensity_sample_range);
    sz = Vu0FloatToInt(spos[2] / mDensity_sample_range);
    ex = Vu0FloatToInt(epos[0] / mDensity_sample_range);
    ez = Vu0FloatToInt(epos[2] / mDensity_sample_range);
    if (sx < 0) sx = 0;
    if (sz < 0) sz = 0;
    if (ex < 0) ex = 0;
    if (ez < 0) ez = 0;
    if (sx >= mDensity_grid_num_x) sx = mDensity_grid_num_x - 1;
    if (sz >= mDensity_grid_num_z) sz = mDensity_grid_num_z - 1;
    if (ex >= mDensity_grid_num_x) ex = mDensity_grid_num_x - 1;
    if (ez >= mDensity_grid_num_z) ez = mDensity_grid_num_z - 1;
    for (z = sz; z <= ez; z++) {
        pDens = density_work_get(sx, z);
        if (pDens) {
            for (x = sx; x <= ex; x++, pDens++) {
                if (pDens->mOn_route && !pDens->mCount[mDensity_side ^ 1])
                    return pDens;
            }
        }
    }
    return 0;
}

#endif
