// Recovered from c_efc11.cpp: efc1100_powder at 0x27bca0, 312 bytes.
// efc1100_powder

#ifndef RECOVERED_EFC1100_POWDER_CPP
#define RECOVERED_EFC1100_POWDER_CPP

// classEFC11::efc1100_powder at 0x27bca0 (312 bytes, c_efc11.cpp).

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classEFC11 {
public:
    unsigned char _pad_0[16];
    unsigned short mStatus;    // +0x10
    unsigned char _pad_12[0x23 - 0x12];
    unsigned char mAlpha;      // +0x23
    unsigned short mRot;       // +0x24
    unsigned short mRot_z;     // +0x26
    unsigned char _pad_28[4];
    unsigned char mRno;        // +0x2c
    unsigned char _pad_2d[0x50 - 0x2d];
    sceVu0FVECTOR mPos;        // +0x50
    sceVu0FVECTOR mPos_old;    // +0x60
    void efc1100_powder(void);
};

extern unsigned char DAT_004c8ad0[];
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define SPR ((float *)0x70000000)

extern "C" unsigned int Set_powder_smoke(float *);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" unsigned int Set_powder_mark(float *, float *);

void classEFC11::efc1100_powder(void)
{
    switch (mRno) {
    case 0:
        mRno++;
    case 1:
        mRot += 8;
        mRot_z = RAND_STEP() & 0xfff;
        Set_powder_smoke(mPos);
        sceVu0SubVector(SPR, mPos, mPos_old);
        sceVu0ScaleVector(SPR, SPR, 0.5f);
        sceVu0AddVector(SPR, SPR, mPos_old);
        Set_powder_smoke(SPR);
        if (mAlpha < 8)
            mStatus |= 0x8000;
        else
            mAlpha -= 8;
        if (Adj_scr_line_check((classADJ_SCR_MAN *)DAT_004c8ad0, 11, mPos, mPos_old, SPR, SPR + 4)) {
            Set_powder_mark(SPR, SPR + 4);
            mStatus |= 0x8000;
        }
        break;
    }
}

#endif
