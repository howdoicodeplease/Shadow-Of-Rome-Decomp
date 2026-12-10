// Recovered from c_world_map.cpp: floor_same_check at 0x288ab0, 492 bytes.
// inlines a copy of the real local_map_grid_calc (0x28a5d0) twice, as retail does

// classWORLD_MAP::floor_same_check  0x288ab0  (492 bytes)
// Whether two world positions are on the same floor layer of their local
// maps (true when either has no local map). local_map_grid_calc is inlined
// twice, as in retail.

#ifndef RECOVERED_FLOOR_SAME_CHECK_CPP
#define RECOVERED_FLOOR_SAME_CHECK_CPP

#include "include/vu0.h"

struct WMAP_LOCAL_MAP_INFO {
    char pad0[8];
    float pos[3];
    float grid_size;
};

struct WMAP_LIST {
    int area_no;
    int pad4;
    WMAP_LOCAL_MAP_INFO *pLmap_info;
    char padc[0x14];
};

class classWORLD_MAP {
public:
    unsigned char _pad_0[8];
    int mMap_list_num; // +0x8
    WMAP_LIST *mpMap_list; // +0xc
    inline WMAP_LOCAL_MAP_INFO *local_map_grid_calc(int *wpos, int area_no, float *lpos);
    int layer_no_get(WMAP_LOCAL_MAP_INFO *pInfo, int grid_y, int flag);
    int floor_same_check(float *pos0, float *pos1);
};

extern unsigned short DAT_004be2e8;
extern classWORLD_MAP DAT_00526f20;

// Same body as classWORLD_MAP::local_map_grid_calc (0x28a5d0); retail inlines it here.
inline WMAP_LOCAL_MAP_INFO *classWORLD_MAP::local_map_grid_calc(int *wpos, int area_no, float *lpos)
{
    sceVu0FVECTOR vec;
    WMAP_LOCAL_MAP_INFO *pLmap_info;
    WMAP_LIST *pList;
    int i;

    if (area_no == -1)
        area_no = DAT_004be2e8;
    pList = mpMap_list;
    for (i = 0; i < mMap_list_num; i++, pList++) {
        if (pList->area_no == area_no) {
            pLmap_info = pList->pLmap_info;
            goto found;
        }
    }
    pLmap_info = 0;
found:
    if (!pLmap_info)
        return 0;
    vec[0] = pLmap_info->pos[0];
    vec[1] = pLmap_info->pos[1];
    vec[2] = pLmap_info->pos[2];
    vec[3] = 0.0f;
    sceVu0SubVector(vec, lpos, vec);
    sceVu0DivVector(vec, vec, pLmap_info->grid_size);
    sceVu0FTOI0Vector(wpos, vec);
    return pLmap_info;
}

int classWORLD_MAP::floor_same_check(float *pos0, float *pos1)
{
    int gpos[4];
    int my_floor;
    int tg_floor;
    WMAP_LOCAL_MAP_INFO *pInfo;

    pInfo = local_map_grid_calc(gpos, -1, pos0);
    if (!pInfo)
        return 1;
    my_floor = DAT_00526f20.layer_no_get(pInfo, gpos[1], 0);
    pInfo = DAT_00526f20.local_map_grid_calc(gpos, -1, pos1);
    if (!pInfo)
        return 1;
    tg_floor = DAT_00526f20.layer_no_get(pInfo, gpos[1], 0);
    return my_floor == tg_floor;
}

#endif
