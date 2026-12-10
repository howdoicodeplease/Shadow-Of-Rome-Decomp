// Recovered from emf0.cpp: emf0_chop_wep_set at 0x320bd0, 332 bytes.

// emf0_chop_wep_set at 0x320bd0, 332 bytes.

#ifndef RECOVERED_EMF0_CHOP_WEP_SET_CPP
#define RECOVERED_EMF0_CHOP_WEP_SET_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classWEAPON;
class classOBJ_MODEL;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x1b];
    unsigned char m1b;     // +0x1b
    unsigned char _pad_1c[0xb2 - 0x1c];
    short mB2;             // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    unsigned int m0e0;     // +0xe0
};

extern int DAT_004e69e0 __attribute__((section(".data")));

extern "C" classOBJ_MODEL * malloc(classWORK_MAN *, unsigned int, unsigned int,
                                    unsigned int, unsigned int);
extern "C" short Dir_get(float, float, float, float);

classWEAPON * emf0_chop_wep_set(classEMNPC_CORE * pEm, int wep_id, int wep_kind,
                                int jnt0, int jnt1, int rot_fx, int rot_fy)
{
    sceVu0FVECTOR vec0;

    if (wep_kind == -1) {
        wep_kind = pEm->m1b;
    }

    classWEAPON * pWep =
        (classWEAPON *)malloc((classWORK_MAN *)&DAT_004e69e0, 4, wep_id, 0, wep_kind);
    if (pWep == 0) {
        return 0;
    }

    unsigned char * base = (unsigned char *)pWep;

    sceVu0CopyVector((float *)(base + 0x3c0),
                     (const float *)(pEm->m0e0 + (jnt0 << 6) + 0x30));

    if (jnt0 != jnt1) {
        sceVu0CopyVector(vec0,
                         (const float *)(pEm->m0e0 + (jnt1 << 6) + 0x30));
        *(short *)(base + 0x3d0) += (short)rot_fx;

        short dir = Dir_get(*(float *)(base + 0x3c0),
                            *(float *)(base + 0x3c8), vec0[0], vec0[2]);
        *(short *)(base + 0x3d2) = (short)(rot_fy + dir);
        *(short *)(base + 0x3d4) = 0;
    } else {
        *(short *)(base + 0x3d0) += (short)rot_fx;
        *(short *)(base + 0x3d2) = (short)(pEm->mB2 + rot_fy);
        *(short *)(base + 0x3d4) = 0;
    }

    base[0x18] = 0;
    return pWep;
}

#endif
