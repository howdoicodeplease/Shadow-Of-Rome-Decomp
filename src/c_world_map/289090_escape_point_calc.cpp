// Recovered from c_world_map.cpp: escape_point_calc at 0x289090, 1580 bytes.
// big10 clean C

// escape_point_calc at 0x289090, 1580 bytes.

#ifndef RECOVERED_ESCAPE_POINT_CALC_CPP
#define RECOVERED_ESCAPE_POINT_CALC_CPP

#include "include/vu0.h"

#pragma inline_depth(8)

struct LMAP_LAYER_INFO {
    short m0;
    short mY;                       // +0x2
    unsigned char _pad_4[0x20];
    float mHeight;                  // +0x24
    unsigned char _pad_28[0x18];
};

struct LMAP_FILE_ROUTE_POINT_INFO {
    short mX;                       // +0x0
    short mZ;                       // +0x2
    short mLayer;                   // +0x4
    short _pad_6;
};

struct LMAP_ROUTE_AREA_INFO {
    unsigned char _pad_0[5];
    signed char mPoint_num;         // +0x5
    signed char mFlag6;             // +0x6
    signed char mFlag7;             // +0x7
    unsigned char _pad_8[8];
    float mX;                       // +0x10
    float mZ;                       // +0x14
    float mW;                       // +0x18
    float mH;                       // +0x1c
    short mLayer;                   // +0x20
    unsigned char _pad_22[2];
    LMAP_FILE_ROUTE_POINT_INFO *mpPoint; // +0x24
    unsigned char _pad_28[0x40];
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[8];
    float mOrg[3];                  // +0x8
    float mGrid;                    // +0x14
    unsigned char _pad_18[0x10];
    float mWorld[3];                // +0x28
    unsigned char _pad_34[4];
    LMAP_LAYER_INFO *mpLayer;       // +0x38
    unsigned char _pad_3c[0x10];
    int mRoute_num;                 // +0x4c
    LMAP_ROUTE_AREA_INFO *mpRoute;  // +0x50
};

struct WMAP_AREA {
    int mArea;
    int _pad_4;
    WMAP_LOCAL_MAP_INFO *mpInfo;
    unsigned char _pad_c[0x14];
};

class classWORLD_MAP {
public:
    int mInit;                      // +0x0
    int _pad_4;
    int mArea_num;                  // +0x8
    WMAP_AREA *mpArea;              // +0xc

    int layer_no_get(WMAP_LOCAL_MAP_INFO *, int, int);
    int escape_point_calc(float * esc_pos, float * my_pos, int my_area, float * tg_pos, int tg_area, float rad, int ang, int floor_flag);

};

extern unsigned short DAT_004be2e8;

static inline WMAP_LOCAL_MAP_INFO *local_map_info_get(classWORLD_MAP *pWm, int area)
{
    WMAP_AREA *p;
    int i;
    WMAP_LOCAL_MAP_INFO *pLmap;

    if (area == -1) {
        area = DAT_004be2e8;
    }
    p = pWm->mpArea;
    for (i = 0; i < pWm->mArea_num; i++, p++) {
        if (p->mArea == area) {
            pLmap = p->mpInfo;
            goto found;
        }
    }
    pLmap = 0;
found:
    return pLmap;
}

static inline void lmap_world_pos(WMAP_LOCAL_MAP_INFO *pLmap, float *out, float *pos)
{
    sceVu0FVECTOR vec;

    vec[0] = pLmap->mWorld[0] - pLmap->mOrg[0];
    vec[1] = pLmap->mWorld[1] - pLmap->mOrg[1];
    vec[2] = pLmap->mWorld[2] - pLmap->mOrg[2];
    vec[3] = 0.0f;
    sceVu0AddVector(out, pos, vec);
}

static inline WMAP_LOCAL_MAP_INFO *local_map_pos_calc(classWORLD_MAP *pWm, float *out, int area, float *pos)
{
    WMAP_LOCAL_MAP_INFO *pLmap;

    pLmap = local_map_info_get(pWm, area);
    if (!pLmap) {
        pLmap = 0;
    } else {
        lmap_world_pos(pLmap, out, pos);
    }
    return pLmap;
}

static inline WMAP_LOCAL_MAP_INFO *grid_pos_calc(classWORLD_MAP *pWm, int *out, int area, float *pos)
{
    WMAP_LOCAL_MAP_INFO *pLmap;
    sceVu0FVECTOR vec;

    pLmap = local_map_info_get(pWm, area);
    if (!pLmap) {
        pLmap = 0;
    } else {
    vec[0] = pLmap->mOrg[0];
    vec[1] = pLmap->mOrg[1];
    vec[2] = pLmap->mOrg[2];
    vec[3] = 0.0f;
    sceVu0SubVector(vec, pos, vec);
    sceVu0DivVector(vec, vec, pLmap->mGrid);
    sceVu0FTOI0Vector(out, vec);
    }
    return pLmap;
}


