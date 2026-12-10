// Recovered from c_world_route.cpp: route_dst_pos_calc at 0x297f10, 252 bytes.
// area route then next route point; -3 means goal in same area

#ifndef RECOVERED_ROUTE_DST_POS_CALC_CPP
#define RECOVERED_ROUTE_DST_POS_CALC_CPP

// Recovered from c_world_route.cpp: classWORLD_ROUTE::route_dst_pos_calc
// at 0x297f10, 252 bytes. Builds the area route from start to goal and
// picks the next point to head for. -3 from route_list_make means the goal
// is in the same area, so the goal position is used directly.

#include "include/vu0.h"

struct WMAP_LOCAL_MAP_INFO;

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO * local_map_info_get(int area_no);
};

extern classWORLD_MAP DAT_00526f20;

class classWORLD_ROUTE {
public:
    // mRoute[0] holds the number of entries, so mRoute[mRoute[0] - 1] is
    // the last area of the route.
    short mRoute[1]; // +0x0
    int route_list_make(int s_area_no, float * s_pos, int g_area_no, float * g_pos);
    int near_route_point_get(float * dst_pos, WMAP_LOCAL_MAP_INFO * pLmap_info, float * s_pos, int route_id, int type);
    int route_dst_pos_calc(float * dst_pos, int s_area_no, float * s_pos, int g_area_no, float * g_pos);
};

int classWORLD_ROUTE::route_dst_pos_calc(float * dst_pos, int s_area_no, float * s_pos, int g_area_no, float * g_pos)
{
    WMAP_LOCAL_MAP_INFO * pNow_lmap_info;
    int rep;

    rep = route_list_make(s_area_no, s_pos, g_area_no, g_pos);
    if (rep <= 0) {
        if (rep == -3) {
            sceVu0CopyVector(dst_pos, g_pos);
            return 2;
        }
        return rep;
    }
    pNow_lmap_info = DAT_00526f20.local_map_info_get(s_area_no);
    if (!pNow_lmap_info) {
        return 0;
    }
    if (near_route_point_get(dst_pos, pNow_lmap_info, s_pos, mRoute[mRoute[0] - 1], rep - 1)) {
        return rep;
    }
    return 0;
}

#endif
