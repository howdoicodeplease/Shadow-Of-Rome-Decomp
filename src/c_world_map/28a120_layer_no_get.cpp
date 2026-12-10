// Recovered from c_world_map.cpp: layer_no_get at 0x28a120, 376 bytes.
// big10 clean C

// Recovered from c_world_map.cpp: classWORLD_MAP::layer_no_get at 0x28a120.
// Returns the layer of a local-map grid position: from the per-row table
// when the map has no layer boxes, else the first layer box that contains
// the grid point. Not found gives -1 when err is set, else 0.

#ifndef RECOVERED_LAYER_NO_GET_CPP
#define RECOVERED_LAYER_NO_GET_CPP

#include "include/vu0.h"

#define FABS(a) ((a) < 0.0f ? -(a) : (a))

struct WMAP_LAYER {
    unsigned char _pad_0[0x20];
    float mCenter[4];               // +0x20
    float mHalf[4];                 // +0x30
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[8];
    float mOrg_x;                   // +0x08
    float mOrg_y;                   // +0x0c
    float mOrg_z;                   // +0x10
    float mGrid;                    // +0x14
    unsigned char _pad_18[0xc];
    int mLayer_num;                 // +0x24
    unsigned char _pad_28[0xc];
    signed char *mpLayer_no;        // +0x34
    WMAP_LAYER *mpLayer;            // +0x38
    unsigned char _pad_3c[0x20];
    signed char mLayer_mode;        // +0x5c
};

class classWORLD_MAP {
public:
    int layer_no_get(WMAP_LOCAL_MAP_INFO *pLmap_info, int *gpos, int err);
};

int classWORLD_MAP::layer_no_get(WMAP_LOCAL_MAP_INFO *pLmap_info, int *gpos, int err)
{
    WMAP_LAYER *pLayer;
    int l;
    float x;
    float y;
    float z;

    if (pLmap_info->mLayer_mode == 0) {
        l = pLmap_info->mpLayer_no[gpos[1]];
        if (l < 0) {
            l = 0;
        }
    } else {
        x = pLmap_info->mOrg_x + pLmap_info->mGrid * Vu0IntToFloat(gpos[0]);
        y = pLmap_info->mOrg_y + pLmap_info->mGrid * Vu0IntToFloat(gpos[1]);
        z = pLmap_info->mOrg_z + pLmap_info->mGrid * Vu0IntToFloat(gpos[2]);
        pLayer = pLmap_info->mpLayer;
        for (l = 0; l < pLmap_info->mLayer_num; l++, pLayer++) {
            if (FABS(x - pLayer->mCenter[0]) <= pLayer->mHalf[0] &&
                FABS(y - pLayer->mCenter[1]) <= pLayer->mHalf[1] &&
                FABS(z - pLayer->mCenter[2]) <= pLayer->mHalf[2]) {
                return l;
            }
        }
        l = err ? -1 : 0;
    }
    return l;
}

#endif
