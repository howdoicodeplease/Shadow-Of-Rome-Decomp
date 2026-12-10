// Recovered from c_efc00.cpp: Set_particle at 0x190110, 400 bytes.
// Set_particle

#ifndef RECOVERED_SET_PARTICLE_CPP
#define RECOVERED_SET_PARTICLE_CPP

// Recovered from efc00.cpp: Set_particle at 0x190110, 400 bytes. Starts a
// particle effect. Data0 holds the effect id (low word) and a parameter
// (high word); Data1 is copied whole into the particle's settings; Data2
// holds a count, an angle, a colour number and a mode. Speed and Range are
// stored, Range also deciding whether the spread is random. Then the
// position and the acceleration are copied, and the settings are clamped
// to valid values.

#include "include/vu0.h"

class classEFC_SYS_COMMON;
class classEFFECT;

class classEFC00_PARTICLE {
public:
    unsigned char _pad_0[4];
    unsigned int mFlag;            // +0x04
    unsigned char _pad_8[0x12 - 0x8];
    unsigned char mClut_no;        // +0x12
    unsigned char _pad_13[0x20 - 0x13];
    int mParam;                    // +0x20
    unsigned char _pad_24[0x48 - 0x24];
    int mNum;                      // +0x48
    short mAngle;                  // +0x4c
    unsigned char _pad_4e[2];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x80 - 0x60];
    sceVu0FVECTOR mAdd;            // +0x80
    unsigned long mData;           // +0x90
    float mSpeed;                  // +0x98
    float mRange;                  // +0x9c
    unsigned char mMode;           // +0xa0
    unsigned char mRange_flag;     // +0xa1
};

extern unsigned int DAT_004ea16c;
extern classEFC_SYS_COMMON DAT_004e7490;

extern "C" classEFFECT * call(classEFC_SYS_COMMON *, unsigned long);

void Set_particle(unsigned long Data0, unsigned long Data1, unsigned long Data2, float Speed, float Range, float * Pos, float * Add)
{
    classEFC00_PARTICLE * pEfc;

    pEfc = (classEFC00_PARTICLE *)call(&DAT_004e7490,
        (((unsigned int)(int)(Data0 & 0xffffffff)) & 0xffffffffUL) << 32);
    if (pEfc) {
        if (DAT_004ea16c & 0x40000000) {
            pEfc->mFlag |= 2;
        }
        pEfc->mParam = Data0 >> 32;
        pEfc->mData = Data1;
        pEfc->mNum = Data2 & 0xffffffff;
        pEfc->mAngle = (unsigned short)(Data2 >> 32) & 0xfff;
        pEfc->mClut_no = Data2 >> 48;
        pEfc->mMode = Data2 >> 56;
        pEfc->mSpeed = Speed;
        pEfc->mRange = Range;
        if (Range == 0.0f) {
            pEfc->mRange_flag = 0;
        } else {
            pEfc->mRange_flag = 1;
        }
        sceVu0CopyVector(pEfc->mPos, Pos);
        sceVu0CopyVector(pEfc->mAdd, Add);
        if (((unsigned char *)pEfc)[0x91] > 2) {
            ((unsigned char *)pEfc)[0x91] = 2;
        }
        if (!((unsigned char *)pEfc)[0x93]) {
            ((unsigned char *)pEfc)[0x93] = 1;
        }
        if (!((unsigned char *)pEfc)[0x92]) {
            ((unsigned char *)pEfc)[0x92] = 1;
        }
    }
}

#endif
