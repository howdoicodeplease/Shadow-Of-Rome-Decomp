// Recovered from c_efc15.cpp: Set_flower_shower at 0x2e7110, 280 bytes.

// Set_flower_shower at 0x2e7110, 280 bytes.

#ifndef RECOVERED_SET_FLOWER_SHOWER_CPP
#define RECOVERED_SET_FLOWER_SHOWER_CPP

#include "include/vu0.h"

class classEFC_SYS_COMMON;

class classEFC15 {
public:
    unsigned char _pad_0[0x10];
    unsigned short m10;    // +0x10
    unsigned char m12;     // +0x12
    unsigned char m13;     // +0x13
    unsigned char _pad_14[0x20 - 0x14];
    unsigned int m20;      // +0x20
    unsigned int m24;      // +0x24
    short m28;             // +0x28
    unsigned char _pad_2a[2];
    unsigned char m2c;     // +0x2c
    unsigned char _pad_2d[0x48 - 0x2d];
    short m48;             // +0x48
    short m4a;             // +0x4a
    short m4c;             // +0x4c
    unsigned char _pad_4e[2];
    sceVu0FVECTOR m50;     // +0x50
    sceVu0FVECTOR m60;     // +0x60
    unsigned char _pad_70[0x90 - 0x70];
    float m90;             // +0x90
    unsigned int m94;      // +0x94
    unsigned int m98;      // +0x98
};

extern int DAT_004e7490 __attribute__((section(".data")));

extern "C" void * call(classEFC_SYS_COMMON *, unsigned long);

unsigned int Set_flower_shower(float * pos, unsigned short dir_x, unsigned short dir_y,
                               float spd, unsigned int frame, unsigned int attr,
                               float z_ofs, unsigned int num)
{
    classEFC15 * pEfc;

    if ((pEfc = (classEFC15 *)call(
             (classEFC_SYS_COMMON *)&DAT_004e7490,
             (((unsigned long)attr & 0xffffffffUL) << 32) | 0x150008)) != 0) {
    pEfc->m48 = (short)dir_x;
    pEfc->m4a = (short)dir_y;
    pEfc->m4c = 0;
    pEfc->m90 = spd;
    pEfc->m94 = frame;
    pEfc->m28 = (short)(int)z_ofs;
    pEfc->m98 = num;

    sceVu0CopyVector(pEfc->m50, pos);
    sceVu0CopyVector(pEfc->m60, pos);

    pEfc->m10 |= 1;
    pEfc->m20 = 0x607f7f7f;
    pEfc->m13 = 0;
    pEfc->m24 = 0;
    pEfc->m2c = 0;
    pEfc->m12 = 0;

        return 1;
    }
    return 0;
}

#endif
