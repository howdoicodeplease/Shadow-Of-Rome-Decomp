// Recovered from c_efc1a.cpp: Set_ground_burn2 at 0x31b1a0, 220 bytes.
// the call result is assigned inside the if

#ifndef RECOVERED_SET_GROUND_BURN2_CPP
#define RECOVERED_SET_GROUND_BURN2_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classEFC1A {
public:
    unsigned char _pad_0[0x24];
    short size;
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char m2C;
    unsigned char _pad_2d[0x40 - 0x2d];
    classOBJ_MODEL* pObj;
    unsigned char _pad_44[0x48 - 0x44];
    int dir;
    short m4C;
    unsigned char _pad_4e[0x80 - 0x4e];
    sceVu0FVECTOR norm;
};

class classEFC_SYS_COMMON {
public:
    void* call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;
int Calc_vector_direction(float* vec);

unsigned int Set_ground_burn2(classOBJ_MODEL* pObj, float* norm, unsigned short radius)
{
    classEFC1A* pEfc;
    if (pObj == 0) {
        return 0;
    }
    if ((pEfc = (classEFC1A*)DAT_004e7490.call(0x31a0007)) != 0) {
        if (radius > 1920) {
            pEfc->size = 2;
        }
        else if (radius > 960) {
            pEfc->size = 1;
        }
        else {
            pEfc->size = 0;
        }
        pEfc->pObj = pObj;
        sceVu0CopyVector(pEfc->norm, norm);
        pEfc->m2C = 0;
        pEfc->dir = Calc_vector_direction(pEfc->norm);
        pEfc->m4C = 0;
        return 1;
    }
    return 0;
}

#endif
