// Recovered from c_efc06.cpp: set_fire_children_efc at 0x21c100, 376 bytes.
// spawns one EFC06 fire child

// Recovered from c_efc06.cpp: set_fire_children_efc at 0x21c100, 376 bytes.
// Spawns one EFC06 fire child at pos: sequence seq of the effect data, a
// fixed colour, a random rotation and a random growth (up to 1.5) taken
// from the fraction table, owner object and weapon. Always returns 1.

#ifndef RECOVERED_SET_FIRE_CHILDREN_EFC_CPP
#define RECOVERED_SET_FIRE_CHILDREN_EFC_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWEAPON;
class classEFFECT;

class classEFC06 {
public:
    unsigned char _pad_0[0x10];
    unsigned short flag;            // +0x10
    unsigned char _pad_12;
    unsigned char m13;              // +0x13
    unsigned char _pad_14[4];
    unsigned int *mpEfd;            // +0x18
    unsigned int *mpSeq;            // +0x1c
    unsigned int mRgba;             // +0x20
    unsigned int mRot;              // +0x24
    unsigned short m28;             // +0x28
    unsigned char mWait;            // +0x2a
    unsigned char _pad_2b;
    unsigned char m2C;              // +0x2c
    unsigned char _pad_2d[0x13];
    classOBJ_MODEL *mpObj;          // +0x40
    classWEAPON *mpWep;             // +0x44
    unsigned char _pad_48[2];
    unsigned short m4A;             // +0x4a
    unsigned char _pad_4c[2];
    unsigned char m4E;              // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR pos;              // +0x50
    sceVu0FVECTOR old_pos;          // +0x60
    unsigned char _pad_70[4];
    float mGrow;                    // +0x74
    unsigned char _pad_78[0x26];
    unsigned short m9E;             // +0x9e
    unsigned char _pad_a0[2];
    unsigned char mSeq;             // +0xa2
};

class classEFC_SYS_COMMON {
public:
    classEFFECT *call(unsigned long req);
};

extern classEFC_SYS_COMMON DAT_004e7490;

// Table of 64 random fractions in [0, 1).
extern float DAT_004272f0[64];

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

unsigned int set_fire_children_efc(float *pos, classOBJ_MODEL *pObj, classWEAPON *pPtr,
                                   unsigned char seq)
{
    classEFC06 *pEfc;

    if ((pEfc = (classEFC06 *)DAT_004e7490.call(0x1060007)) != 0) {
        pEfc->m4A = 0;
        pEfc->mSeq = seq;
        pEfc->m4E = 1;
        pEfc->flag |= 0x1f;
        pEfc->mpSeq = pEfc->mpEfd + pEfc->mpEfd[pEfc->mSeq + 2];
        pEfc->mWait = ((unsigned char *)pEfc->mpSeq)[2];
        pEfc->mRgba = 0x5f4f4f4f;
        pEfc->m13 = 0;
        pEfc->mRot = (RAND_STEP() & 0xfff0000) | 0x80;
        pEfc->m2C = 0;
        pEfc->m28 = 0;
        pEfc->mGrow = 1.5f * DAT_004272f0[RAND_STEP() & 0x3f];
        pEfc->m9E = 12;
        sceVu0CopyVector(pEfc->pos, pos);
        sceVu0CopyVector(pEfc->old_pos, pEfc->pos);
        pEfc->mpWep = pPtr;
        pEfc->mpObj = pObj;
    }
    return 1;
}

#endif
