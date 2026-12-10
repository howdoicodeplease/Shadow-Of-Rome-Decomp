// Recovered from c_efc1b.cpp: Set_section_blood at 0x320160, 212 bytes.
// nested ifs share one return 0

#ifndef RECOVERED_SET_SECTION_BLOOD_CPP
#define RECOVERED_SET_SECTION_BLOOD_CPP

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
    int m24;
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
    unsigned char _pad_a2;
    unsigned char mat_no;
    unsigned short radius;
};

class classEFC_SYS_COMMON {
public:
    void* call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;

unsigned int Set_section_blood(classOBJ_MODEL* pObj, unsigned char mat_no, float* ofs,
                               unsigned short radius)
{
    classEFC1B* pEfc;
    if (pObj) {
        pEfc = (classEFC1B*)DAT_004e7490.call((unsigned long)0x800 << 32 | 0x71b0002);
        if (pEfc) {
            pEfc->pObj = pObj;
            pEfc->mat_no = mat_no;
            sceVu0CopyVector(pEfc->ofs, ofs);
            pEfc->radius = radius;
            pEfc->flag |= 1;
            pEfc->color = 0x7f00007f;
            pEfc->m13 = 0;
            pEfc->m2C = 0;
            pEfc->m12 = 1;
            pEfc->m28 = -10;
            pEfc->mA1 = 43;
            return 1;
        }
    }
    return 0;
}

#endif
