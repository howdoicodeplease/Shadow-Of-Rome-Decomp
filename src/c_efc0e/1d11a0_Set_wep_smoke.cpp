// Recovered from c_efc0e.cpp: Set_wep_smoke at 0x1d11a0, 192 bytes.

// Recovered from c_efc0e.cpp: Set_wep_smoke at 0x1d11a0, 192 bytes.
// Allocates an EFC0E smoke effect (request 0x20e0002) for a weapon: links the
// weapon, enables the draw flags, points at the first animation entry, sets
// a grey colour, the radius and a -10 counter, and copies the offset (with
// w forced to 1.0) to the effect position. Returns 1 on success.

#ifndef RECOVERED_SET_WEP_SMOKE_CPP
#define RECOVERED_SET_WEP_SMOKE_CPP

#include "include/vu0.h"

class classWEAPON;

struct EFC_ANIM_HEAD {
    int pad0[2];
    int mTop;
};

class classEFC0E {
public:
    char pad0[0x10];
    unsigned short m10;
    char pad12[0x18 - 0x12];
    EFC_ANIM_HEAD *m18;
    unsigned char *m1c;
    unsigned int m20;
    short m24;
    char pad26[2];
    short m28;
    unsigned char m2a;
    char pad2b[0x44 - 0x2b];
    classWEAPON *m44;
    char pad48[0x90 - 0x48];
    sceVu0FVECTOR m90;
};

extern unsigned char DAT_004e7490[];
extern "C" void *call__19classEFC_SYS_COMMONFUl(void *, unsigned long);

unsigned int Set_wep_smoke(float *ofs, classWEAPON *pPtr, unsigned short radius)
{
    classEFC0E *pEfc;

    if ((pEfc = (classEFC0E *)call__19classEFC_SYS_COMMONFUl(
             DAT_004e7490, 0x20e0002UL)) != 0) {
        pEfc->m44 = pPtr;
        pEfc->m10 |= 0x1f;
        pEfc->m1c = (unsigned char *)((int *)pEfc->m18 + pEfc->m18->mTop);
        pEfc->m2a = pEfc->m1c[2];
        pEfc->m20 = 0x3f3f3f3f;
        pEfc->m24 = radius;
        pEfc->m28 = -10;
        ofs[3] = 1.0f;
        sceVu0CopyVector(pEfc->m90, ofs);
        return 1;
    }
    return 0;
}

#endif
