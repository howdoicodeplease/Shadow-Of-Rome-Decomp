// Recovered from c_emnpc_unit.cpp: wall_adj at 0x28c2b0, 704 bytes.
// small clean C

// classEMNPC_UNIT::wall_adj  0x28c2b0  (704 bytes)
// Pushes the unit out of the walls of the world map grid. At its grid
// cell it checks the blocked directions 3 and 4
// first, then, at the cell it ends up in, directions 1 and 6, moving the
// position one cell size along each blocked direction's push vector.
// Returns the directions applied (any), or 0 when off the map.

#ifndef RECOVERED_WALL_ADJ_CPP
#define RECOVERED_WALL_ADJ_CPP

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

struct WMAP_LOCAL_MAP_INFO {
    char pad0[0x14];
    float mGrid_size;               // +0x14
};

struct WMAP_LMAP_LAYER_INFO;

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO *local_map_grid_calc(int *wpos, int area, float *pos);
    WMAP_LMAP_LAYER_INFO *layer_info_get(WMAP_LOCAL_MAP_INFO *pInfo, int *wpos);
    int form_bit_calc(WMAP_LMAP_LAYER_INFO *pLayer, int *wpos);
    int grid_blank_dir_get(WMAP_LMAP_LAYER_INFO *pLayer, int *wpos);
};

class classEMNPC_UNIT {
public:
    char pad0[0x44];
    int mArea;                      // +0x44
    char pad48[0x50 - 0x48];
    sceVu0FVECTOR mPos;             // +0x50
    char pad60[0xc70 - 0x60];
    sceVu0FVECTOR mOld_pos;         // +0xc70
    int wall_adj();
};

extern classWORLD_MAP DAT_00526f20;
extern float DAT_00459bc0[8][2];

extern "C" void sceVu0SubVector(float *v0, float *v1, float *v2);

static inline int Wall_dir_adj(classEMNPC_UNIT *pUnit, int dir_bit, int dir, float adj_size)
{
    if (dir_bit & (1 << dir)) {
        pUnit->mPos[0] += adj_size * DAT_00459bc0[dir][0];
        pUnit->mPos[2] += adj_size * DAT_00459bc0[dir][1];
        return 1;
    }
    return 0;
}

int classEMNPC_UNIT::wall_adj()
{
    WMAP_LOCAL_MAP_INFO *pLmap_info;
    WMAP_LMAP_LAYER_INFO *pLayer;
    int wpos[4];
    int dir_bit;
    float adj_size;
    sceVu0FVECTOR mvec;
    int adj_flag;

    adj_flag = 0;
    pLmap_info = DAT_00526f20.local_map_grid_calc(wpos, mArea, mPos);
    if (!pLmap_info)
        return 0;
    pLayer = DAT_00526f20.layer_info_get(pLmap_info, wpos);
    if (!pLayer)
        return 0;
    if (!DAT_00526f20.form_bit_calc(pLayer, wpos))
        return 0;
    dir_bit = DAT_00526f20.grid_blank_dir_get(pLayer, wpos);
    adj_size = pLmap_info->mGrid_size;
    sceVu0SubVector(mvec, mPos, mOld_pos);
    adj_flag |= Wall_dir_adj(this, dir_bit, 3, adj_size);
    adj_flag |= Wall_dir_adj(this, dir_bit, 4, adj_size);
    if (!(pLmap_info = DAT_00526f20.local_map_grid_calc(wpos, mArea, mPos)))
        return adj_flag;
    pLayer = DAT_00526f20.layer_info_get(pLmap_info, wpos);
    if (!pLayer)
        return adj_flag;
    if (!DAT_00526f20.form_bit_calc(pLayer, wpos))
        return adj_flag;
    dir_bit = DAT_00526f20.grid_blank_dir_get(pLayer, wpos);
    adj_flag |= Wall_dir_adj(this, dir_bit, 1, adj_size);
    adj_flag |= Wall_dir_adj(this, dir_bit, 6, adj_size);
    return adj_flag;
}

#endif
