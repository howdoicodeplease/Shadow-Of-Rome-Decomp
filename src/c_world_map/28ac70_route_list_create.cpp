// Recovered from c_world_map.cpp: route_list_create at 0x28ac70, 392 bytes.
// big10 clean C

// Recovered from c_world_map.cpp: classWORLD_MAP::route_list_create at
// 0x28ac70. Builds the flat list of every route area of every entered
// local map, then resolves each area's link targets to area info pointers.

#ifndef RECOVERED_ROUTE_LIST_CREATE_CPP
#define RECOVERED_ROUTE_LIST_CREATE_CPP

#include "include/vu0.h"

class classHEAP {
public:
    unsigned int malloc(unsigned int, int);
};

extern classHEAP DAT_004bd6f0;

struct LMAP_ROUTE_LINK {
    short mArea_no;                 // +0x0
    unsigned char _pad_2[2];
    struct LMAP_ROUTE_AREA_INFO *pArea; // +0x4
};

struct WMAP_LOCAL_MAP_INFO;

struct LMAP_ROUTE_AREA_INFO {
    unsigned short mNo;             // +0x00
    unsigned char _pad_2[2];
    signed char mLink_num;          // +0x04
    unsigned char _pad_5[0xc - 5];
    WMAP_LOCAL_MAP_INFO *pLocal_map_info; // +0x0c
    unsigned char _pad_10[0x28 - 0x10];
    LMAP_ROUTE_LINK mLink[8];       // +0x28
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[0x4c];
    int mRoute_area_num;            // +0x4c
    LMAP_ROUTE_AREA_INFO *pRoute_area; // +0x50
};

struct WMAP_LOCAL_MAP_ENTRY_INFO {
    WMAP_LOCAL_MAP_INFO *pInfo;     // +0x0
    WMAP_LOCAL_MAP_ENTRY_INFO *pNext; // +0x4
};

class classWORLD_MAP {
public:
    int mRoute_area_num;            // +0x00
    LMAP_ROUTE_AREA_INFO **ppRoute_list; // +0x04
    unsigned char _pad_8[8];
    WMAP_LOCAL_MAP_ENTRY_INFO *pEntry_top; // +0x10
    int route_list_create(void);
    LMAP_ROUTE_AREA_INFO *local_route_area_info_get(WMAP_LOCAL_MAP_INFO *info, unsigned int id)
    {
        int i;
        LMAP_ROUTE_AREA_INFO *p = info->pRoute_area;
        for (i = 0; i < info->mRoute_area_num; i++) {
            if (p->mNo == id) {
                return p;
            }
            p++;
        }
        return 0;
    }
};

int classWORLD_MAP::route_list_create(void)
{
    int i;
    int j;
    LMAP_ROUTE_AREA_INFO **pList;
    LMAP_ROUTE_AREA_INFO *pInfo;
    WMAP_LOCAL_MAP_ENTRY_INFO *pEntry_info;
    WMAP_LOCAL_MAP_INFO *pLocal_map_info;

    if (mRoute_area_num == 0) {
        return 1;
    }
    ppRoute_list = (LMAP_ROUTE_AREA_INFO **)DAT_004bd6f0.malloc(mRoute_area_num << 2, 16);
    if (ppRoute_list == 0) {
        return 0;
    }
    pList = ppRoute_list;
    for (pEntry_info = pEntry_top; pEntry_info; pEntry_info = pEntry_info->pNext) {
        pLocal_map_info = pEntry_info->pInfo;
        if (pLocal_map_info) {
            pInfo = pLocal_map_info->pRoute_area;
            for (i = 0; i < pLocal_map_info->mRoute_area_num; i++) {
                *pList = pInfo;
                pInfo++;
                pList++;
            }
        }
    }
    pList = ppRoute_list;
    for (i = 0; i < mRoute_area_num; i++) {
        pInfo = *pList;
        for (j = 0; j < pInfo->mLink_num; j++) {
            if (pInfo->mLink[j].pArea == 0) {
                pInfo->mLink[j].pArea = local_route_area_info_get(pInfo->pLocal_map_info, pInfo->mLink[j].mArea_no);
            }
        }
        pList++;
    }
    return 1;
}

#endif
