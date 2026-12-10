// Recovered from c_efc0f.cpp: efc0f01_multipex_toach at 0x1d14a0, 608 bytes.
// multipex torch; PRNG macro

#ifndef RECOVERED_EFC0F01_MULTIPEX_TOACH_CPP
#define RECOVERED_EFC0F01_MULTIPEX_TOACH_CPP

// Recovered from c_efc0f.cpp: classEFC0F::efc0f01_multipex_toach at
// 0x1d14a0, 608 bytes. The torch flame made of 8 packets. Routine 0
// allocates the packets and starts each on the flame animation; routine 1
// follows the parent object 15 units above its offset point, and every
// frame hands the packets a random phase, size, position and colour
// through the scratchpad and steps them with efc0f01_pckt_toach_move.

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[7];
    unsigned char m7;              // +0x07
    unsigned char _pad_8[8];
    unsigned char m10;             // +0x10
    unsigned char m11;             // +0x11
    unsigned char m12;             // +0x12
    unsigned char _pad_13;
    unsigned int * m14;            // +0x14
    unsigned int m18;              // +0x18
    unsigned short m1c;            // +0x1c
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x1b];
    unsigned char m1b;             // +0x1b
    unsigned char _pad_1c[0xe0 - 0x1c];
    float (*mpMtx)[4];             // +0xe0
};

class classEFC0F {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x18 - 0x12];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;            // +0x20
    unsigned short mRadius;        // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpData;    // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[0x50 - 0x44];
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos_old;        // +0x60
    unsigned char _pad_70[0x90 - 0x70];
    sceVu0FVECTOR mOfs;            // +0x90
    unsigned int mSize;            // +0xa0
    unsigned int mPhase;           // +0xa4
    unsigned int mPhase_range;     // +0xa8
    void efc0f01_multipex_toach(void);
};

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_HEAD * call(classEFC_PCKT_SYS *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
unsigned int efc0f01_pckt_toach_move(EFC_PCKT_HEAD * pHead);

// Shared pseudo-random seed at 0x4ec270, stepped in place as one
// assignment expression.
#define RAND_STEP() (*(unsigned int *)0x4ec270 = \
    ((*(unsigned int *)0x4ec270 << 1) + (*(unsigned int *)0x4ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classEFC0F::efc0f01_multipex_toach(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_HEAD * pPckt;
    unsigned int i;
    unsigned int result;
    sceVu0FVECTOR efc_pos;

    sceVu0CopyVector(mPos_old, mPos);
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 8, 0)) {
            mStatus |= 0x8000;
            break;
        }
        pSys = mpData;
        i = 8;
        while (i--) {
            pPckt = call(pSys);
            if (pPckt) {
                pPckt->m7 = 0;
                pPckt->m12 = 0;
                pPckt->m14 = mpEfd + mpEfd[12];
                pPckt->m11 = ((unsigned char *)pPckt->m14)[2];
                pPckt->m18 = mRgba;
                pPckt->m1c = mSize;
                pPckt->m10 = 1;
            }
        }
        mPhase_range = -(mSize >> 3);
        mRno0++;
    case 1:
        if (!mpObj) {
            break;
        }
        if (mpObj->m1b == 1) {
            mStatus |= 0x8000;
        } else {
            sceVu0CopyVector(efc_pos, mOfs);
            sceVu0ApplyMatrix(efc_pos, mpObj->mpMtx, efc_pos);
            sceVu0CopyVector(mPos, efc_pos);
            mPos[1] += 15.0f;
        }
        mPhase = -(RAND_STEP() % -mPhase_range);
        *(unsigned int *)0x700002e0 = mSize;
        sceVu0CopyVector((float *)0x70000000, mPos);
        *(unsigned int *)0x700002e4 = mRgba;
        pSys = mpData;
        *(unsigned int *)0x700002e8 = mRadius;
        result = move(pSys, (void *)efc0f01_pckt_toach_move);
        if (!result) {
            mStatus |= 0x8000;
        } else {
            mRadius = (mRadius + 3) & 0x1f;
        }
        break;
    }
}

#endif
