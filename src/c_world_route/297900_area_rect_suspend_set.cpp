// Recovered from c_world_route.cpp: area_rect_suspend_set at 0x297900, 568 bytes.
// classWORLD_ROUTE::area_rect_suspend_set: flag route areas in a grid rect per layer

#ifndef RECOVERED_AREA_RECT_SUSPEND_SET_CPP
#define RECOVERED_AREA_RECT_SUSPEND_SET_CPP

#include "include/vu0.h"

struct WMAP_LMAP_LAYER_INFO {
    unsigned char _pad_0[0x24];
    float mPos_y;               // +0x24
    unsigned char _pad_28[0x34 - 0x28];
    float mRange_y;             // +0x34
    unsigned char _pad_38[0x40 - 0x38];
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[0x24];
    int mLayer_num;             // +0x24
    unsigned char _pad_28[0x38 - 0x28];
    WMAP_LMAP_LAYER_INFO *mpLayer;  // +0x38
};

struct LMAP_ROUTE_AREA_INFO {
    unsigned char _pad_0[6];
    unsigned char mSuspend;     // +0x6
};

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO *local_map_info_get(int);
    WMAP_LOCAL_MAP_INFO *local_map_grid_calc(int *, int, float *);
    unsigned char *grid_adr_calc(WMAP_LMAP_LAYER_INFO *, int *);
    LMAP_ROUTE_AREA_INFO *local_route_area_info_get(WMAP_LOCAL_MAP_INFO *, unsigned int);
};

class classWORLD_ROUTE {
public:
    int area_rect_suspend_set(int flag, int area_no, float *pos0, float *pos1);
};

extern classWORLD_MAP DAT_00526f20;

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

int classWORLD_ROUTE::area_rect_suspend_set(int flag, int area_no, float *pos0, float *pos1)
{
    WMAP_LOCAL_MAP_INFO *pLmap_info;
    WMAP_LMAP_LAYER_INFO *pLayer;
    LMAP_ROUTE_AREA_INFO *pRoute;
    unsigned char *pGrid;
    sceVu0IVECTOR gpos0;
    sceVu0IVECTOR gpos1;
    sceVu0IVECTOR gcpos;
    int l;

    pLmap_info = DAT_00526f20.local_map_info_get(area_no);
    if (!pLmap_info) {
        return 0;
    }
    pLayer = pLmap_info->mpLayer;
    if (!pLayer) {
        return 0;
    }
    DAT_00526f20.local_map_grid_calc(gpos0, area_no, pos0);
    DAT_00526f20.local_map_grid_calc(gpos1, area_no, pos1);
    for (l = 0; l < pLmap_info->mLayer_num; l++, pLayer++) {
        if (ABS(pos0[1] - pLayer->mPos_y) <= pLayer->mRange_y || ABS(pos1[1] - pLayer->mPos_y) <= pLayer->mRange_y) {
            for (gcpos[0] = gpos0[0]; gcpos[0] <= gpos1[0]; gcpos[0]++) {
                for (gcpos[2] = gpos0[2]; gcpos[2] <= gpos1[2]; gcpos[2]++) {
                    pGrid = DAT_00526f20.grid_adr_calc(pLayer, gcpos);
                    if (pGrid) {
                        pRoute = DAT_00526f20.local_route_area_info_get(pLmap_info, *pGrid);
                        if (pRoute) {
                            pRoute->mSuspend = flag;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

#endif
