// Recovered from c_emnpc_unit.cpp: area_jump at 0x28c1e0, 196 bytes.
// same inline random step as Com_damage_shrink

#ifndef RECOVERED_AREA_JUMP_CPP
#define RECOVERED_AREA_JUMP_CPP

#include "include/vu0.h"

extern unsigned int DAT_004ec270;

struct LMAP_FILE_APPEAR_POINT {
    sceVu0FVECTOR pos;
};

struct LMAP_APPEAR_POINT_INFO {
    unsigned char _pad_0[8];
    unsigned int num;
    LMAP_FILE_APPEAR_POINT* pPoint;
};

class classWORLD_MAP {
public:
    LMAP_APPEAR_POINT_INFO* appear_point_info_calc(int area, int grp);
};

extern classWORLD_MAP DAT_00526f20;

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[0x44];
    int area;
    unsigned char _pad_48[0x50 - 0x48];
    sceVu0FVECTOR pos;
    int area_jump(int area, int grp);
};

int classEMNPC_UNIT::area_jump(int area, int grp)
{
    LMAP_APPEAR_POINT_INFO* pPoint_info = DAT_00526f20.appear_point_info_calc(area, grp);
    LMAP_FILE_APPEAR_POINT* pPoint;
    unsigned int rng;
    if (pPoint_info == 0) {
        return 0;
    }
    if (pPoint_info->pPoint == 0) {
        return 0;
    }
    rng = DAT_004ec270;
    rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5;
    DAT_004ec270 = rng;
    pPoint = &pPoint_info->pPoint[rng % pPoint_info->num];
    sceVu0CopyVector(pos, pPoint->pos);
    this->area = area;
    return 1;
}

#endif
