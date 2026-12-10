// Recovered from c_efc09.cpp: efc0901_halbert_init at 0x1cf130, 472 bytes.
// halberd ground-hit effect init

// Recovered from c_efc09.cpp: classEFC09::efc0901_halbert_init at 0x1cf130,
// 472 bytes.
// Sets up the halberd ground-hit effect: copies the offset into the effect,
// picks a random life and angle, moves the offset into world space on the
// scratchpad, drops it to the floor (raised by 10) and keeps the floor hit
// as both the start and current position, then takes the owner's motion
// and frame numbers and sets the effect color.

#ifndef RECOVERED_EFC0901_HALBERT_INIT_CPP
#define RECOVERED_EFC0901_HALBERT_INIT_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classEFC_COLOR;
class classEFFECT;
class classMOTION_SPLINE;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[2];
    unsigned char m2;               // +0x2
};

struct EFC_PCKT_TABLE {
    unsigned char _pad_0[0x1c];
    int mStart;                     // +0x1c
};

struct EFC_MODEL {
    unsigned char _pad_0[0xe0];
    float (*mpMatrix)[4];           // +0xe0
    unsigned char _pad_e4[0x384 - 0xe4];
    struct EFC_OWNER *mpOwner;      // +0x384
};

struct EFC_OWNER {
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
};

class classEFC09 {
public:
    unsigned char _pad_0[16];
    unsigned short mFlag;           // +0x10
    unsigned char mActive;          // +0x12
    unsigned char mKind;            // +0x13
    unsigned char _pad_14[4];
    EFC_PCKT_TABLE *mpTable;        // +0x18
    EFC_PCKT_POLYGON *mpPckt;       // +0x1c
    unsigned char _pad_20[4];
    unsigned short mLife;           // +0x24
    unsigned short mRot;            // +0x26
    short mAlphaSub;                // +0x28
    unsigned char mWait;            // +0x2a
    unsigned char _pad_2b[0x44 - 0x2b];
    EFC_MODEL *mpModel;             // +0x44
    unsigned char _pad_48[6];
    unsigned char mMode;            // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mStart;           // +0x50
    sceVu0FVECTOR mPos;             // +0x60
    sceVu0FVECTOR mOfs;             // +0x70
    unsigned char _pad_80[0x20];
    unsigned int mFrame;            // +0xa0
    unsigned short mCount;          // +0xa4
    unsigned char mNoFloor;         // +0xa6
    unsigned char _pad_a7;
    unsigned char mMotion;          // +0xa8
    void efc0901_halbert_init(float *ofs);
};

class classEFC_COLOR {
public:
    void efc_col_set(classEFFECT *pEfc, unsigned int flag, unsigned int no);
};

class classMOTION_SPLINE {
public:
    unsigned char motion_no_get(unsigned int no);
    unsigned int frame_no_get(unsigned int no);
};

class classADJ_SCR_MAN {
public:
    int floor_height_check(float *pos, float (*is_pos)[4], float (*is_norm)[4]);
};

extern classADJ_SCR_MAN DAT_004c8ad0;
extern classEFC_COLOR DAT_00568f50;
extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classEFC09::efc0901_halbert_init(float *ofs)
{
    sceVu0CopyVector(mOfs, ofs);
    mMode = 1;
    mFlag |= 7;
    mKind = 0;
    mActive = 1;
    mpPckt = (EFC_PCKT_POLYGON *)((int *)mpTable + mpTable->mStart);
    mWait = mpPckt->m2;
    mLife = (RAND_STEP() & 0x1f) + 32;
    mRot = RAND_STEP() & 0xfff;
    mAlphaSub = -5;
    mCount = 8;
    mNoFloor = 0;
    sceVu0ApplyMatrix((float *)0x70000000, mpModel->mpMatrix, mOfs);
    if (!DAT_004c8ad0.floor_height_check((float *)0x70000000, (float (*)[4])0x70000010,
                                         (float (*)[4])0x70000020)) {
        mNoFloor = 1;
    }
    *(float *)0x70000014 += 10.0f;
    sceVu0CopyVector(mStart, (float *)0x70000010);
    sceVu0CopyVector(mPos, (float *)0x70000010);
    mMotion = mpModel->mpOwner->mpMotion->motion_no_get(0);
    mFrame = mpModel->mpOwner->mpMotion->frame_no_get(0);
    DAT_00568f50.efc_col_set((classEFFECT *)this, 0x2000001, 0);
}

#endif
