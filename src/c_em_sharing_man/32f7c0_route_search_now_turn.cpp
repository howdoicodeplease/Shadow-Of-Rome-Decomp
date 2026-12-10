// Recovered from c_em_sharing_man.cpp: route_search_now_turn at 0x32f7c0, 264 bytes.
// group1 clean C

#ifndef RECOVERED_ROUTE_SEARCH_NOW_TURN_CPP
#define RECOVERED_ROUTE_SEARCH_NOW_TURN_CPP

// Recovered from c_em_sharing_man.cpp: route_search_now_turn at 0x32f7c0,
// 264 bytes.
// Keeps the current route when it still fits: a local route (type 2) must
// stay in the same area and a world route (type 1) must lead to another
// area, and the route area found must equal the stored one (+0x48). Then
// the route list is searched again; a hit returns the current route number
// (+0x3). Anything else starts a new route search.

class classWORLD_MAP {
public:
    int world_route_area_get(int area, float *pos, int opt);
    int local_route_area_get(int area, float *pos);
};

class classEM_SHARING {
public:
    char pad0[3];
    signed char mRoute_no;          // +0x03
    char pad4[0x20 - 4];
    float mPos[4];                  // +0x20
    char pad30[0x40 - 0x30];
    int mArea_now;                  // +0x40
    int mArea_tgt;                  // +0x44
    short mRoute_area;              // +0x48
    char pad4a;
    signed char mRoute_type;        // +0x4b
};

class classEM_SHARING_MAN {
public:
    int route_list_search(classEM_SHARING *pTask, int opt);
    int route_new_search(classEM_SHARING *pTask);
    int route_search_now_turn(classEM_SHARING *pTask);
};

extern classWORLD_MAP World_map;

int classEM_SHARING_MAN::route_search_now_turn(classEM_SHARING *pTask)
{
    int ok = 0;
    int area;

    switch (pTask->mRoute_type) {
    case 1:
        area = World_map.world_route_area_get(pTask->mArea_tgt, pTask->mPos, 0);
        if (pTask->mArea_now != pTask->mArea_tgt && area == pTask->mRoute_area) {
            ok = 1;
        }
        break;
    case 2:
        area = World_map.local_route_area_get(pTask->mArea_tgt, pTask->mPos);
        if (pTask->mArea_now == pTask->mArea_tgt && area == pTask->mRoute_area) {
            ok = 1;
        }
        break;
    }
    if (ok && route_list_search(pTask, 1) > 0) {
        return pTask->mRoute_no;
    }
    return route_new_search(pTask);
}

#endif
