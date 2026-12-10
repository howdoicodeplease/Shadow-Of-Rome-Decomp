// Recovered from c_world_route.cpp: route_list_make at 0x298010, 368 bytes.
// classWORLD_ROUTE::route_list_make

#ifndef RECOVERED_ROUTE_LIST_MAKE_CPP
#define RECOVERED_ROUTE_LIST_MAKE_CPP

class WMAP_LOCAL_MAP_INFO;

class classWORLD_MAP {
public:
    int local_route_area_get(int, float *);
    WMAP_LOCAL_MAP_INFO *local_map_info_get(int);
    int world_route_area_get(int, float *, int);
};

class classWORLD_ROUTE {
public:
    int route_list_make(int s_area_no, float *s_pos, int g_area_no, float *g_pos);
    int route_list_create_local(WMAP_LOCAL_MAP_INFO *, int, int);
    int route_list_create_world(int, int);
};

extern classWORLD_MAP DAT_00526f20;
extern unsigned short DAT_004be2e8;

int classWORLD_ROUTE::route_list_make(int s_area_no, float *s_pos, int g_area_no, float *g_pos)
{
    int s_node_id;
    int g_node_id;
    int result;

    if (s_area_no == -1)
        s_area_no = DAT_004be2e8;
    if (g_area_no == -1)
        g_area_no = DAT_004be2e8;
    if (s_area_no == g_area_no) {
        s_node_id = DAT_00526f20.local_route_area_get(s_area_no, s_pos);
        if (s_node_id <= 0)
            return -1;
        g_node_id = DAT_00526f20.local_route_area_get(g_area_no, g_pos);
        if (g_node_id <= 0)
            return -2;
        if (s_node_id == g_node_id)
            return -3;
        result = route_list_create_local(DAT_00526f20.local_map_info_get(s_area_no), s_node_id, g_node_id);
    } else {
        s_node_id = DAT_00526f20.world_route_area_get(s_area_no, s_pos, 0);
        if (s_node_id < 0)
            return -1;
        g_node_id = DAT_00526f20.world_route_area_get(g_area_no, g_pos, 0);
        if (g_node_id < 0)
            return -2;
        if (s_node_id == g_node_id)
            return -3;
        result = route_list_create_world(s_node_id, g_node_id);
    }
    return result;
}

#endif
