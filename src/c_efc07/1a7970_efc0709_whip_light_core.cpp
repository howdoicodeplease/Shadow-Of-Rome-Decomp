// Recovered from c_efc07.cpp: efc0709_whip_light_core at 0x1a7970, 272 bytes.
// whip light core; PRNG macro

// efc0709_whip_light_core at 0x1a7970, 272 bytes.

#ifndef RECOVERED_EFC0709_WHIP_LIGHT_CORE_CPP
#define RECOVERED_EFC0709_WHIP_LIGHT_CORE_CPP

#include "include/vu0.h"

class classEFC07_LIGHT {
public:
    unsigned char _pad_0[0x10];
    unsigned short m10;    // +0x10
    unsigned char _pad_12[6];
    unsigned int m18;      // +0x18
    unsigned int m1c;      // +0x1c
    unsigned char _pad_20[6];
    unsigned short m26;    // +0x26
    short m28;             // +0x28
    unsigned char m2a;     // +0x2a
    unsigned char _pad_2b[1];
    unsigned char m2c;     // +0x2c
    unsigned char _pad_2d[0x4e - 0x2d];
    unsigned char m4e;     // +0x4e
    unsigned char _pad_4f[1];
    sceVu0FVECTOR m50;     // +0x50
    unsigned char _pad_60[0xa0 - 0x60];
    unsigned int m0a0;     // +0xa0
    unsigned char _pad_a4[2];
    unsigned short m0a6;   // +0xa6

    void efc0709_whip_light_core();
};

// Shared pseudo-random seed at 0x4ec270, stepped in place. It must be one
// assignment expression: separate statements put the xor result in
// a different register.
#define RAND_STEP() ((*(unsigned int *)0x4ec270) = \
    (((*(unsigned int *)0x4ec270) << 1) + ((*(unsigned int *)0x4ec270) >> 31) + 1) ^ 0x873ca9e5u)

void classEFC07_LIGHT::efc0709_whip_light_core()
{
    unsigned int p = m0a0;

    if (p != 0 && *(unsigned int *)(p + 0x38) == 0) {
        m10 |= 0x8000;
        return;
    }

    if (m2c == 0) {
        m10 = 1;
        m1c = m18 + *(unsigned int *)(m18 + 0x1c) * 4;
        m2a = *(unsigned char *)(m1c + 2);

        m26 = RAND_STEP() & 0xfff;

        m28 = -20;
        m4e = 1;
        m2c = 1;
    }

    unsigned short idx = m0a6;
    unsigned int off = (unsigned int)(idx >> 5) << 2;
    unsigned int bit = 1u << (idx & 0x1f);
    unsigned int word = *(unsigned int *)(off + p + 0x90);

    if ((word & bit) != 0) {
        m10 |= 1;
        sceVu0CopyVector(m50,
                         (const float *)(*(unsigned int *)(p + 0x38) + (m0a6 << 4)));
    } else {
        m10 &= 0xfffe;
    }
}

#endif
