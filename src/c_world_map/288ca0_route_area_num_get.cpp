extern unsigned short g_default_map_id;

class classWORLD_MAP {
public:
    int route_area_num_get(int id);
};

int classWORLD_MAP::route_area_num_get(int id)
{
    unsigned char* p;
    int i;
    int count;
    int result;
    if (id == -1) {
        id = g_default_map_id;
    }
    count = *(int *)((char*)this + 8);
    p = *(unsigned char **)((char*)this + 0xc);
    for (i = 0; i < count; i++) {
        if (*(int *)p == id) {
            result = *(int *)(p + 8);
            goto post;
        }
        p += 32;
    }
    result = 0;
post:
    if (result == 0) {
        return 0;
    }
    result = *(int *)(result + 0x4c);
    return result;
}
