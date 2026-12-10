// Recovered from c_efc1b.cpp: efc1b03_pckt_move at 0x31e460, 272 bytes.
// sibling of efc1601_pckt_move

// Recovered from c_efc1b.cpp: efc1b03_pckt_move at 0x31e460, 272 bytes.
// Same packet walk as efc1601_pckt_move (0x2e7230); spin speed from m8, gravity on mSpd[1].

#ifndef RECOVERED_EFC1B03_PCKT_MOVE_CPP
#define RECOVERED_EFC1B03_PCKT_MOVE_CPP

#include "include/vu0.h"

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[2];
    unsigned char m2;               // +0x2
    unsigned char m3;               // +0x3
};

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[7];
    unsigned char mSub;             // +0x7
    short m8;                       // +0x8
    unsigned char _pad_a[0x11 - 0xa];
    unsigned char mCnt;             // +0x11
    unsigned char _pad_12[2];
    EFC_PCKT_POLYGON * mpPckt;      // +0x14
    unsigned char _pad_18[3];
    unsigned char mAlpha;           // +0x1b
    unsigned short m1c;             // +0x1c
    unsigned short m1e;             // +0x1e
    sceVu0FVECTOR mPos;             // +0x20
    sceVu0FVECTOR mSpd;             // +0x30
};

static inline unsigned int pckt_move(EFC_PCKT_HEAD * pHead)
{
    EFC_PCKT_POLYGON * pPckt;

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

unsigned int efc1b03_pckt_move(EFC_PCKT_HEAD * pHead)
{
    pHead->m1c += pHead->m8;
    sceVu0AddVector(pHead->mPos, pHead->mPos, pHead->mSpd);
    pHead->mSpd[1] -= 0.8f;
    if (pHead->mAlpha <= pHead->mSub) {
        return 0;
    }
    pHead->mAlpha -= pHead->mSub;
    if (!pckt_move(pHead)) {
        return 0;
    }
    return 1;
}

#endif
