// Recovered from c_world_map.cpp: local_map_grid_to_pos at 0x28a450, 160 bytes.
// small thread: clean C + Vu0IntToFloat helper

#ifndef RECOVERED_LOCAL_MAP_GRID_TO_POS_CPP
#define RECOVERED_LOCAL_MAP_GRID_TO_POS_CPP

// classWORLD_MAP::local_map_grid_to_pos  0x28a450  (160 bytes)  from c_world_map.cpp
// Centre of grid cell gpos in world space: origin + gsize * (0.5 + cell).
// Vu0IntToFloat (vu0.h) is needed: retail converts each cell in place and
// reloads 0.5f per row, which a plain (float) cast does not give.

#include "include/vu0.h"

struct WMAP_LOCAL_MAP_INFO {
    char pad0[8];
    float pos[3];
    float grid_size;
};

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO *local_map_grid_to_pos(float *wpos, WMAP_LOCAL_MAP_INFO *pLmap_info, int *gpos);
};

WMAP_LOCAL_MAP_INFO *classWORLD_MAP::local_map_grid_to_pos(float *wpos, WMAP_LOCAL_MAP_INFO *pLmap_info, int *gpos)
{
    float gsize = pLmap_info->grid_size;

    wpos[0] = pLmap_info->pos[0] + gsize * (0.5f + Vu0IntToFloat(gpos[0]));
    wpos[1] = pLmap_info->pos[1] + gsize * (0.5f + Vu0IntToFloat(gpos[1]));
    wpos[2] = pLmap_info->pos[2] + gsize * (0.5f + Vu0IntToFloat(gpos[2]));
    wpos[3] = 1.0f;
    return pLmap_info;
}

#endif
