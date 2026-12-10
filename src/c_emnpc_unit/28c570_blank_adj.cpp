// Recovered from c_emnpc_unit.cpp: blank_adj at 0x28c570, 912 bytes.
// blank-cell push-out, 8 directions via a local macro with a ret flag

// classEMNPC_UNIT::blank_adj  0x28c570  (912 bytes)
// Pushes the unit off a blank (unwalkable) grid cell of the local map: the
// blank-direction bits of its cell are tried in a fixed order and the
// first one set moves the position one cell size along that direction.
// Returns 1 when the position was adjusted.

#ifndef RECOVERED_BLANK_ADJ_CPP
#define RECOVERED_BLANK_ADJ_CPP

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[20];
    float mGrid_size;               // +0x14
};

struct WMAP_LMAP_LAYER_INFO;

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO *local_map_grid_calc(int *, int, float *);
    WMAP_LMAP_LAYER_INFO *layer_info_get(WMAP_LOCAL_MAP_INFO *, int *);
    int form_bit_calc(WMAP_LMAP_LAYER_INFO *, int *);
    int grid_blank_dir_get(WMAP_LMAP_LAYER_INFO *, int *);
};

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[0x44];
    int mFloor;                     // +0x44
    unsigned char _pad_48[8];
    float mPos[4];                  // +0x50
    int blank_adj(void);
};

extern classWORLD_MAP DAT_00526f20;
extern float DAT_00459bc0[8][2];

int classEMNPC_UNIT::blank_adj(void)
{
    WMAP_LOCAL_MAP_INFO *pLmap_info;
    WMAP_LMAP_LAYER_INFO *pLayer;
    int gpos[4];
    int dir_bit;
    float adj_size;
    int ret;

    pLmap_info = DAT_00526f20.local_map_grid_calc(gpos, mFloor, mPos);
    if (pLmap_info == 0)
        return 0;
    pLayer = DAT_00526f20.layer_info_get(pLmap_info, gpos);
    if (pLayer == 0)
        return 0;
    if (!DAT_00526f20.form_bit_calc(pLayer, gpos))
        return 0;
    dir_bit = DAT_00526f20.grid_blank_dir_get(pLayer, gpos);
    adj_size = pLmap_info->mGrid_size;
#define ADJ(bit, n) \
    if (dir_bit & bit) { \
        mPos[0] += adj_size * DAT_00459bc0[n][0]; \
        mPos[2] += adj_size * DAT_00459bc0[n][1]; \
        ret = 1; \
    } else { \
        ret = 0; \
    } \
    if (ret) \
        return 1;
    ADJ(0x08, 3)
    ADJ(0x10, 4)
    ADJ(0x02, 1)
    ADJ(0x40, 6)
    ADJ(0x01, 0)
    ADJ(0x04, 2)
    ADJ(0x20, 5)
    ADJ(0x80, 7)
#undef ADJ
    return 0;
}

#endif
