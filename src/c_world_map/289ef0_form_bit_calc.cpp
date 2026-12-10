// Recovered from c_world_map.cpp: form_bit_calc at 0x289ef0, 232 bytes.
// big10 clean C

// Recovered from world_map.cpp: classWORLD_MAP::form_bit_calc at 0x289ef0.
// Looks up the form bit of a world position in a layer's bit map. Positions
// outside the layer count as set (returns 1).

#ifndef RECOVERED_FORM_BIT_CALC_CPP
#define RECOVERED_FORM_BIT_CALC_CPP

struct WMAP_LMAP_LAYER_INFO {
    short x;                        // +0x00
    short y;                        // +0x02
    short z;                        // +0x04
    short w;                        // +0x06
    short h;                        // +0x08
    short pad;                      // +0x0a
    int reserved;                   // +0x0c
    unsigned char *pBit;            // +0x10
};

class classWORLD_MAP {
public:
    int form_bit_calc(WMAP_LMAP_LAYER_INFO *pLayer_info, int *wpos);
};

int classWORLD_MAP::form_bit_calc(WMAP_LMAP_LAYER_INFO *pLayer_info, int *wpos)
{
    int x;
    int z;

    if (wpos[0] < pLayer_info->x || wpos[0] >= pLayer_info->x + pLayer_info->w) {
        return 1;
    }
    if (wpos[2] < pLayer_info->z || wpos[2] >= pLayer_info->z + pLayer_info->h) {
        return 1;
    }
    x = wpos[0] - pLayer_info->x;
    z = wpos[2] - pLayer_info->z;
    return ((pLayer_info->pBit + z * (pLayer_info->w / 8 + (pLayer_info->w % 8 ? 1 : 0)))[x / 8] & (1 << x % 8)) != 0;
}

#endif
