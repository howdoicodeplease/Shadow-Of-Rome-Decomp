// Recovered from c_world_map.cpp: route_point_pos_calc at 0x289970, 212 bytes.
// group3 clean C

#ifndef RECOVERED_ROUTE_POINT_POS_CALC_CPP
#define RECOVERED_ROUTE_POINT_POS_CALC_CPP

#include "include/vu0.h"

struct WMAP_LMAP_LAYER_INFO {
    short m0;
    short mY;                      // +0x2
    unsigned char _pad_4[0x24 - 4];
    float mHeight;                 // +0x24
    unsigned char _pad_28[0x40 - 0x28];
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[8];
    float mOrigin[3];              // +0x8
    float mScale;                  // +0x14
    unsigned char _pad_18[0x38 - 0x18];
    WMAP_LMAP_LAYER_INFO *pLayer;  // +0x38
};

struct LMAP_FILE_ROUTE_POINT_INFO {
    short mX;                      // +0x0
    short mZ;                      // +0x2
    short mLayer;                  // +0x4
};

class classWORLD_MAP {
public:
    int route_point_pos_calc(float *pos, WMAP_LOCAL_MAP_INFO *pLmap_info, LMAP_FILE_ROUTE_POINT_INFO *pRoute_point);
};

int classWORLD_MAP::route_point_pos_calc(float *pos, WMAP_LOCAL_MAP_INFO *pLmap_info, LMAP_FILE_ROUTE_POINT_INFO *pRoute_point)
{
    WMAP_LMAP_LAYER_INFO *pLayer;
    sceVu0IVECTOR gpos;
    float scale;

    pLayer = &pLmap_info->pLayer[pRoute_point->mLayer];
    gpos[0] = pRoute_point->mX;
    gpos[1] = pLayer->mY;
    gpos[2] = pRoute_point->mZ;
    scale = pLmap_info->mScale;
    pos[0] = pLmap_info->mOrigin[0] + scale * (0.5f + Vu0IntToFloat(gpos[0]));
    pos[1] = pLmap_info->mOrigin[1] + scale * (0.5f + Vu0IntToFloat(gpos[1]));
    pos[2] = pLmap_info->mOrigin[2] + scale * (0.5f + Vu0IntToFloat(gpos[2]));
    pos[3] = 1.0f;
    pos[1] = pLayer->mHeight;
    return 1;
}

#endif
