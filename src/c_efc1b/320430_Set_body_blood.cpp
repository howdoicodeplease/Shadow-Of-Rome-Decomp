// Recovered from c_efc1b.cpp: Set_body_blood at 0x320430, 276 bytes.
// sibling of Set_body_urine

// Recovered from c_efc1b.cpp: Set_body_blood at 0x320430, 276 bytes.
// if/else on each test gives two return-0 tails

#ifndef RECOVERED_SET_BODY_BLOOD_CPP
#define RECOVERED_SET_BODY_BLOOD_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;
};

struct BODY_BURN_TBL {
    signed char mat;
    unsigned char _pad_1[3];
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
    unsigned char mA2;
    unsigned char _pad_a3[0xa8 - 0xa3];
    BODY_BURN_TBL* pTbl;
    float rad;
    unsigned int time;
};

class classEFC_SYS_COMMON {
public:
    void* call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;

unsigned int Set_body_blood(classOBJ_MODEL* pObj, BODY_BURN_TBL* pTbl)
{
    classEFC1B* pEfc;
    unsigned int ret;
    int n;
    if (pObj == 0 || pTbl == 0) {
        ret = 0;
    } else {
        pEfc = (classEFC1B*)DAT_004e7490.call((unsigned long)0x800 << 32 | 0x41b0001);
        if (pEfc != 0) {
            pEfc->pObj = pObj;
            pEfc->pTbl = pTbl;
            pEfc->flag |= 1;
            pEfc->color = 0x7f00007f;
            pEfc->m13 = 0;
            pEfc->m2C = 0;
            pEfc->m12 = 1;
            pEfc->m28 = 0;
            for (n = 0; pEfc->pTbl[n].mat != -1; n++) {
            }
            pEfc->mA1 = (n * 22 + 1) >> 1;
            pEfc->mA2 = n;
            ret = 1;
        } else {
            ret = 0;
        }
    }
    return ret;
}

#endif
