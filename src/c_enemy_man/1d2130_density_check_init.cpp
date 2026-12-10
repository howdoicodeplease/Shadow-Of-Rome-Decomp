// Recovered from c_enemy_man.cpp: density_check_init at 0x1d2130, 804 bytes.
// group 2 draft; Vu0IntToFloat on two casts found by helper_scan

#ifndef RECOVERED_DENSITY_CHECK_INIT_CPP
#define RECOVERED_DENSITY_CHECK_INIT_CPP

#include "include/vu0.h"

class classHEAP;
class classWORLD_MAP;

struct EM_DENSITY_WORK {
    float x;                        // +0x0
    float z;                        // +0x4
    unsigned char _pad_8[3];
    unsigned char mOn_route;        // +0xb
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x1c8];
    signed char mDensity_check_flag; // +0x1c8
    unsigned char _pad_1c9[1];
    short mDensity_check_timer; // +0x1ca
    unsigned char _pad_1cc[0x1e0 - 0x1cc];
    sceVu0FVECTOR mDensity_pos;     // +0x1e0
    sceVu0FVECTOR mDensity_size;    // +0x1f0
    sceVu0FVECTOR mDensity_center;  // +0x200
    float mDensity_sample_range;    // +0x210
    short mDensity_grid_num_x; // +0x214
    short mDensity_grid_num_z; // +0x216
    EM_DENSITY_WORK * mpDensity;    // +0x218
    EM_DENSITY_WORK * density_check_init(float * pos, float * size, float * center, float range);
    inline EM_DENSITY_WORK * density_work_get(int x, int z)
    {
        if (mpDensity == 0) return 0;
        if (x < 0 || x >= mDensity_grid_num_x || z < 0 || z >= mDensity_grid_num_z) return 0;
        return (mpDensity + z * mDensity_grid_num_x) + x;
    }
};

extern classHEAP DAT_004bd6c0;
extern classWORLD_MAP DAT_00526f20;

extern "C" void * malloc(classHEAP *, unsigned int, int);
extern "C" void * memset(void *, int, unsigned int);
extern "C" int route_area_num_get(classWORLD_MAP *, int);
extern "C" int world_route_area_get(classWORLD_MAP *, int, float *, int);

EM_DENSITY_WORK * classENEMY_MAN::density_check_init(float * pos, float * size, float * center, float range)
{
    int work_size;
    int x;
    int z;
    EM_DENSITY_WORK * pDens;
    int on_route_flag;
    sceVu0FVECTOR vec;

    on_route_flag = 0;
    sceVu0CopyVector(mDensity_pos, pos);
    sceVu0CopyVector(mDensity_size, size);
    sceVu0CopyVector(mDensity_center, center);
    mDensity_sample_range = range;
    mDensity_grid_num_x = (short)(int)(mDensity_size[0] / range);
    mDensity_grid_num_z = (short)(int)(mDensity_size[2] / range);
    work_size = mDensity_grid_num_x * mDensity_grid_num_z * sizeof(EM_DENSITY_WORK);
    mpDensity = (EM_DENSITY_WORK *)malloc(&DAT_004bd6c0, work_size, 16);
    if (mpDensity == 0) return 0;
    memset(mpDensity, 0, work_size);
    if (route_area_num_get(&DAT_00526f20, -1) == 0) on_route_flag = 1;
    for (x = 0; x < mDensity_grid_num_x; x++) {
        for (z = 0; z < mDensity_grid_num_z; z++) {
            pDens = density_work_get(x, z);
            pDens->x = mDensity_pos[0] + range * (0.5 + Vu0IntToFloat(x));
            pDens->z = mDensity_pos[2] + range * (0.5 + Vu0IntToFloat(z));
            vec[0] = pDens->x;
            vec[1] = mDensity_pos[1];
            vec[2] = pDens->z;
            vec[3] = 0.0f;
            if (on_route_flag || world_route_area_get(&DAT_00526f20, -1, vec, 0) >= 0) {
                pDens->mOn_route = 1;
            }
        }
    }
    mDensity_check_flag = 1;
    mDensity_check_timer = 60;
    return mpDensity;
}

#endif