static inline void vec_set(float *v, float x, float y, float z, float w)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static inline void lmap_grid_pos(float *pos, int x, int y, int z, float *org, float size)
{
    sceVu0IVECTOR grid;

    grid[0] = x;
    grid[1] = y;
    grid[2] = z;
    vec_set(pos, org[0] + size * (0.5f + grid[0]), org[1] + size * (0.5f + grid[1]), org[2] + size * (0.5f + grid[2]), 1.0f);
}

static inline void grid_to_pos(float *wpos, WMAP_LOCAL_MAP_INFO *p, int *gpos)
{
    float gsize = p->mGrid;

    wpos[0] = p->mOrg[0] + gsize * (0.5f + Vu0IntToFloat(gpos[0]));
    wpos[1] = p->mOrg[1] + gsize * (0.5f + Vu0IntToFloat(gpos[1]));
    wpos[2] = p->mOrg[2] + gsize * (0.5f + Vu0IntToFloat(gpos[2]));
    wpos[3] = 1.0f;
}

static inline void lmap_point_pos(float *pos, WMAP_LOCAL_MAP_INFO *p, LMAP_FILE_ROUTE_POINT_INFO *pPt, LMAP_LAYER_INFO *pLayer)
{
    sceVu0IVECTOR grid;

    grid[0] = pPt->mX;
    grid[1] = pLayer->mY;
    grid[2] = pPt->mZ;
    grid_to_pos(pos, p, grid);
}

extern "C" short Dir_get(float, float, float, float);
extern "C" float Vu0_distance(float *, float *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

int classWORLD_MAP::escape_point_calc(float * esc_pos, float * my_pos, int my_area, float * tg_pos, int tg_area, float rad, int ang, int floor_flag)
{
    WMAP_LOCAL_MAP_INFO * pLmap_info;
    sceVu0FVECTOR my_pos_w;
    sceVu0FVECTOR tg_pos_w;
    sceVu0FVECTOR base_pos;
    sceVu0FVECTOR route_pos;
    sceVu0FVECTOR point;
    sceVu0FVECTOR point2;
    short tg_dir;
    short p_dir;
    int rt;
    int pp;
    int exist;
    LMAP_ROUTE_AREA_INFO * pRoute;
    LMAP_FILE_ROUTE_POINT_INFO * pRoute_point;
    float dis;
    float max;
    sceVu0IVECTOR gpos;
    int layer;
    LMAP_LAYER_INFO *pLayer;

    exist = 0;
    max = 0.0f;
    if (mInit == 0) {
        return 0;
    }
    if (!local_map_pos_calc(this, my_pos_w, my_area, my_pos)) {
        return 0;
    }
    if (!local_map_pos_calc(this, tg_pos_w, tg_area, tg_pos)) {
        return 0;
    }
    tg_dir = Dir_get(my_pos_w[0], my_pos_w[2], tg_pos_w[0], tg_pos_w[2]);
    layer = 0;
    if ((pLmap_info = grid_pos_calc(this, gpos, my_area, my_pos)) != 0) {
        layer = layer_no_get(pLmap_info, gpos[1], 0);
    }
    base_pos[3] = 0.0f;
    pLmap_info = local_map_info_get(this, my_area);
    base_pos[0] = pLmap_info->mOrg[0];
    base_pos[1] = pLmap_info->mOrg[1];
    base_pos[2] = pLmap_info->mOrg[2];
    pRoute = pLmap_info->mpRoute;
    for (rt = 0; rt < pLmap_info->mRoute_num; rt++, pRoute++) {
        if (pRoute->mFlag6 != 0) continue;
        if (pRoute->mFlag7 != 0) continue;
        if (floor_flag && layer != pRoute->mLayer) continue;
        route_pos[0] = pLmap_info->mWorld[0] + pRoute->mX;
        route_pos[2] = pLmap_info->mWorld[2] + pRoute->mZ;
        if (ABS(my_pos_w[0] - route_pos[0]) > pRoute->mW + rad) continue;
        if (ABS(my_pos_w[2] - route_pos[2]) > pRoute->mH + rad) continue;
        pRoute_point = pRoute->mpPoint;
        for (pp = 0; pp < pRoute->mPoint_num; pp++, pRoute_point++) {
            pLayer = &pLmap_info->mpLayer[pRoute_point->mLayer];
            lmap_point_pos(point, pLmap_info, pRoute_point, pLayer);
            point[1] = pLayer->mHeight;
            point2[0] = pLmap_info->mWorld[0] - pLmap_info->mOrg[0];
            point2[1] = pLmap_info->mWorld[1] - pLmap_info->mOrg[1];
            point2[2] = pLmap_info->mWorld[2] - pLmap_info->mOrg[2];
            sceVu0AddVector(point2, point, point2);
            dis = Vu0_distance(my_pos_w, point2);
            if (dis < rad) {
                p_dir = Dir_get(my_pos_w[0], my_pos_w[2], point2[0], point2[2]);
                if ((ABS(p_dir - tg_dir) & 0xfff) >= ang && !(dis <= max)) {
                    max = dis;
                    exist = 1;
                    Vu0CopyVectorMoveI(esc_pos, point);
                }
            }
        }
    }
    return exist;
}

#endif
