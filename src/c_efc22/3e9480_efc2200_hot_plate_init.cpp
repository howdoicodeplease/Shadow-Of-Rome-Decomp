// Recovered from c_efc22.cpp: efc2200_hot_plate_init at 0x3e9480, 268 bytes.
// hot plate init; PRNG as one assignment expression

// efc2200_hot_plate_init at 0x3e9480, 268 bytes.

#ifndef RECOVERED_EFC2200_HOT_PLATE_INIT_CPP
#define RECOVERED_EFC2200_HOT_PLATE_INIT_CPP

#include "include/vu0.h"

class classCTRL;

class classEFC22 {
public:
    unsigned char _pad_0[0x10];
    unsigned short m10;        // +0x10
    unsigned char m12;         // +0x12
    unsigned char m13;         // +0x13
    unsigned char _pad_14[4];
    unsigned int m18;          // +0x18
    unsigned int m1c;          // +0x1c
    unsigned int m20;          // +0x20
    unsigned int m24;          // +0x24 (high half is m26)
    short m28;                 // +0x28
    unsigned char m2a;         // +0x2a
    unsigned char _pad_2b[1];
    unsigned char m2c;         // +0x2c
    unsigned char _pad_2d[0x48 - 0x2d];
    unsigned short m48;        // +0x48
    unsigned short m4a;        // +0x4a
    unsigned short m4c;        // +0x4c
    unsigned char m4e;         // +0x4e
    unsigned char _pad_4f[1];
    sceVu0FVECTOR m50;         // +0x50
    sceVu0FVECTOR m60;         // +0x60
    unsigned char _pad_70[0x90 - 0x70];
    classCTRL * m90;           // +0x90
    unsigned int m94;          // +0x94
    unsigned short m98;        // +0x98

    void efc2200_hot_plate_init(classCTRL * pCtrl);
};

// Shared pseudo-random seed at 0x4ec270, stepped in place. It must be one
// assignment expression: separate statements put the xor result in a
// different register.
#define EFC_RAND() (*(unsigned int *)0x4ec270 = \
    ((*(unsigned int *)0x4ec270 << 1) + (*(unsigned int *)0x4ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" unsigned int Calc_vector_direction(float *);

void classEFC22::efc2200_hot_plate_init(classCTRL * pCtrl)
{
    m10 |= 0x147;
    m20 = 0x737f7f7f;
    m13 = 0;

    m24 = EFC_RAND() & 0x0fff0000;

    m2c = 0;
    m12 = 0;
    m4e = 22;
    m28 = -2;

    m1c = m18 + *(unsigned int *)(m18 + 8) * 4;
    m2a = *(unsigned char *)(m1c + 2);

    *(unsigned int *)((char *)this + 0x48) =
        Calc_vector_direction((float *)((char *)this + 0x80));

    m4c = *(unsigned short *)((char *)this + 0x26);
    m94 = 0;
    m90 = pCtrl;
    m98 = 0;

    sceVu0CopyVector(m50, (const float *)((char *)pCtrl + 0x90));
    sceVu0CopyVector(m60, (const float *)((char *)pCtrl + 0x90));

    m48 = 0x400;
    m4a = 0;
    m4c = *(unsigned short *)((char *)this + 0x26);
}

#endif
