// Recovered from c_efc1b.cpp: Set_body_urine at 0x320240, 208 bytes.
// if/else per test; success branch first inside

// Recovered from c_efc1b.cpp: Set_body_urine at 0x320240, 208 bytes.
// if/else on each test gives two return-0 tails

#ifndef RECOVERED_SET_BODY_URINE_CPP
#define RECOVERED_SET_BODY_URINE_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;
};

class classEFC1B {
public:
    unsigned char _pad_0[0x10];
    unsigned short flag;
    unsigned char m12;
    unsigned char m13;
    unsigned char _pad_14[0x20 - 0x14];
    unsigned int color;
    short m24;
    unsigned char _pad_26[2];
    short m28;
    unsigned char _pad_2a[0x2c - 0x2a];
    unsigned char m2C;
    unsigned char _pad_2d[0x40 - 0x2d];
    classOBJ_MODEL* pObj;
    unsigned char _pad_44[0x50 - 0x44];
    sceVu0FVECTOR pos;
    unsigned char _pad_60[0x90 - 0x60];
    sceVu0FVECTOR ofs;
    unsigned char _pad_a0[0xa1 - 0xa0];
    unsigned char mA1;
    unsigned char _pad_a2[0xac - 0xa2];
    float rad;
    unsigned int time;
};

class classEFC_SYS_COMMON {
public:
    void* call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;

unsigned int Set_body_urine(classOBJ_MODEL* pObj, float radius, unsigned int time)
{
    classEFC1B* pEfc;
    unsigned int ret;
    if (pObj == 0) {
        ret = 0;
    } else {
        pEfc = (classEFC1B*)DAT_004e7490.call((unsigned long)0x800 << 32 | 0x61b0002);
        if (pEfc != 0) {
            pEfc->pObj = pObj;
            pEfc->rad = radius;
            pEfc->time = time;
            pEfc->flag |= 1;
            pEfc->color = 0x7f10d0e0;
            pEfc->m13 = 0;
            pEfc->m2C = 0;
            pEfc->m12 = 1;
            pEfc->m28 = -20;
            pEfc->mA1 = 7;
            pEfc->m24 = 0x200;
            ret = 1;
        } else {
            ret = 0;
        }
    }
    return ret;
}

#endif
