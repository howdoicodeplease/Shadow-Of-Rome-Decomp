// Recovered from c_efc19.cpp: efc1900_smoke_init at 0x30c300, 400 bytes.
// efc1900_smoke_init: random sequence/size/rotation, joint position, packet alloc

// Recovered from c_efc19.cpp: classEFC19::efc1900_smoke_init at 0x30c300,
// 400 bytes. Sets up a smoke effect: picks one of the type's random
// sequences, a random colour offset and rotation, takes its position from
// the owner's matrix for the selected joint and allocates its packets.
// Returns 0 (and marks the effect dead) if packet allocation fails.

#ifndef RECOVERED_EFC1900_SMOKE_INIT_CPP
#define RECOVERED_EFC1900_SMOKE_INIT_CPP

#include "include/vu0.h"

class classEFFECT;

struct EFC19_PARAM {
    unsigned char _pad_0[5];
    unsigned char mSeq_base;        // +0x5
    unsigned char mSeq_num;         // +0x6
    unsigned char mPckt_num;        // +0x7
    unsigned char _pad_8[2];
    unsigned short mSize;           // +0xa
    unsigned char _pad_c[4];
    unsigned int mRgba;             // +0x10
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0xe0];
    float (*mpMat)[4][4];           // +0xe0
};

class classEFC19 {
public:
    unsigned char _pad_0[3];
    unsigned char m3;               // +0x3
    unsigned char _pad_4[0xc];
    unsigned short mStatus;         // +0x10
    unsigned char mType;            // +0x12
    unsigned char m13;              // +0x13
    unsigned char _pad_14[4];
    unsigned int *mpEfd;            // +0x18
    unsigned int *mpSeq;            // +0x1c
    unsigned int mRgba;             // +0x20
    unsigned short mSize;           // +0x24
    unsigned short mRot;            // +0x26
    short m28;                      // +0x28
    unsigned char mWait;            // +0x2a
    unsigned char _pad_2b[0x15];
    classOBJ_MODEL *mpObj;          // +0x40
    unsigned char _pad_44[0xa];
    unsigned char m4E;              // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x44];
    int mA4;                        // +0xa4
    unsigned char _pad_a8[4];
    EFC19_PARAM *mpParam;           // +0xac
    unsigned int mFlag;             // +0xb0

    int efc1900_smoke_init();
};

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

int classEFC19::efc1900_smoke_init()
{
    m3 = 0;
    m4E = 1;
    mStatus |= 0x1f;
    m13 = 0;
    mType = 1;
    mpSeq = mpEfd + mpEfd[mpParam->mSeq_base + RAND_STEP() % mpParam->mSeq_num + 2];
    mWait = ((unsigned char *)mpSeq)[2];
    mSize = mpParam->mSize + (RAND_STEP() & 0x1f);
    mRot = RAND_STEP() & 0xfff;
    m28 = -10;
    mRgba = mpParam->mRgba;
    mA4 = 1;
    sceVu0CopyVector(mPos, mpObj->mpMat[mFlag][3]);
    if (packet_malloc((classEFFECT *)this, 5, mpParam->mPckt_num, 0) == 0) {
        mStatus |= 0x8000;
        return 0;
    }
    return 1;
}

#endif
