// Recovered from c_efc15.cpp: efc1500_pckt_move at 0x2e67e0, 824 bytes.
// efc1500_pckt_move

#ifndef RECOVERED_EFC1500_PCKT_MOVE_CPP
#define RECOVERED_EFC1500_PCKT_MOVE_CPP

// efc1500_pckt_move at 0x2e67e0, 824 bytes (c_efc15.cpp). Mover of one
// flower-shower petal: drifts it with a random flutter, pulls it down, damps
// the sideways sway, spins and grows it, fades it once the shower's timer has
// run out, and steps its pattern. Returns 0 when the petal is done.

#include "include/vu0.h"

struct EFC_PCKT_SEQ {
    unsigned char _pad_0[2];
    unsigned char m2;               // +0x2
    unsigned char m3;               // +0x3
};

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[4];
    short m4;                       // +0x4
    unsigned char _pad_6;
    unsigned char mSub;             // +0x7
    float mSway_x;                  // +0x8
    float mSway_z;                  // +0xc
    unsigned char _pad_10;
    unsigned char mCnt;             // +0x11
    unsigned char _pad_12[2];
    EFC_PCKT_SEQ * mpPckt;          // +0x14
    unsigned char _pad_18[3];
    unsigned char mAlpha;           // +0x1b
    unsigned short m1c;             // +0x1c
    unsigned short m1e;             // +0x1e
    sceVu0FVECTOR mPos;             // +0x20
    sceVu0FVECTOR mSpd;             // +0x30
};

// Table of 64 random fractions in [0, 1).
extern float DAT_004272f0[64];

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR_TIMER (*(int *)0x700002e0)

#define FABS(x) ((x) < 0.0f ? -(x) : (x))

static inline unsigned int pckt_move(EFC_PCKT_HEAD * pHead)
{
    EFC_PCKT_SEQ * pPckt;

    if (--pHead->mCnt == 0) {
        pHead->mpPckt++;
        pPckt = pHead->mpPckt;
        if (pPckt->m2 == 0) {
            return 0;
        }
        if (pPckt->m3 & 0x10) {
            pHead->mpPckt = pPckt - pPckt->m2;
            pHead->mCnt = pHead->mpPckt->m2;
        } else {
            pHead->mCnt = pPckt->m2;
        }
    }
    return 1;
}

unsigned int efc1500_pckt_move(EFC_PCKT_HEAD * pHead)
{
    pHead->mPos[0] += pHead->mSpd[0] + (6.0f * DAT_004272f0[RAND_STEP() & 0x3f] - 3.0f);
    pHead->mPos[1] += pHead->mSpd[1] + (float)((RAND_STEP() >> 9) & 1);
    pHead->mPos[2] += pHead->mSpd[2] + (6.0f * DAT_004272f0[RAND_STEP() & 0x3f] - 3.0f);
    pHead->mSpd[1] += -0.1633f;
    if (FABS(pHead->mSpd[0]) < FABS(pHead->mSway_x)) {
        pHead->mSpd[0] = 0.0f;
    } else {
        pHead->mSpd[0] -= pHead->mSway_x;
    }
    if (FABS(pHead->mSpd[2]) < FABS(pHead->mSway_z)) {
        pHead->mSpd[2] = 0.0f;
    } else {
        pHead->mSpd[2] -= pHead->mSway_z;
    }
    if (pHead->m4 & 1) {
        pHead->m1e += 13;
    } else {
        pHead->m1e -= 13;
    }
    if (pHead->m1c < 384) {
        pHead->m1c += 16;
    }
    if (SPR_TIMER == 0) {
        if (pHead->mAlpha <= pHead->mSub) {
            return 0;
        }
        pHead->mAlpha -= pHead->mSub;
    }
    if (!pckt_move(pHead)) {
        return 0;
    }
    return 1;
}

#endif
