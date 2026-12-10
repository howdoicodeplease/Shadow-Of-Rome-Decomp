// Recovered from c_world_map.cpp: world_route_area_get at 0x289a50, 384 bytes.
// small clean C

#ifndef RECOVERED_WORLD_ROUTE_AREA_GET_CPP
#define RECOVERED_WORLD_ROUTE_AREA_GET_CPP

extern unsigned short g_default_map_id;

struct LMAP_ROUTE_AREA_INFO {
    unsigned short mNo;
    unsigned short mRoute_no;
    unsigned char _pad_4[100];
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[0x4c];
    int mRoute_area_num;
    LMAP_ROUTE_AREA_INFO *pRoute_area;
};

struct WMAP_ROUTE_INFO {
    unsigned char _pad_0[6];
    char mFlag;
};

class classWORLD_MAP {
public:
    int mRoute_area_num;
    WMAP_ROUTE_INFO **ppRoute_list;
    int mMap_list_num;
    unsigned char *pMap_list;
    int world_route_area_get(int area_no, float *pos, int type);
    int local_route_area_get(int area_no, float *pos);
    WMAP_LOCAL_MAP_INFO *local_map_info_get(int id)
    {
        unsigned char *p;
        int i;
        int count;
        if (id == -1) {
            id = g_default_map_id;
        }
        count = mMap_list_num;
        p = pMap_list;
        for (i = 0; i < count; i++) {
            if (*(int *)p == id) {
                return *(WMAP_LOCAL_MAP_INFO **)(p + 8);
            }
            p += 32;
        }
        return 0;
    }
    WMAP_ROUTE_INFO *world_route_area_info_get(int i)
    {
        WMAP_ROUTE_INFO *result;
        if (i < 0 || i >= mRoute_area_num || ppRoute_list == 0) {
            result = 0;
        } else {
            result = ppRoute_list[i];
        }
        return result;
    }
};

int classWORLD_MAP::world_route_area_get(int area_no, float *pos, int type)
{
    int route;
    WMAP_LOCAL_MAP_INFO *info;
    LMAP_ROUTE_AREA_INFO *p;
    int i;
    WMAP_ROUTE_INFO *ri;

    route = local_route_area_get(area_no, pos);
    if (route == 0) {
        return -1;
    }
    info = local_map_info_get(area_no);
    if (info == 0) {
        route = -1;
    } else {
        p = info->pRoute_area;
        if (p == 0) {
            route = -1;
        } else {
            for (i = 0; i < info->mRoute_area_num; i++) {
                if (p->mNo == route) {
                    route = p->mRoute_no;
                    goto done;
                }
                p++;
            }
            route = -1;
        }
    }
done:
    if (type != 0) {
        ri = world_route_area_info_get(route);
        if (ri != 0 && ri->mFlag != 0) {
            return -1;
        }
    }
    return route;
}

#endif
