#ifndef RECOVERED_C_WORLD_ROUTE_AREA_ESCAPE_DISABLE_CPP
#define RECOVERED_C_WORLD_ROUTE_AREA_ESCAPE_DISABLE_CPP

// Recovered from c_world_route.cpp: classWORLD_ROUTE::area_escape_disable at
// 0x297630, 152 bytes.  Walks the id string, resolves each id through
// World_map.local_map_info_get(area_no) and local_route_area_info_get, and
// sets byte +7 of the route area.  When the map-info lookup fails it resets
// the result and continues with the next id (rather than breaking); the
// function returns the last resolved area or 0.
//
// id must be an unsigned int masked with 0xff so MWCC keeps the loop
// condition byte in v1 and the promoted id in s0 (andi s0,v1,0xff).

class WMAP_LOCAL_MAP_INFO;
class LMAP_ROUTE_AREA_INFO;

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO *local_map_info_get(int area_no);
    LMAP_ROUTE_AREA_INFO *local_route_area_info_get(
        WMAP_LOCAL_MAP_INFO *pLocal_map_info, unsigned int route_no);
};

extern classWORLD_MAP World_map;

struct LMAP_ROUTE_AREA_INFO {
    char pad0[7];
    unsigned char m7;
};

class classWORLD_ROUTE {
public:
    LMAP_ROUTE_AREA_INFO *area_escape_disable(int area_no,
                                              unsigned char *pRoute_id);
};

LMAP_ROUTE_AREA_INFO *classWORLD_ROUTE::area_escape_disable(
    int area_no, unsigned char *pRoute_id)
{
    LMAP_ROUTE_AREA_INFO *pRoute = 0;
    unsigned int id;

    while (*pRoute_id != 0) {
        id = *pRoute_id & 0xff;
        pRoute_id++;
        WMAP_LOCAL_MAP_INFO *pInfo = World_map.local_map_info_get(area_no);
        if (pInfo == 0) {
            pRoute = 0;
            continue;
        }
        pRoute = World_map.local_route_area_info_get(pInfo, id);
        if (pRoute != 0)
            pRoute->m7 = 1;
    }
    return pRoute;
}

#endif
