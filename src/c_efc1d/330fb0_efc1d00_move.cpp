// Recovered from c_efc1d.cpp: efc1d00_move at 0x330fb0, 2916 bytes.
// big10 C with vu0.h helpers

#ifndef RECOVERED_EFC1D00_MOVE_CPP
#define RECOVERED_EFC1D00_MOVE_CPP

// Recovered from efc1d.cpp: classEFC1D::efc1d00_move at 0x330fb0, 2916
// bytes. A burst of sparks and smoke. The first frame allocates a packet
// for each spark and each puff. The next frame launches them all: a random
// point in a box around the effect, a sideways speed (either random in
// both axes, or along a random direction near the effect's angle), a random
// rise, the effect's colour and alpha, a random rotation with a size that
// shrinks with a random share of the life, and a pattern: one of two for
// the sparks, one of four (with a random delay) for the smoke. Then the
// packets are moved until none is left and the effect is told to end.

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[6];
    unsigned char mAlpha;          // +0x06
    unsigned char m7;              // +0x07
    unsigned int mDelay;           // +0x08
    unsigned int mC;               // +0x0c
    unsigned char mFlag;           // +0x10
    unsigned char mWait;           // +0x11
    unsigned char mType;           // +0x12
    unsigned char _pad_13;
    unsigned int * mpSeq;          // +0x14
    unsigned int mRgba;            // +0x18
    unsigned int mRot;             // +0x1c
    sceVu0FVECTOR mPos;            // +0x20
    sceVu0FVECTOR mSpd;            // +0x30
};

// Mersenne Twister state.
class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
};

class classEFC1D {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    union {
        unsigned int mRgba;        // +0x20
        unsigned char mRgba_c[4];
    };
    unsigned short mSize;          // +0x24
    unsigned short mSize_hi;       // +0x26
    unsigned char _pad_28[0x2c - 0x28];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[0x50 - 0x3c];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x90 - 0x60];
    unsigned int mSpark_num;       // +0x90
    unsigned int mSmoke_num;       // +0x94
    float mSpd;                    // +0x98
    int mAng;                      // +0x9c
    unsigned char _pad_a0[0xc8 - 0xa0];
    unsigned char mEnd_flag;       // +0xc8
    void efc1d00_move(void);
};

extern classRANDOM DAT_00544840;

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" void RotVectorY(float *, float *, short);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1d00_pckt_move(void);

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

// Mersenne Twister draw.
inline unsigned int rand_u32(classRANDOM * pRnd)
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

// Mersenne Twister draw as a float in [0, 1).
inline float rand_float(classRANDOM * pRnd)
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
    return 2.3283064e-10f * y;
}

#define FRAND() rand_float(&DAT_00544840)

#define SPR       ((float *)0x70000000)
#define SPR_ANG   (*(short *)0x70000280)
#define SPR_BOX   (*(float *)0x700002e0)
#define SPR_RISE  (*(float *)0x700002e4)
#define SPR_LIFE  (*(int *)0x700002e8)

void classEFC1D::efc1d00_move(void)
{
    EFC_PCKT_POLYGON * pPckt;
    unsigned int i;
    float rate;

    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, mSpark_num + mSmoke_num, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
    case 1:
        SPR_BOX = 0.1f * Vu0IntToFloat(mSize);
        SPR_RISE = 0.875f * mSpd;
        SPR_LIFE = (int)(0.2f * Vu0IntToFloat(mSize));
        i = 0;
        while (i < mSpark_num + mSmoke_num) {
            if (!(pPckt = call(mpSys))) {
                goto next;
            }
            pPckt->mPos[0] = mPos[0] + (SPR_BOX * FRAND() - 0.5f * SPR_BOX);
            pPckt->mPos[1] = mPos[1] + (SPR_BOX * FRAND() - 0.5f * SPR_BOX);
            pPckt->mPos[2] = mPos[2] + (SPR_BOX * FRAND() - 0.5f * SPR_BOX);
            pPckt->mPos[3] = 1.0f;
            if (mAng == -1) {
                pPckt->mSpd[0] = 0.5f * mSpd - mSpd * FRAND();
                pPckt->mSpd[2] = 0.5f * mSpd - mSpd * FRAND();
            } else {
                SPR_ANG = mAng + (rand_u32(&DAT_00544840) & 0x1ff) - 256;
                SPR[2] = 0.5f * mSpd - mSpd * FRAND();
                ((int *)SPR)[3] = 0;
                ((int *)SPR)[1] = 0;
                ((int *)SPR)[0] = 0;
                RotVectorY(pPckt->mSpd, SPR, (short)(SPR_ANG & 0xfff));
            }
            pPckt->mSpd[1] = SPR_RISE * FRAND();
            ((int *)pPckt->mSpd)[3] = 0;
            pPckt->mAlpha = mRgba_c[3];
            pPckt->m7 = 8;
            pPckt->mType = 1;
            pPckt->mRgba = mRgba;
            rate = FRAND();
            pPckt->mRot = (rand_u32(&DAT_00544840) & 0xffff0000) +
                          (mSize - Vu0FloatToInt(rate * Vu0IntToFloat(SPR_LIFE)));
            pPckt->mFlag = 1;
            pPckt->mC = 20;
            if (i < mSpark_num) {
                pPckt->mpSeq = mpEfd + mpEfd[(RAND_STEP() & 1) + 9];
                pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
                pPckt->mDelay = 0;
            } else {
                pPckt->mpSeq = mpEfd + mpEfd[(RAND_STEP() & 3) + 13];
                pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
                pPckt->mDelay = (rand_u32(&DAT_00544840) & 0x1ff) + 48;
            }
        next:
            i++;
        }
        mRno0 = 2;
    case 2:
        break;
    }
    if (!move(mpSys, (void *)efc1d00_pckt_move) && mEnd_flag) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
