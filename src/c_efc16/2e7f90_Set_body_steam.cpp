// Recovered from c_efc16.cpp: Set_body_steam at 0x2e7f90, 372 bytes.
// body steam; PRNG macro, chained zero stores

// Set_body_steam at 0x2e7f90, 372 bytes.

#ifndef RECOVERED_SET_BODY_STEAM_CPP
#define RECOVERED_SET_BODY_STEAM_CPP

#include "include/vu0.h"

class classEFC_SYS_COMMON;
class classOBJ_MODEL;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0xe0];
    unsigned int m0e0;     // +0xe0
};

class classEFC16 {
public:
    unsigned char _pad_0[0x10];
    unsigned short m10;    // +0x10
    unsigned char m12;     // +0x12
    unsigned char m13;     // +0x13
    unsigned char _pad_14[0x20 - 0x14];
    unsigned int m20;      // +0x20
    unsigned int m24;      // +0x24
    unsigned char _pad_28[0x2c - 0x28];
    unsigned char m2c;     // +0x2c
    unsigned char _pad_2d[0x40 - 0x2d];
    unsigned int m40;      // +0x40
    unsigned char _pad_44[0x50 - 0x44];
    sceVu0FVECTOR m50;     // +0x50
    unsigned char _pad_60[0x70 - 0x60];
    sceVu0FVECTOR m70;     // +0x70
    unsigned char _pad_80[0x90 - 0x80];
    sceVu0FVECTOR m90;     // +0x90
    unsigned char mA0;     // +0xa0
    unsigned char mA1;     // +0xa1
    unsigned char mA2;     // +0xa2
    unsigned char _pad_a3[1];
    unsigned char mA4;     // +0xa4
    unsigned char _pad_a5[7];
    unsigned int mAC;      // +0xac
};

extern int DAT_004e7490 __attribute__((section(".data")));
// Shared pseudo-random seed at 0x4ec270, stepped in place. It must be one
// assignment expression: separate statements put the xor result in
// a different register.
#define RAND_STEP() ((*(unsigned int *)0x4ec270) = \
    (((*(unsigned int *)0x4ec270) << 1) + ((*(unsigned int *)0x4ec270) >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void * call(classEFC_SYS_COMMON *, unsigned long);

unsigned int Set_body_steam(classOBJ_MODEL * pObj, float * offset,
                            unsigned int flag, unsigned int clothes)
{
    classEFC16 * pEfc;

    if ((pEfc = (classEFC16 *)call(
             (classEFC_SYS_COMMON *)&DAT_004e7490,
             ((unsigned long)0x800 << 32) | 0x1160002)) != 0) {
        pEfc->m40 = (unsigned int)pObj;
        pEfc->mA0 = (unsigned char)(flag & 0x3f);
        pEfc->mA1 = (unsigned char)((flag >> 8) & 0x3f);
        pEfc->mA2 = (unsigned char)((flag >> 14) & 0x3f);
        pEfc->mA4 = (unsigned char)((flag >> 6) & 3);
        pEfc->mAC = clothes;

        sceVu0CopyVector(pEfc->m90, offset);
        pEfc->m90[3] = 1.0f;

        pEfc->m10 |= 0x39;
        pEfc->m20 = 0x144f4f4f;
        pEfc->m13 = 0;

        pEfc->m24 = (unsigned int)(RAND_STEP() & 0x0fff0000) + 0x10;
        pEfc->m2c = 0;
        pEfc->m12 = 1;

        sceVu0CopyVector(pEfc->m50,
                         (const float *)(((classOBJ_MODEL *)pEfc->m40)->m0e0 +
                                         pEfc->mA0 * 64 + 0x30));

        pEfc->m70[0] = pEfc->m70[1] = pEfc->m70[2] = pEfc->m70[3] = 0.0f;

        return 1;
    }
    return 0;
}

#endif
