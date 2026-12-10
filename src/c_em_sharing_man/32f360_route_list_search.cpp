// Recovered from c_em_sharing_man.cpp: route_list_search at 0x32f360, 416 bytes.
// em sharing route list walk; no helpers

// classEM_SHARING_MAN::route_list_search  0x32f360  (416 bytes)
// Advances a shared enemy task along its route list: drops the route it has
// reached, checks it is still on the expected one, and fetches the next
// route point; returns the route type, 0 when unavailable, or -1 at the end.

#ifndef RECOVERED_ROUTE_LIST_SEARCH_CPP
#define RECOVERED_ROUTE_LIST_SEARCH_CPP

struct WMAP_LOCAL_MAP_INFO;

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO *local_map_info_get(int area);
    int world_route_area_get(int area, float *pos, int flag);
    int local_route_area_get(int area, float *pos);
};

class classWORLD_ROUTE {
public:
    int route_area_same_make(int area, float *pos, int area2, float *pos2);
    int near_route_point_get(float *out, WMAP_LOCAL_MAP_INFO *pInfo, float *pos, int route, int type);
};

extern classWORLD_ROUTE DAT_00526f50;
extern classWORLD_MAP DAT_00526f20;

class classEM_SHARING {
public:
    unsigned char _pad_0[3];
    signed char mRoute_type;        // +0x3
    unsigned char _pad_4[0xc];
    float mPos[4];                  // +0x10
    float mDst_pos[4];              // +0x20
    float mRoute_pos[4];            // +0x30
    int mArea;                      // +0x40
    int mDst_area;                  // +0x44
    unsigned char _pad_48[2];
    signed char mRoute_num;         // +0x4a
    signed char mType;              // +0x4b
    unsigned char _pad_4c[2];
    short mRoute[1];                // +0x4e
};

class classEM_SHARING_MAN {
public:
    int route_list_search(classEM_SHARING *pTask, int oc_flag);
};

int classEM_SHARING_MAN::route_list_search(classEM_SHARING *pTask, int oc_flag)
{
    WMAP_LOCAL_MAP_INFO *pNow_lmap_info;
    int my_route;

    pTask->mRoute_type = 0;
    if (!pTask->mType) {
        return 0;
    }
    if (pTask->mRoute_num <= 0) {
        return -1;
    }
    if (DAT_00526f50.route_area_same_make(pTask->mArea, pTask->mPos, pTask->mDst_area, pTask->mDst_pos) > 0) {
        return -1;
    }
    pNow_lmap_info = DAT_00526f20.local_map_info_get(pTask->mArea);
    if (!pNow_lmap_info) {
        return 0;
    }
    if (pTask->mType == 1) {
        my_route = DAT_00526f20.world_route_area_get(pTask->mArea, pTask->mPos, 0);
    } else {
        my_route = DAT_00526f20.local_route_area_get(pTask->mArea, pTask->mPos);
    }
    if (my_route == pTask->mRoute[pTask->mRoute_num]) {
        pTask->mRoute_num--;
        if (pTask->mRoute_num <= 0) {
            return -1;
        }
    } else if (oc_flag && my_route != pTask->mRoute[pTask->mRoute_num + 1]) {
        return -1;
    }
    if (!DAT_00526f50.near_route_point_get(pTask->mRoute_pos, pNow_lmap_info, pTask->mPos,
                                           pTask->mRoute[pTask->mRoute_num], pTask->mType - 1)) {
        return 0;
    }
    pTask->mRoute_type = pTask->mType;
    return pTask->mRoute_type;
}

#endif
