// Recovered from c_em_sharing_man.cpp: route_new_search at 0x32f500, 696 bytes.
// small clean C

// classEM_SHARING_MAN::route_new_search  0x32f500  (696 bytes)
// Searches the world route graph for a new route for pTask from its
// position to its destination. On success the first route point, the
// point count (at most 16) and the points themselves (in walking order)
// are stored in the task. Returns the search result (<= 0 on failure).

#ifndef RECOVERED_ROUTE_NEW_SEARCH_CPP
#define RECOVERED_ROUTE_NEW_SEARCH_CPP

class classWORLD_ROUTE {
public:
    short mNum;                     // +0x0
    short mRoute[1];                // +0x2
    int route_dst_pos_calc(float *pos, int area, float *dst_pos, int dst_area, float *out);
};

class classEM_SHARING {
public:
    char pad0[3];
    signed char mResult;            // +0x3
    char pad4[0x10 - 0x4];
    float mDst_pos[4];              // +0x10
    float mOut_pos[4];              // +0x20
    float mPos[4];                  // +0x30
    int mArea;                      // +0x40
    int mDst_area;                  // +0x44
    short mRoute_top;               // +0x48
    signed char mRoute_num;         // +0x4a
    signed char mRoute_ok;          // +0x4b
    char pad4c[0x50 - 0x4c];
    short mRoute[16];               // +0x50
};

class classEM_SHARING_MAN {
public:
    int route_new_search(classEM_SHARING *pTask);
};

extern classWORLD_ROUTE World_route;

int classEM_SHARING_MAN::route_new_search(classEM_SHARING *pTask)
{
    int i;
    int cnt;

    pTask->mResult = World_route.route_dst_pos_calc(pTask->mPos, pTask->mArea, pTask->mDst_pos, pTask->mDst_area, pTask->mOut_pos);
    if (pTask->mResult <= 0) {
        pTask->mRoute_ok = 0;
        return pTask->mResult;
    }
    pTask->mRoute_ok = pTask->mResult;
    pTask->mRoute_top = World_route.mRoute[0];
    cnt = World_route.mNum - 1;
    if (cnt > 15)
        cnt = 15;
    pTask->mRoute_num = cnt;
    for (i = 0; i <= cnt; i++)
        pTask->mRoute[pTask->mRoute_num - i] = World_route.mRoute[World_route.mNum - 1 - i];
    return pTask->mResult;
}

#endif
