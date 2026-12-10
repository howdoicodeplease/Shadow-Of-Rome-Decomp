// Recovered from c_world_map.cpp: layer_no_get at 0x28a2a0, 232 bytes.
// group3 clean C

#ifndef RECOVERED_LAYER_NO_GET_CPP
#define RECOVERED_LAYER_NO_GET_CPP

#include "include/vu0.h"
struct WMAP_LMAP_LAYER_INFO {
    unsigned char _pad_0[0x24];
    float mHeight;                 // +0x24
    unsigned char _pad_28[0x34 - 0x28];
    float mRange;                  // +0x34
    unsigned char _pad_38[0x40 - 0x38];
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[8];
    float mOrigin[3];              // +0x8
    float mScale;                  // +0x14
    unsigned char _pad_18[0x24 - 0x18];
    int mLayer_num;                // +0x24
    unsigned char _pad_28[0x34 - 0x28];
    signed char *pLayer_tbl;       // +0x34
    WMAP_LMAP_LAYER_INFO *pLayer;  // +0x38
    unsigned char _pad_3c[0x5c - 0x3c];
    signed char mLayer_mode;       // +0x5c
};

class classWORLD_MAP {
public:
    int layer_no_get(WMAP_LOCAL_MAP_INFO *pLmap_info, int grid_y, int err);
};

static inline float fabs_(float x)
{
    if (x < 0.0f)
        return -x;
    return x;
}

int classWORLD_MAP::layer_no_get(WMAP_LOCAL_MAP_INFO *pLmap_info, int grid_y, int err)
{
    WMAP_LMAP_LAYER_INFO *pLayer;
    int l;
    float y;
    float d;

    if (pLmap_info->mLayer_mode == 0) {
        if (pLmap_info->pLayer_tbl) {
            l = pLmap_info->pLayer_tbl[grid_y];
            if (l < 0)
                l = 0;
        } else if (err) {
            l = -1;
        } else {
            l = 0;
        }
    } else {
        y = pLmap_info->mOrigin[1] + pLmap_info->mScale * Vu0IntToFloat(grid_y);
        pLayer = pLmap_info->pLayer;
        for (l = 0; l < pLmap_info->mLayer_num; l++, pLayer++) {
            d = fabs_(y - pLayer->mHeight);
            if (d <= pLayer->mRange)
                return l;
        }
        if (err)
            l = -1;
        else
            l = 0;
    }
    return l;
}

#endif
