// Recovered from c_efc1b.cpp: Set_ground_oil at 0x320620, 204 bytes.
// effect id is a 64-bit (unsigned long) constant written as 0x800 << 32 | x

#ifndef RECOVERED_SET_GROUND_OIL_CPP
#define RECOVERED_SET_GROUND_OIL_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;
};

class classEFC1B {
public:
    unsigned char _pad_0[0x40];
    classOBJ_MODEL* pObj;
    unsigned char _pad_44[0x50 - 0x44];
    sceVu0FVECTOR pos;
    unsigned char _pad_60[0x80 - 0x60];
    sceVu0FVECTOR norm;
    unsigned char _pad_90[0xa4 - 0x90];
    unsigned short radius;
    void efc1b02_init(unsigned char kind);
};

class classEFC_SYS_COMMON {
public:
    void* call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;

unsigned int Set_ground_oil(classOBJ_MODEL* pObj, float* norm, unsigned short radius,
                            unsigned char kind)
{
    classEFC1B* pEfc;
    if (pObj == 0) {
        return 0;
    }
    pEfc = (classEFC1B*)DAT_004e7490.call((unsigned long)0x800 << 32 | 0x21b0002);
    if (pEfc) {
        pEfc->pObj = pObj;
        if (pObj) {
            sceVu0CopyVector(pEfc->pos, pEfc->pObj->pos);
        }
        pEfc->radius = radius;
        sceVu0CopyVector(pEfc->norm, norm);
        pEfc->efc1b02_init(kind);
        return 1;
    }
    return 0;
}

#endif
