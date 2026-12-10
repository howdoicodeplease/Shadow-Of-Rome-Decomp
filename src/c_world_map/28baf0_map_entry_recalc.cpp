// Recovered from c_world_map.cpp: map_entry_recalc at 0x28baf0, 456 bytes.
// small clean C

#ifndef RECOVERED_MAP_ENTRY_RECALC_CPP
#define RECOVERED_MAP_ENTRY_RECALC_CPP

#include "include/vu0.h"

struct WMAP_LAYER_INFO {
    unsigned char _pad_0[6];
    short mAng_y;                   // +0x06
    unsigned char _pad_8[8];
    sceVu0FVECTOR mPos;             // +0x10
    unsigned char _pad_20[0x10];
    sceVu0FMATRIX mMatrix;          // +0x30
};

struct WMAP_LOCAL_MAP_INFO {
    int mId;                        // +0x00
    int _pad_4;
    float mPos[4];                  // +0x08
    int mPrm[4];                    // +0x18
    float mWorld_pos[3];            // +0x28
    void *pLayer;                   // +0x34
    int _pad_38;
    int mLayer_num;                 // +0x3c
    WMAP_LAYER_INFO *pLayer_info;   // +0x40
};

struct WMAP_LOCAL_MAP_ENTRY_INFO {
    WMAP_LOCAL_MAP_INFO *pInfo;
    WMAP_LOCAL_MAP_ENTRY_INFO *pNext;
};

struct WMAP_MAP_LIST {
    int mId;                        // +0x00
    int mMap_no;                    // +0x04
    WMAP_LOCAL_MAP_INFO *pInfo;     // +0x08
    int _pad_c;
    float mPos[4];                  // +0x10
};

extern unsigned short g_default_map_id;

class classWORLD_MAP {
public:
    unsigned char _pad_0[8];
    int mMap_list_num;              // +0x08
    WMAP_MAP_LIST *mpMap_list;      // +0x0c
    WMAP_LOCAL_MAP_ENTRY_INFO *mpTop; // +0x10
    void map_entry_recalc(void);
    int route_list_create(void);
    int route_link_recalc(void);
    void local_info_pos_calc(float *out, WMAP_LOCAL_MAP_INFO *pInfo, float *src)
    {
        float *pSrc = src;

        if (pInfo) {
            sceVu0FVECTOR vec;

            vec[0] = pInfo->mWorld_pos[0] - pInfo->mPos[0];
            vec[1] = pInfo->mWorld_pos[1] - pInfo->mPos[1];
            vec[2] = pInfo->mWorld_pos[2] - pInfo->mPos[2];
            vec[3] = 0.0f;
            sceVu0AddVector(out, pSrc, vec);
        }
    }
    WMAP_LOCAL_MAP_INFO *local_map_info_search(int id)
    {
        WMAP_LOCAL_MAP_ENTRY_INFO *pEntry;

        if (id == -1) {
            id = g_default_map_id;
        }
        for (pEntry = mpTop; pEntry; pEntry = pEntry->pNext) {
            if (pEntry->pInfo && pEntry->pInfo->mId == id) {
                return pEntry->pInfo;
            }
        }
        return 0;
    }
};

extern void Vu0_make_matrix_Y(sceVu0FMATRIX, short);

void classWORLD_MAP::map_entry_recalc(void)
{
    WMAP_MAP_LIST *pMap_list;
    int map;
    WMAP_LOCAL_MAP_INFO *pInfo;
    WMAP_LAYER_INFO *pLayer;
    int i;
    sceVu0FVECTOR pos;

    pMap_list = mpMap_list;
    for (map = 0; map < mMap_list_num; map++, pMap_list++) {
        pMap_list->pInfo = local_map_info_search(pMap_list->mMap_no);
        pMap_list->pInfo->mWorld_pos[0] = pMap_list->mPos[0];
        pMap_list->pInfo->mWorld_pos[1] = pMap_list->mPos[1];
        pMap_list->pInfo->mWorld_pos[2] = pMap_list->mPos[2];
        pInfo = pMap_list->pInfo;
        pLayer = pInfo->pLayer_info;
        for (i = 0; i < pInfo->mLayer_num; i++, pLayer++) {
            Vu0_make_matrix_Y(pLayer->mMatrix, pLayer->mAng_y);
            local_info_pos_calc(pos, pInfo, pLayer->mPos);
            sceVu0TransMatrix(pLayer->mMatrix, pLayer->mMatrix, pos);
        }
    }
    route_list_create();
    route_link_recalc();
}

#endif
