// Recovered from c_world_map.cpp: grid_info_get at 0x289cb0, 564 bytes.
// group3 clean C

#ifndef RECOVERED_GRID_INFO_GET_CPP
#define RECOVERED_GRID_INFO_GET_CPP

#include "include/vu0.h"

struct WMAP_LMAP_LAYER_INFO {
    short x;
    short y;
    short z;
    short w;
    short h;
    short pad;
    unsigned char *pGrid;
};

struct WMAP_LOCAL_MAP_INFO {
    char pad0[8];
    float pos[3];
    float grid_size;
    int m18;
    int m1c;
    int m20;
    char pad1[0x38 - 0x24];
    WMAP_LMAP_LAYER_INFO *pLayer;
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
    int mMap_list_num;
    WMAP_LIST *mpMap_list;
    WMAP_LOCAL_MAP_INFO *local_map_grid_calc(int *wpos, int area_no, float *lpos);
    WMAP_LMAP_LAYER_INFO *layer_info_get(WMAP_LOCAL_MAP_INFO *info, int *cell);
    int layer_no_get(WMAP_LOCAL_MAP_INFO *info, int *cell, int arg);
    unsigned char *grid_adr_calc(WMAP_LMAP_LAYER_INFO *pLayer_info, int *wpos);
    int grid_info_get(int area_no, float *lpos);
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

inline WMAP_LMAP_LAYER_INFO *classWORLD_MAP::layer_info_get(WMAP_LOCAL_MAP_INFO *info, int *cell)
{
    if (cell[0] < 0 || cell[0] >= info->m18)
        return 0;
    if (cell[1] < 0 || cell[1] >= info->m1c)
        return 0;
    if (cell[2] < 0 || cell[2] >= info->m20)
        return 0;
    int no = layer_no_get(info, cell, 0);
    if (no >= 0)
        return (WMAP_LMAP_LAYER_INFO *)((char *)info->pLayer + (no << 6));
    return 0;
}

inline unsigned char *classWORLD_MAP::grid_adr_calc(WMAP_LMAP_LAYER_INFO *pLayer_info, int *wpos)
{
    int x0 = pLayer_info->x;
    int x = wpos[0];
    if (x < x0 || x >= x0 + pLayer_info->w)
        return 0;
    int z0 = pLayer_info->z;
    int z = wpos[2];
    if (z < z0 || z >= z0 + pLayer_info->h)
        return 0;
    int dz = z - z0;
    int row = dz * pLayer_info->w;
    return pLayer_info->pGrid + row + (x - x0);
}

int classWORLD_MAP::grid_info_get(int area_no, float *lpos)
{
    int wpos[4];
    WMAP_LOCAL_MAP_INFO *pLmap_info;
    WMAP_LMAP_LAYER_INFO *pLayer;
    unsigned char *pGrid;

    pLmap_info = local_map_grid_calc(wpos, area_no, lpos);
    if (!pLmap_info)
        return -1;
    pLayer = layer_info_get(pLmap_info, wpos);
    if (!pLayer)
        return -1;
    pGrid = grid_adr_calc(pLayer, wpos);
    return pGrid == 0 ? -1 : *pGrid;
}

#endif
