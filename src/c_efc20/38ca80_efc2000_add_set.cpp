// Recovered from c_efc20.cpp: efc2000_add_set at 0x38ca80, 704 bytes.
// tooling clean C

#ifndef RECOVERED_EFC2000_ADD_SET_CPP
#define RECOVERED_EFC2000_ADD_SET_CPP

// efc2000_add_set (0x38ca80): gives a new effect 2000 polygon a random
// upward acceleration turned by a random Y angle and a random timer.

#include "include/vu0.h"

struct EFC_PCKT_HEAD;

struct EFC_ANIM_TYPE {
    unsigned char mU;
    unsigned char mV;
    unsigned char mTime;            // +0x2
    unsigned char mFlag;            // +0x3
};

struct EFC2000_PCKT_FREE {
    unsigned char mTimer0;          // +0x0
    unsigned char mTimer1;          // +0x1
    unsigned char mMode;            // +0x2
    signed char mRot_add;           // +0x3
    unsigned short mWait;           // +0x4
};

struct EFC_PCKT_POLYGON_EX {
    unsigned char _pad_0[8];
    unsigned char mFree[9];         // +0x8 (EFC2000_PCKT_FREE)
    unsigned char mTimer;           // +0x11
    unsigned char _pad_12[2];
    EFC_ANIM_TYPE *mpTbl;           // +0x14
    unsigned char _pad_18[3];
    unsigned char mAlpha8;          // +0x1b
    unsigned char _pad_1c[2];
    unsigned short mRot;            // +0x1e
    sceVu0FVECTOR mPos;             // +0x20
    sceVu0FVECTOR mSpd;             // +0x30
    sceVu0FVECTOR mAcc;             // +0x40
};

class classRANDOM {
public:
    unsigned int mt[624];
    unsigned int mti;
};

extern classRANDOM DAT_00544840;
extern unsigned int DAT_004ec270;

extern "C" void next_table(classRANDOM *);
void RotVectorY(float *, float *, short);

#define RAND_STEP() (DAT_004ec270 =     ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

inline unsigned int rand_int(classRANDOM *pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return y;
}

inline float rand_float(classRANDOM *pRnd)
{
    return 2.3283064e-10f * rand_int(pRnd);
}

#define SPR ((float *)0x70000000)

void efc2000_add_set(EFC_PCKT_POLYGON_EX *pPckt)
{
    EFC2000_PCKT_FREE *pFree;

    SPR[0] = 0.0f;
    pFree = (EFC2000_PCKT_FREE *)pPckt->mFree;
    SPR[1] = -(0.2f + 0.2f * rand_float(&DAT_00544840));
    SPR[2] = 0.2f + 0.2f * rand_float(&DAT_00544840);
    SPR[3] = 0.0f;
    RotVectorY(pPckt->mAcc, SPR, rand_int(&DAT_00544840) & 0xfff);
    pPckt->mSpd[0] = 0.0f;
    pPckt->mSpd[1] = 0.0f;
    pPckt->mSpd[2] = 0.0f;
    pFree->mTimer1 = pFree->mTimer0 = (RAND_STEP() & 7) + 10;
}

#endif
