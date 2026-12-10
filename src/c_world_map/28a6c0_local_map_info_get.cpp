extern unsigned short g_default_map_id;

class classWORLD_MAP {
public:
    int local_map_info_get(int id);
};

int classWORLD_MAP::local_map_info_get(int id)
{
    unsigned char* p;
    int i;
    int count;
    if (id == -1) {
        id = g_default_map_id;
    }
    count = *(int *)((char*)this + 8);
    p = *(unsigned char **)((char*)this + 0xc);
    for (i = 0; i < count; i++) {
        if (*(int *)p == id) {
            return *(int *)(p + 8);
        }
        p += 32;
    }
    return 0;
}
