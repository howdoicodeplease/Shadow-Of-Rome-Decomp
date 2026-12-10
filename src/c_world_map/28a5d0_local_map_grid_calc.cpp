// Recovered from c_world_map.cpp: local_map_grid_calc at 0x28a5d0, 228 bytes.
// small thread clean C (goto found keeps retail's single found block)

#ifndef RECOVERED_LOCAL_MAP_GRID_CALC_CPP
#define RECOVERED_LOCAL_MAP_GRID_CALC_CPP

// classWORLD_MAP::local_map_grid_calc  0x28a5d0  (228 bytes)  from c_world_map.cpp
// Grid cell of world position lpos in area area_no's local map (-1: the
// current area); returns the local map or 0 when the area has none.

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
    WMAP_LOCAL_MAP_INFO *local_map_grid_calc(int *wpos, int area_no, float *lpos);
};

extern unsigned short DAT_004be2e8;

WMAP_LOCAL_MAP_INFO *classWORLD_MAP::local_map_grid_calc(int *wpos, int area_no, float *lpos)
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

#endif
