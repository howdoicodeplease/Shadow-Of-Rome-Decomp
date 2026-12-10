#ifndef RECOVERED_EMC_ENV_TARGET_LAYER_GET_CPP
#define RECOVERED_EMC_ENV_TARGET_LAYER_GET_CPP

// Recovered from emc_env_func.cpp: Emc_env_target_layer_get at 0x291890,
// 212 bytes.  A null target returns -1.  Character types 0/1/2 call
// WORLD_MAP::local_map_grid_calc(wpos, -1, target+0x90); 0x40/0x41/0x42 use
// (wpos, target+0x44, target+0x50).  A null info returns 0, else
// layer_no_get(info, wpos[1], 0).  `wpos` must be a 16-byte int[4] local: that
// puts the info pointer at sp+8 and the array at sp+0x10; int[2] shifts both
// by eight bytes (three words).

class classWORK_CORE {
public:
    unsigned char m0;
    unsigned char m1;
};

class WMAP_LOCAL_MAP_INFO;

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO *local_map_grid_calc(int *wpos, int area_no,
                                             float *lpos);
    int layer_no_get(WMAP_LOCAL_MAP_INFO *pLmap_info, int grid_y, int err);
};

extern classWORLD_MAP DAT_00526f20;

int Emc_env_target_layer_get(classWORK_CORE *pTarget)
{
    int wpos[4];
    WMAP_LOCAL_MAP_INFO *pInfo = 0;

    if (pTarget == 0)
        return -1;
    switch (pTarget->m1) {
    case 0:
    case 1:
    case 2:
        pInfo = DAT_00526f20.local_map_grid_calc(
            wpos, -1, (float *)((char *)pTarget + 0x90));
        break;
    case 0x40:
    case 0x41:
    case 0x42:
        pInfo = DAT_00526f20.local_map_grid_calc(
            wpos, *(int *)((char *)pTarget + 0x44),
            (float *)((char *)pTarget + 0x50));
        break;
    }
    if (pInfo == 0)
        return 0;
    return DAT_00526f20.layer_no_get(pInfo, wpos[1], 0);
}

#endif
