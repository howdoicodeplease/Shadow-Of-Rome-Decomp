struct WMAP_LOCAL_MAP_INFO {
    unsigned short id;
    unsigned char pad[102];
};

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO* local_route_area_info_get(WMAP_LOCAL_MAP_INFO* info,
                                                   unsigned int id);
};

WMAP_LOCAL_MAP_INFO* classWORLD_MAP::local_route_area_info_get(
    WMAP_LOCAL_MAP_INFO* info, unsigned int id)
{
    int i;
    int count = *(int *)((char*)info + 0x4c);
    WMAP_LOCAL_MAP_INFO* p = *(WMAP_LOCAL_MAP_INFO **)((char*)info + 0x50);
    for (i = 0; i < count; i++) {
        if (p->id == id) {
            return p;
        }
        p++;
    }
    return 0;
}
