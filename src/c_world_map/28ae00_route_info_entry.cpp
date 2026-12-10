// Recovered from c_world_map.cpp: route_info_entry at 0x28ae00, 1784 bytes.
// route_info_entry: uses existing vu0.h Vu0IntToFloat/Vu0FloatToInt (unrotated loops, no hoisting), while loops, nested 8-byte struct for block copy

// Recovered from c_world_map.cpp: route_info_entry at 0x28ae00, 1784 bytes.
// classWORLD_MAP::route_info_entry: build the route areas of a local map, link them through the layer link points and set link distances

#ifndef RECOVERED_ROUTE_INFO_ENTRY_CPP
#define RECOVERED_ROUTE_INFO_ENTRY_CPP

#include "include/vu0.h"

class classHEAP;
class WMAP_LOCAL_MAP_INFO;

class LMAP_FILE_HEAD {
public:
    unsigned char _pad_0[80];
    int mRoute_ofs;                 // +0x50
    int mLayer_link_ofs;            // +0x54
};

class LMAP_FILE_ROUTE_INFO_HEAD {
public:
    unsigned char mNum;
};

class LMAP_FILE_ROUTE_LINK {
public:
    unsigned short mId;
    unsigned short mDist;
};

class LMAP_FILE_ROUTE_AREA_INFO {
public:
    unsigned char mId;              // +0x0
    signed char mLink_num;          // +0x1
    signed char mPoint_num;         // +0x2
    int mAttr;                      // +0x4
    short mX0;                      // +0x8
    short mZ0;                      // +0xa
    short mX1;                      // +0xc
    short mZ1;                      // +0xe
    short mLayer;                   // +0x10
    short _pad_12;
    LMAP_FILE_ROUTE_LINK mLink[8];  // +0x14
    unsigned char mPoint[8];        // +0x34
};

class LMAP_ROUTE_LINK {
public:
    short mId;
    unsigned short mDist;
    int mWork;
};

class LMAP_ROUTE_AREA_INFO {
public:
    unsigned short mId;             // +0x0
    short mNo;                      // +0x2
    signed char mLink_num;          // +0x4
    signed char mPoint_num;         // +0x5
    int mAttr;                      // +0x8
    WMAP_LOCAL_MAP_INFO *mpLocal;   // +0xc
    float mCx;                      // +0x10
    float mCz;                      // +0x14
    float mHx;                      // +0x18
    float mHz;                      // +0x1c
    short mLayer;                   // +0x20
    unsigned char *mpPoint;         // +0x24
    LMAP_ROUTE_LINK mLink[8];       // +0x28
};

class LMAP_FILE_LAYER_LINK_POINT_INFO_HEAD {
public:
    int mNum;
    unsigned char _pad_4[12];
};

class LMAP_LAYER_LINK_POINT {
public:
    short mPos[3];
    unsigned short mRoute;          // +0x6
};

class LMAP_FILE_LAYER_LINK_POINT_INFO {
public:
    LMAP_LAYER_LINK_POINT mPoint[2];
};

class WMAP_LMAP_LAYER_INFO {
public:
    short m0;
    short mHeight;                  // +0x2
    unsigned char _pad_4[60];
};

class WMAP_LOCAL_MAP_INFO {
public:
    unsigned char _pad_0[12];
    float mBase_y;                          // +0xc
    unsigned char _pad_10[4];
    float mScale;                           // +0x14
    unsigned char _pad_18[0x38 - 0x18];
    WMAP_LMAP_LAYER_INFO *mpLayer;          // +0x38
    unsigned char _pad_3c[0x4c - 0x3c];
    int mRoute_num;                         // +0x4c
    LMAP_ROUTE_AREA_INFO *mpRoute;          // +0x50
    int mLink_num;                          // +0x54
    LMAP_FILE_LAYER_LINK_POINT_INFO *mpLink; // +0x58
};

class classWORLD_MAP {
public:
    int mRoute_cnt;                 // +0x0
    int route_info_entry(signed char *pLmap_adr, WMAP_LOCAL_MAP_INFO *pLocal_map_info);
};

extern classHEAP DAT_004bd6f0;

extern "C" {
unsigned int *malloc(classHEAP *, unsigned int, int);
void *FUN_00125d58(void *, int, unsigned int);
void *FUN_00125ba0(void *, const void *, unsigned int);
float Vu0_distance(float *, float *);
}

