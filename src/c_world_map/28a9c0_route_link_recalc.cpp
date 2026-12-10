// Recovered from c_world_map.cpp: route_link_recalc at 0x28a9c0, 680 bytes.
// classWORLD_MAP::route_link_recalc; link count local typed signed char; clean C, no pragmas

#ifndef RECOVERED_ROUTE_LINK_RECALC_CPP
#define RECOVERED_ROUTE_LINK_RECALC_CPP

extern unsigned short g_default_map_id;

struct LMAP_ROUTE_AREA_INFO;

struct LMAP_ROUTE_LINK {
    short mArea_no;                 // +0x0
    short mType;                    // +0x2
    LMAP_ROUTE_AREA_INFO *pArea;    // +0x4
};

struct LMAP_ROUTE_AREA_INFO {
    unsigned short mNo;             // +0x00
    unsigned short mWorld_no;       // +0x02
    signed char mLink_num;          // +0x04
    unsigned char _pad_5[0x28 - 5];
    LMAP_ROUTE_LINK mLink[8];       // +0x28
};

struct LMAP_LINK_INFO {
    int mId;                        // +0x00
    int _pad_4;
    int mMap_no;                    // +0x08
    int mLink_no;                   // +0x0c
    float mPos[4];                  // +0x10
    unsigned char _pad_20[0x70 - 0x20];
};

struct LMAP_APPEAR_POINT_INFO {
    unsigned char mNo;              // +0x00
    unsigned char _pad_1[0xb];
    float *pPos;                    // +0x0c
};

struct WMAP_LOCAL_MAP_INFO {
    int mId;                        // +0x00
    unsigned char _pad_4[0x3c - 4];
    int mLink_num;                  // +0x3c
    LMAP_LINK_INFO *pLink_info;     // +0x40
    int mAppear_num;                // +0x44
    LMAP_APPEAR_POINT_INFO *pAppear_info; // +0x48
};

struct WMAP_LOCAL_MAP_ENTRY_INFO {
    WMAP_LOCAL_MAP_INFO *pInfo;
    WMAP_LOCAL_MAP_ENTRY_INFO *pNext;
};

struct WMAP_MAP_LIST {
    int mId;
    int mMap_no;
    WMAP_LOCAL_MAP_INFO *pInfo;
    unsigned char _pad_c[0x14];
};

class classWORLD_MAP {
public:
    int mRoute_area_num;            // +0x00
    LMAP_ROUTE_AREA_INFO **ppRoute_list; // +0x04
    int mMap_list_num;              // +0x08
    WMAP_MAP_LIST *mpMap_list;      // +0x0c
    WMAP_LOCAL_MAP_ENTRY_INFO *mpTop; // +0x10
    int route_link_recalc(void);
    int world_route_area_get(int area_no, float *pos, int type);
    LMAP_ROUTE_AREA_INFO *world_route_area_info_get(int i)
    {
        LMAP_ROUTE_AREA_INFO *result;
        if (i < 0 || i >= mRoute_area_num || ppRoute_list == 0) {
            result = 0;
        } else {
            result = ppRoute_list[i];
        }
        return result;
    }
    WMAP_LOCAL_MAP_INFO *local_map_info_get(int id)
    {
        WMAP_MAP_LIST *p;
        int i;
        int count;
        if (id == -1) {
            id = g_default_map_id;
        }
        count = mMap_list_num;
        p = mpMap_list;
        for (i = 0; i < count; i++) {
            if (p->mId == id) {
                return p->pInfo;
            }
            p++;
        }
        return 0;
    }
};

int classWORLD_MAP::route_link_recalc(void)
{
    WMAP_LOCAL_MAP_INFO *pLmap_info;
    LMAP_LINK_INFO *pLink_info;
    LMAP_APPEAR_POINT_INFO *pAppear_info;
    int link;
    int i;
    int j;
    int flag;
    int id;
    WMAP_LOCAL_MAP_ENTRY_INFO *pEntry_info;
    LMAP_ROUTE_AREA_INFO *pRoute;
    LMAP_ROUTE_AREA_INFO *pTarget;
    WMAP_LOCAL_MAP_INFO *pLink_map;
    signed char num;

    for (pEntry_info = mpTop; pEntry_info; pEntry_info = pEntry_info->pNext) {
        pLmap_info = pEntry_info->pInfo;
        if (pLmap_info == 0 || pLmap_info->mLink_num == 0) {
            continue;
        }
        pLink_info = pLmap_info->pLink_info;
        for (link = 0; link < pLmap_info->mLink_num; link++, pLink_info++) {
            id = world_route_area_get(pLmap_info->mId, pLink_info->mPos, 0);
            if (id < 0) {
                continue;
            }
            pRoute = world_route_area_info_get(id);
            pLink_map = local_map_info_get(pLink_info->mMap_no);
            if (pLink_map == 0 || pLink_map->mAppear_num == 0) {
                continue;
            }
            pAppear_info = pLink_map->pAppear_info;
            if (pAppear_info == 0) {
                continue;
            }
            flag = 0;
            for (i = 0; i < pLink_map->mAppear_num; i++, pAppear_info++) {
                if (pAppear_info->mNo == pLink_info->mLink_no) {
                    flag = 1;
                    break;
                }
            }
            if (!flag || pAppear_info->pPos == 0) {
                continue;
            }
            id = world_route_area_get(pLink_map->mId, pAppear_info->pPos, 0);
            if (id < 0) {
                continue;
            }
            pTarget = world_route_area_info_get(id);
            flag = 0;
            num = pRoute->mLink_num;
            j = 0;
            while (j < num) {
                if (pRoute->mLink[j].pArea && pRoute->mLink[j].pArea->mWorld_no == pTarget->mWorld_no) {
                    flag = 1;
                    break;
                }
                j++;
            }
            if (flag || num >= 7) {
                continue;
            }
            j = pRoute->mLink_num++;
            pRoute->mLink[j].mArea_no = 0;
            pRoute->mLink[j].pArea = pTarget;
            pRoute->mLink[j].mType = 1;
        }
    }
    return 1;
}

#endif
