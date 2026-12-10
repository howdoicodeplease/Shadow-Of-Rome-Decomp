// Recovered from c_world_map.cpp: classWORLD_MAP::layer_info_get
// at 0x28a060, 184 bytes.

#ifndef RECOVERED_LAYER_INFO_GET_CPP
#define RECOVERED_LAYER_INFO_GET_CPP

class WMAP_LOCAL_MAP_INFO {
public:
    char pad0[0x18];
    int m18;
    int m1c;
    int m20;
    char pad1[0x38 - 0x24];
    void *m38;
};
class classWORLD_MAP {
public:
    void *layer_info_get(WMAP_LOCAL_MAP_INFO *info, int *cell);
    int layer_no_get(WMAP_LOCAL_MAP_INFO *info, int *cell, int arg);
};

void *classWORLD_MAP::layer_info_get(WMAP_LOCAL_MAP_INFO *info, int *cell)
{
    if (cell[0] < 0 || cell[0] >= info->m18)
        return 0;
    if (cell[1] < 0 || cell[1] >= info->m1c)
        return 0;
    if (cell[2] < 0 || cell[2] >= info->m20)
        return 0;
    int no = layer_no_get(info, cell, 0);
    if (no >= 0)
        return (char *)info->m38 + (no << 6);
    return 0;
}

#endif
