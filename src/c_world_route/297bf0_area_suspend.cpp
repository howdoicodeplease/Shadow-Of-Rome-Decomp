// area_suspend  0x297bf0  (96 B)  from world_route.cpp
// Looks up the local map info for arg1, then the area info for arg2, and
// clears (resume) or sets (suspend) byte +6.  Returns the area pointer, or
// 0 when either lookup fails.  Verified byte-exact.

struct WMAP_LOCAL_MAP_INFO;

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO *local_map_info_get(int);
    void *local_route_area_info_get(WMAP_LOCAL_MAP_INFO *, unsigned int);
};

class classWORLD_ROUTE {
public:
    void *area_resume(int, int);
    void *area_suspend(int, int);
};

extern classWORLD_MAP DAT_00526f20;

void *classWORLD_ROUTE::area_suspend(int a, int b)
{
    WMAP_LOCAL_MAP_INFO *info = DAT_00526f20.local_map_info_get(a);
    if (info == 0)
        return 0;
    void *area = DAT_00526f20.local_route_area_info_get(info, b);
    if (area != 0)
        *(unsigned char *)((char *)area + 6) = 1;
    return area;
}
