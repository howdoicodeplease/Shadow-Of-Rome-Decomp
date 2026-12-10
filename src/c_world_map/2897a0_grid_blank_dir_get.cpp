// Recovered from c_world_map.cpp: grid_blank_dir_get at 0x2897a0, 456 bytes.
// big10 clean C

// Recovered from c_world_map.cpp: classWORLD_MAP::grid_blank_dir_get at
// 0x2897a0. Checks the eight grid cells around wpos and sets one bit per
// direction whose cell is walkable (form bit clear) and has a non-zero
// grid value.

#ifndef RECOVERED_GRID_BLANK_DIR_GET_CPP
#define RECOVERED_GRID_BLANK_DIR_GET_CPP

#include "include/vu0.h"

struct WMAP_LMAP_LAYER_INFO {
    short x;                        // +0x00
    short y;                        // +0x02
    short z;                        // +0x04
    short w;                        // +0x06
    short h;                        // +0x08
    short pad;                      // +0x0a
    unsigned char *pGrid;           // +0x0c
    unsigned char *pBit;            // +0x10
};

class classWORLD_MAP {
public:
    int grid_blank_dir_get(WMAP_LMAP_LAYER_INFO *pLayer_info, int *wpos);
};

static inline int form_bit_get(WMAP_LMAP_LAYER_INFO *pLayer_info, int px, int pz)
{
    int x;
    int z;

    if (px < pLayer_info->x || px >= pLayer_info->x + pLayer_info->w) {
        return 1;
    }
    if (pz < pLayer_info->z || pz >= pLayer_info->z + pLayer_info->h) {
        return 1;
    }
    x = px - pLayer_info->x;
    z = pz - pLayer_info->z;
    return ((pLayer_info->pBit + z * (pLayer_info->w / 8 + (pLayer_info->w % 8 ? 1 : 0)))[x / 8] & (1 << x % 8)) != 0;
}

// x0 must stay a short local and dz goes through a second temporary,
// or the loads swap registers (found by tools/shuffle.py).
static inline unsigned char *grid_adr_get(WMAP_LMAP_LAYER_INFO *pLayer_info, int px, int pz)
{
    short x0 = pLayer_info->x;
    if (px < x0 || px >= x0 + pLayer_info->w) {
        return 0;
    }
    if (pz < pLayer_info->z || pz >= pLayer_info->z + pLayer_info->h) {
        return 0;
    }
    int dz = pz - pLayer_info->z;
    int row = dz;
    return pLayer_info->pGrid + row * pLayer_info->w + (px - x0);
}

int classWORLD_MAP::grid_blank_dir_get(WMAP_LMAP_LAYER_INFO *pLayer_info, int *wpos)
{
    int dir_bit;
    int x0;
    int z0;
    int bit;
    unsigned char *pGrid;

    dir_bit = 0;
    bit = 1;
    for (z0 = -1; z0 <= 1; z0++) {
        for (x0 = -1; x0 <= 1; x0++) {
            if (x0 == 0 && z0 == 0) {
                continue;
            }
            int x = wpos[0];
            if (!form_bit_get(pLayer_info, x + x0, wpos[2] + z0)) {
                pGrid = grid_adr_get(pLayer_info, x + x0, wpos[2] + z0);
                if (pGrid && *pGrid) {
                    dir_bit |= bit;
                }
            }
            bit <<= 1;
        }
    }
    return dir_bit;
}

#endif
