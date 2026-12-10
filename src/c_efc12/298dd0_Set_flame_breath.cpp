// Recovered from c_efc12.cpp: Set_flame_breath at 0x298dd0, 256 bytes.
// random step kept in a local; timer mask is 0x0fff0000

#ifndef RECOVERED_SET_FLAME_BREATH_CPP
#define RECOVERED_SET_FLAME_BREATH_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classEFC12 {
public:
    unsigned char _pad_0[16];
    unsigned short mFlag; // +0x10
    unsigned char mR0; // +0x12
    unsigned char mR1; // +0x13
    unsigned char _pad_14[12];
    unsigned int mColor; // +0x20
    int mTimer; // +0x24
    unsigned char _pad_28[4];
    unsigned char m2c; // +0x2c
    unsigned char _pad_2d[19];
    classOBJ_MODEL * mpObj; // +0x40
    unsigned char _pad_44[76];
    sceVu0FVECTOR mOffset; // +0x90
};

struct EFC12_VIEW {
    unsigned char _pad_0[0x9c];
    float mScale; // +0x9c
    unsigned char mJnt; // +0xa0
    unsigned char _pad_a1;
    unsigned char mType; // +0xa2
};

class classEFC_SYS_COMMON {
public:
    classEFC12 * call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;
extern "C" unsigned int DAT_004ec270;

unsigned int Set_flame_breath(classOBJ_MODEL * pObj, float * offset, unsigned int flag)
{
    classEFC12 * pEfc;

    if ((pEfc = DAT_004e7490.call(0x120007)) != 0) {
        pEfc->mpObj = pObj;
        ((EFC12_VIEW *)pEfc)->mJnt = flag & 0x3f;
        ((EFC12_VIEW *)pEfc)->mType = (flag >> 6) & 3;
        sceVu0CopyVector(pEfc->mOffset, offset);
        ((EFC12_VIEW *)pEfc)->mScale = 1.0f;
        pEfc->mFlag |= 0x39;
        pEfc->mColor = 0x7f7f7f7f;
        pEfc->mR1 = 0;
        unsigned int rng = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
        DAT_004ec270 = rng;
        pEfc->mTimer = (rng & 0xfff0000) + 24;
        pEfc->m2c = 0;
        pEfc->mR0 = 1;
        return 1;
    }
    return 0;
}

#endif