inline LMAP_ROUTE_AREA_INFO *route_search(WMAP_LOCAL_MAP_INFO *pLocal_map_info, int id)
{
    LMAP_ROUTE_AREA_INFO *pRoute_info;
    int i;

    pRoute_info = pLocal_map_info->mpRoute;
    i = 0;
    while (i < pLocal_map_info->mRoute_num) {
        if (pRoute_info->mId == id) {
            return pRoute_info;
        }
        i++;
        pRoute_info++;
    }
    return 0;
}

int classWORLD_MAP::route_info_entry(signed char *pLmap_adr, WMAP_LOCAL_MAP_INFO *pLocal_map_info)
{
    int *pOffset;
    signed char *pRoute_info_adr;
    LMAP_FILE_ROUTE_AREA_INFO *pFile_route_info;
    LMAP_ROUTE_AREA_INFO *pRoute_info;
    LMAP_ROUTE_AREA_INFO *pRoute_info2;
    LMAP_FILE_HEAD *pLmap_head;
    LMAP_FILE_ROUTE_INFO_HEAD *pFile_route_head;
    int area;
    int size;
    int i;
    int j;
    LMAP_FILE_LAYER_LINK_POINT_INFO_HEAD *pLayer_link_head;
    LMAP_FILE_LAYER_LINK_POINT_INFO *pFile_layer_link;
    LMAP_FILE_LAYER_LINK_POINT_INFO *pLayer_link;
    WMAP_LMAP_LAYER_INFO *pLayer_info;
    WMAP_LMAP_LAYER_INFO *pLayer_info2;
    sceVu0FVECTOR cpos0;
    sceVu0FVECTOR cpos1;
    float dis;

    pLmap_head = (LMAP_FILE_HEAD *)pLmap_adr;
    if (pLmap_head->mRoute_ofs == 0) {
        return 1;
    }
    pRoute_info_adr = pLmap_adr + pLmap_head->mRoute_ofs;
    pFile_route_head = (LMAP_FILE_ROUTE_INFO_HEAD *)pRoute_info_adr;
    pLocal_map_info->mRoute_num = pFile_route_head->mNum;
    if (pLocal_map_info->mRoute_num == 0) {
        return 1;
    }
    size = pLocal_map_info->mRoute_num * sizeof(LMAP_ROUTE_AREA_INFO);
    pLocal_map_info->mpRoute = (LMAP_ROUTE_AREA_INFO *)malloc(&DAT_004bd6f0, size, 16);
    if (pLocal_map_info->mpRoute == 0) {
        return 0;
    }
    FUN_00125d58(pLocal_map_info->mpRoute, 0, size);
    pRoute_info = pLocal_map_info->mpRoute;
    pOffset = (int *)(pRoute_info_adr + 4);
    area = 0;
    while (area < pLocal_map_info->mRoute_num) {
        pFile_route_info = (LMAP_FILE_ROUTE_AREA_INFO *)(pRoute_info_adr + *pOffset);
        pRoute_info->mId = pFile_route_info->mId;
        pRoute_info->mNo = mRoute_cnt++;
        pRoute_info->mLink_num = pFile_route_info->mLink_num;
        pRoute_info->mPoint_num = pFile_route_info->mPoint_num;
        pRoute_info->mAttr = pFile_route_info->mAttr;
        pRoute_info->mpLocal = pLocal_map_info;
        pRoute_info->mCx = pLocal_map_info->mScale
            * (Vu0IntToFloat(pFile_route_info->mX0) + Vu0IntToFloat(pFile_route_info->mX1 + 1)) / 2.0f;
        pRoute_info->mCz = pLocal_map_info->mScale
            * (Vu0IntToFloat(pFile_route_info->mZ0) + Vu0IntToFloat(pFile_route_info->mZ1 + 1)) / 2.0f;
        pRoute_info->mHx = pLocal_map_info->mScale
            * (Vu0IntToFloat(pFile_route_info->mX1 + 1) - Vu0IntToFloat(pFile_route_info->mX0)) / 2.0f;
        pRoute_info->mHz = pLocal_map_info->mScale
            * (Vu0IntToFloat(pFile_route_info->mZ1 + 1) - Vu0IntToFloat(pFile_route_info->mZ0)) / 2.0f;
        pRoute_info->mLayer = pFile_route_info->mLayer;
        i = 0;
        while (i < 8) {
            pRoute_info->mLink[i].mId = pFile_route_info->mLink[i].mId;
            pRoute_info->mLink[i].mWork = 0;
            pRoute_info->mLink[i].mDist = pFile_route_info->mLink[i].mDist;
            i++;
        }
        if (pRoute_info->mPoint_num != 0) {
            size = (signed char)(int)pRoute_info->mPoint_num * 8;
            pRoute_info->mpPoint = (unsigned char *)malloc(&DAT_004bd6f0, size, 16);
            if (pRoute_info->mpPoint == 0) {
                return 0;
            }
            FUN_00125ba0(pRoute_info->mpPoint, pFile_route_info->mPoint, size);
        }
        area++;
        pOffset++;
        pRoute_info++;
    }
    if (pLmap_head->mLayer_link_ofs != 0) {
        pLayer_link_head = (LMAP_FILE_LAYER_LINK_POINT_INFO_HEAD *)(pLmap_adr + pLmap_head->mLayer_link_ofs);
        pFile_layer_link = (LMAP_FILE_LAYER_LINK_POINT_INFO *)(pLayer_link_head + 1);
        pLocal_map_info->mLink_num = pLayer_link_head->mNum;
        size = pLocal_map_info->mLink_num * sizeof(LMAP_FILE_LAYER_LINK_POINT_INFO);
        pLocal_map_info->mpLink = (LMAP_FILE_LAYER_LINK_POINT_INFO *)malloc(&DAT_004bd6f0, size, 16);
        pLayer_link = pLocal_map_info->mpLink;
        if (pLayer_link == 0) {
            return 0;
        }
        i = 0;
        while (i < pLayer_link_head->mNum) {
            *pLayer_link = *pFile_layer_link;
            pRoute_info = route_search(pLocal_map_info, pFile_layer_link->mPoint[0].mRoute);
            pRoute_info2 = route_search(pLocal_map_info, pFile_layer_link->mPoint[1].mRoute);
            area = 0;
            j = 0;
            while (j < pRoute_info->mLink_num) {
                if (pRoute_info->mLink[j].mId == pRoute_info2->mId) {
                    area = 1;
                    break;
                }
                j++;
            }
            if (area == 0 && pRoute_info->mLink_num < 7) {
                pRoute_info->mLink[pRoute_info->mLink_num++].mId = pRoute_info2->mId;
            }
            area = 0;
            j = 0;
            while (j < pRoute_info2->mLink_num) {
                if (pRoute_info2->mLink[j].mId == pRoute_info->mId) {
                    area = 1;
                    break;
                }
                j++;
            }
            if (area == 0 && pRoute_info2->mLink_num < 7) {
                pRoute_info2->mLink[pRoute_info2->mLink_num++].mId = pRoute_info->mId;
            }
            i++;
            pLayer_link++;
            pFile_layer_link++;
        }
    }
    pRoute_info = pLocal_map_info->mpRoute;
    area = 0;
    while (area < pLocal_map_info->mRoute_num) {
        pLayer_info = &pLocal_map_info->mpLayer[pRoute_info->mLayer];
        cpos0[0] = pRoute_info->mCx;
        cpos0[1] = pLocal_map_info->mBase_y + pLocal_map_info->mScale * Vu0IntToFloat(pLayer_info->mHeight);
        cpos0[2] = pRoute_info->mCz;
        i = 0;
        while (i < pRoute_info->mLink_num) {
            pRoute_info2 = route_search(pLocal_map_info, pRoute_info->mLink[i].mId);
            pLayer_info2 = &pLocal_map_info->mpLayer[pRoute_info2->mLayer];
            cpos1[0] = pRoute_info2->mCx;
            cpos1[1] = pLocal_map_info->mBase_y
                + pLocal_map_info->mScale * Vu0IntToFloat(pLayer_info2->mHeight);
            cpos1[2] = pRoute_info2->mCz;
            dis = Vu0_distance(cpos0, cpos1) / 100.0f;
            if (dis < 1.0f) {
                dis = 1.0f;
            }
            if (dis > 100.0f) {
                dis = 100.0f;
            }
            pRoute_info->mLink[i].mDist = (unsigned short)Vu0FloatToInt(dis);
            i++;
        }
        area++;
        pRoute_info++;
    }
    return 1;
}

#endif
