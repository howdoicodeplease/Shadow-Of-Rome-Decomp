// Recovered from c_efc0e.cpp: Set_wep_fire_spark at 0x1d1260, 264 bytes.

// Recovered from c_efc0e.cpp: Set_wep_fire_spark at 0x1d1260, 264 bytes.
// Allocates an EFC0E fire spark (request 0x10e0007) for a weapon: enables the
// draw flags, selects animation entry `anim`, sets the colour, advances the
// 0x4ec270 random seed and mixes its high bits into the size word, sets a -5
// counter and copies the offset (w forced to 1.0) to the effect position.

#ifndef RECOVERED_SET_WEP_FIRE_SPARK_CPP
#define RECOVERED_SET_WEP_FIRE_SPARK_CPP

#include "include/vu0.h"

class classWEAPON;

struct EFC_ANIM_HEAD {
    int pad0[2];
    int mTop[1];
};

class classEFC0E {
public:
    char pad0[0x10];
    unsigned short m10;
    char pad12[0x18 - 0x12];
    EFC_ANIM_HEAD *m18;
    unsigned char *m1c;
    unsigned int m20;
    unsigned int m24;
    short m28;
    unsigned char m2a;
    char pad2b[0x4e - 0x2b];
    unsigned char m4e;
    char pad4f[0x50 - 0x4f];
    sceVu0FVECTOR m50;
};

extern unsigned int DAT_004ec270;
extern unsigned char DAT_004e7490[];

inline int Rand(void)
{
    unsigned int seed = DAT_004ec270;
    seed = ((seed << 1) + (seed >> 31) + 1) ^ 0x873ca9e5;
    DAT_004ec270 = seed;
    return seed;
}
extern "C" void *call__19classEFC_SYS_COMMONFUl(void *, unsigned long);

unsigned int Set_wep_fire_spark(float *ofs, unsigned short radius, unsigned int seq)
{
    classEFC0E *pEfc;

    if ((pEfc = (classEFC0E *)call__19classEFC_SYS_COMMONFUl(
             DAT_004e7490, 0x10e0007UL)) != 0) {
        pEfc->m10 |= 0x1f;
        pEfc->m1c = (unsigned char *)((int *)pEfc->m18 + pEfc->m18->mTop[seq]);
        pEfc->m2a = pEfc->m1c[2];
        pEfc->m20 = 0x7f3f3f7f;
        pEfc->m24 = radius + ((DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u) & 0x0fff0000);
        pEfc->m4e = 1;
        pEfc->m28 = -5;
        ofs[3] = 1.0f;
        sceVu0CopyVector(pEfc->m50, ofs);
        return 1;
    }
    return 0;
}

#endif
