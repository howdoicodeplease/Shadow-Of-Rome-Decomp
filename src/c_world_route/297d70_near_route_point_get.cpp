// Recovered from c_world_route.cpp: near_route_point_get at 0x297d70, 408 bytes.
// nearest route point of the next area, shifted by local map offset

#ifndef RECOVERED_NEAR_ROUTE_POINT_GET_CPP
#define RECOVERED_NEAR_ROUTE_POINT_GET_CPP

// Recovered from c_world_route.cpp: classWORLD_ROUTE::near_route_point_get
// at 0x297d70, 408 bytes. Finds the route point of the next area that is
// nearest to s_pos. The points are in the next local map's space, so they
// are shifted by the offset between the two local maps first. type 0 looks
// the area up in the world route table, any other type in the local map.

#include "include/vu0.h"

struct LMAP_FILE_ROUTE_POINT_INFO {
    unsigned char _pad_0[8];
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[0x28];
    float pos[3]; // +0x28
};

struct LMAP_ROUTE_AREA_INFO {
    unsigned char _pad_0[5];
    signed char point_num;                     // +0x05
    unsigned char _pad_6[0xc - 6];
    WMAP_LOCAL_MAP_INFO * pLmap_info;          // +0x0c
    unsigned char _pad_10[0x24 - 0x10];
    LMAP_FILE_ROUTE_POINT_INFO * pPoint_info;  // +0x24
};

class classWORLD_MAP {
public:
    LMAP_ROUTE_AREA_INFO * world_route_area_info_get(int route_no);
    LMAP_ROUTE_AREA_INFO * local_route_area_info_get(WMAP_LOCAL_MAP_INFO * pLocal_map_info, unsigned int route_no);
    int route_point_pos_calc(float * pos, WMAP_LOCAL_MAP_INFO * pLmap_info, LMAP_FILE_ROUTE_POINT_INFO * pRoute_point);
};

extern classWORLD_MAP DAT_00526f20;

float Vu0_distance(float * vec0, float * vec1);

class classWORLD_ROUTE {
public:
    int near_route_point_get(float * dst_pos, WMAP_LOCAL_MAP_INFO * pLmap_info, float * s_pos, int route_id, int type);
};

int classWORLD_ROUTE::near_route_point_get(float * dst_pos, WMAP_LOCAL_MAP_INFO * pLmap_info, float * s_pos, int route_id, int type)
{
    WMAP_LOCAL_MAP_INFO * pNext_lmap_info;
    LMAP_ROUTE_AREA_INFO * pNext_area_info;
    LMAP_FILE_ROUTE_POINT_INFO * pPoint_info;
    float dis;
    float near_dis;
    sceVu0FVECTOR ppos;
    sceVu0FVECTOR near_pos;
    sceVu0FVECTOR n_offset;
    int i;

    if (type == 0) {
        pNext_area_info = DAT_00526f20.world_route_area_info_get(route_id);
    } else {
        pNext_area_info = DAT_00526f20.local_route_area_info_get(pLmap_info, route_id);
    }
    if (!pNext_area_info) {
        return 0;
    }
    pNext_lmap_info = pNext_area_info->pLmap_info;
    if (!pNext_lmap_info) {
        return 0;
    }
    n_offset[0] = pNext_lmap_info->pos[0] - pLmap_info->pos[0];
    n_offset[1] = pNext_lmap_info->pos[1] - pLmap_info->pos[1];
    n_offset[2] = pNext_lmap_info->pos[2] - pLmap_info->pos[2];
    n_offset[3] = 0.0f;
    if (!pNext_area_info->point_num) {
        return 0;
    }
    pPoint_info = pNext_area_info->pPoint_info;
    near_dis = 3.4028235e38f;
    for (i = 0; i < pNext_area_info->point_num; i++, pPoint_info++) {
        DAT_00526f20.route_point_pos_calc(ppos, pNext_lmap_info, pPoint_info);
        sceVu0AddVector(ppos, ppos, n_offset);
        dis = Vu0_distance(s_pos, ppos);
        if (dis < near_dis) {
            near_dis = dis;
            sceVu0CopyVector(near_pos, ppos);
        }
    }
    sceVu0CopyVector(dst_pos, near_pos);
    return 1;
}

#endif
