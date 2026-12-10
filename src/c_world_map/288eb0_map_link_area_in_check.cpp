// Recovered from c_world_map.cpp: map_link_area_in_check at 0x288eb0, 480 bytes.
// big10 clean C

#ifndef RECOVERED_MAP_LINK_AREA_IN_CHECK_CPP
#define RECOVERED_MAP_LINK_AREA_IN_CHECK_CPP

// classWORLD_MAP::map_link_area_in_check  0x288eb0  (480 bytes)
// from c_world_map.cpp.  Moves ck_pos into the area's local map space and
// returns the map link whose box (inverse matrix, half sizes) holds it, or 0.

#include "include/vu0.h"

struct LMAP_LINK_INFO {
    unsigned char mMap_no;         // +0x0
    unsigned char mLayer;          // +0x1
    unsigned char _pad_2[4];
    short mPoint;                  // +0x6
    int m8;                        // +0x8
    int mc;                        // +0xc
    float mPos0[4];                // +0x10
    float mSize[4];                // +0x20
    sceVu0FMATRIX mMat;            // +0x30
};

struct WMAP_LOCAL_MAP_INFO {
    char pad0[8];
    float pos[3];                   // +0x8
    char pad14[0x28 - 0x14];
    float wpos[3];                  // +0x28
    char pad34[0x3c - 0x34];
    int mLink_num;                  // +0x3c
    LMAP_LINK_INFO *pLink;          // +0x40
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
    LMAP_LINK_INFO *map_link_area_in_check(int ck_area, float *ck_pos);
};

extern unsigned short DAT_004be2e8;

static inline float fabs_(float f) { return f < 0.0f ? -f : f; }

static inline WMAP_LOCAL_MAP_INFO *lmap_get(classWORLD_MAP *w, int area_no)
{
    WMAP_LIST *pList;
    int i;

    if (area_no == -1)
        area_no = DAT_004be2e8;
    pList = w->mpMap_list;
    for (i = 0; i < w->mMap_list_num; i++, pList++) {
        if (pList->area_no == area_no)
            return pList->pLmap_info;
    }
    return 0;
}

LMAP_LINK_INFO *classWORLD_MAP::map_link_area_in_check(int ck_area, float *ck_pos)
{
    LMAP_LINK_INFO *pInfo;
    sceVu0FVECTOR ck_pos_w;
    sceVu0FVECTOR vec0;
    sceVu0FMATRIX invmat;
    int i;
    WMAP_LOCAL_MAP_INFO *pLmap_info;

    pLmap_info = lmap_get(this, ck_area);
    if (!pLmap_info)
        return 0;
    if (pLmap_info) {
        sceVu0FVECTOR vec;
        vec[0] = pLmap_info->wpos[0] - pLmap_info->pos[0];
        vec[1] = pLmap_info->wpos[1] - pLmap_info->pos[1];
        vec[2] = pLmap_info->wpos[2] - pLmap_info->pos[2];
        vec[3] = 0.0f;
        sceVu0AddVector(ck_pos_w, ck_pos, vec);
    }
    pInfo = pLmap_info->pLink;
    for (i = 0; i < pLmap_info->mLink_num; i++, pInfo++) {
        sceVu0InversMatrix(invmat, pInfo->mMat);
        sceVu0ApplyMatrix(vec0, invmat, ck_pos_w);
        if (fabs_(vec0[0]) <= pInfo->mSize[0] && fabs_(vec0[1]) <= pInfo->mSize[1] && fabs_(vec0[2]) <= pInfo->mSize[2])
            return pInfo;
    }
    return 0;
}

#endif
