// Recovered from c_world_map.cpp: layer_link_area_in_check at 0x288d20, 388 bytes.
// small thread clean C; local_map_grid_calc body repeated as an inline member (retail inlines it)

#ifndef RECOVERED_LAYER_LINK_AREA_IN_CHECK_CPP
#define RECOVERED_LAYER_LINK_AREA_IN_CHECK_CPP

// classWORLD_MAP::layer_link_area_in_check  0x288d20  (388 bytes)
// from c_world_map.cpp.  Converts ck_pos to a grid position of the area's
// local map (local_map_grid_calc, inlined), finds its layer, and returns
// the layer link point at that grid cell and layer, or 0.

#include "include/vu0.h"

struct LMAP_FILE_LAYER_LINK_POINT_INFO {
    short x;                        // +0x0
    short z;                        // +0x2
    short layer;                    // +0x4
    unsigned char _pad_6[0x10 - 0x6];
};

struct WMAP_LOCAL_MAP_INFO {
    char pad0[8];
    float pos[3];                   // +0x8
    float grid_size;                // +0x14
    char pad18[0x54 - 0x18];
    int layer_link_num;             // +0x54
    LMAP_FILE_LAYER_LINK_POINT_INFO *pLayer_link; // +0x58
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
    int mMap_list_num;              // +0x8
    WMAP_LIST *mpMap_list;          // +0xc
    WMAP_LOCAL_MAP_INFO *local_map_grid_calc(int *wpos, int area_no, float *lpos);
    int layer_no_get(WMAP_LOCAL_MAP_INFO *pLmap_info, int y, int mode);
    LMAP_FILE_LAYER_LINK_POINT_INFO *layer_link_area_in_check(int ck_area, float *ck_pos);
};

extern unsigned short DAT_004be2e8;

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

LMAP_FILE_LAYER_LINK_POINT_INFO *classWORLD_MAP::layer_link_area_in_check(int ck_area, float *ck_pos)
{
    int gpos[4];
    LMAP_FILE_LAYER_LINK_POINT_INFO *pLayer_link;
    WMAP_LOCAL_MAP_INFO *pLmap_info;
    int i;
    int l;

    pLmap_info = local_map_grid_calc(gpos, ck_area, ck_pos);
    if (!pLmap_info)
        return 0;
    if (pLmap_info->layer_link_num == 0 || pLmap_info->pLayer_link == 0)
        return 0;
    l = layer_no_get(pLmap_info, gpos[1], 0);
    pLayer_link = pLmap_info->pLayer_link;
    for (i = 0; i < pLmap_info->layer_link_num; i++, pLayer_link++) {
        if (gpos[0] == pLayer_link->x && gpos[2] == pLayer_link->z && l == pLayer_link->layer)
            return pLayer_link;
    }
    return 0;
}

#endif
