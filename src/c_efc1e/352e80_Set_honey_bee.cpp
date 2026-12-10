// Recovered from c_efc1e.cpp: Set_honey_bee at 0x352e80, 252 bytes.

// Recovered from c_efc1e.cpp: Set_honey_bee at 0x352e80, 252 bytes.
// Spawns a swarm of num bees (request 0x80000001e000d) around Pos: enables
// drawing, sets the colour, radius and counters, clears the velocity and
// copies the target position. Returns 1 on success, 0 for an empty swarm
// or a failed allocation.

#ifndef RECOVERED_SET_HONEY_BEE_CPP
#define RECOVERED_SET_HONEY_BEE_CPP

#include "include/vu0.h"

class classEFC1E {
public:
    unsigned char _pad_0[0x10];
    unsigned short m10;         // +0x10
    unsigned char m12;          // +0x12
    unsigned char m13;          // +0x13
    unsigned char _pad_14[0x20 - 0x14];
    unsigned int mRgba;         // +0x20
    unsigned short mRadius;     // +0x24
    unsigned char _pad_26[2];
    short m28;                  // +0x28
    unsigned char _pad_2a[2];
    unsigned char m2c;          // +0x2c
    unsigned char _pad_2d[0x50 - 0x2d];
    float mSpd[4];              // +0x50
    unsigned char _pad_60[0x94 - 0x60];
    short m94;                  // +0x94
    short m96;                  // +0x96
    float *mpPos;               // +0x98
    unsigned char _pad_9c[4];
    sceVu0FVECTOR mPos;         // +0xa0
    unsigned int mNum;          // +0xb0
    unsigned int mb4;           // +0xb4
};

extern unsigned char DAT_004e7490[];
extern "C" void *call__19classEFC_SYS_COMMONFUl(void *, unsigned long);

unsigned int Set_honey_bee(void *Pos, unsigned int rgba, unsigned short radius, unsigned int num)
{
    classEFC1E *pEfc;

    if (num == 0) {
        return 0;
    }
    if ((pEfc = (classEFC1E *)call__19classEFC_SYS_COMMONFUl(
             DAT_004e7490, ((unsigned long)0x800 << 32) | 0x1e000d)) != 0) {
        pEfc->m10 |= 1;
        pEfc->m13 = 0;
        pEfc->m2c = 0;
        pEfc->m12 = 1;
        pEfc->m28 = -10;
        pEfc->m94 = 2;
        pEfc->m96 = 30;
        pEfc->mb4 = 0;
        pEfc->mNum = num;
        pEfc->mRadius = radius;
        pEfc->mRgba = rgba;
        pEfc->mpPos = (float *)Pos;
        pEfc->mSpd[0] = 0.0f;
        pEfc->mSpd[1] = 0.0f;
        pEfc->mSpd[2] = 0.0f;
        pEfc->mSpd[3] = 1.0f;
        sceVu0CopyVector(pEfc->mPos, pEfc->mpPos);
        return 1;
    }
    return 0;
}

#endif
