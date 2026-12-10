// Recovered from c_efc1a.cpp: efc1a01_pckt_move at 0x319b90, 296 bytes.
// fade in/out on the efc1601 packet walk

// Recovered from c_efc1a.cpp: efc1a01_pckt_move at 0x319b90, 296 bytes.
// Fade in to 127, then fade out; same packet walk as efc1601_pckt_move.

#ifndef RECOVERED_EFC1A01_PCKT_MOVE_CPP
#define RECOVERED_EFC1A01_PCKT_MOVE_CPP

#include "include/vu0.h"

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[2];
    unsigned char m2;               // +0x2
    unsigned char m3;               // +0x3
};

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[7];
    unsigned char mSub;             // +0x7
    int mMode;                      // +0x8
    unsigned char _pad_c[0x11 - 0xc];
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

unsigned int efc1a01_pckt_move(EFC_PCKT_HEAD * pHead)
{
    pHead->mPos[1] += 1.5f;
    switch (pHead->mMode) {
    case 0:
        if (pHead->mAlpha >= 127) {
            pHead->mAlpha = 127;
            pHead->mMode = 1;
        } else {
            pHead->mAlpha += 15;
        }
        break;
    case 1:
        if (pHead->mAlpha < 8) {
            pHead->mAlpha = 0;
            return 0;
        }
        pHead->mAlpha -= 7;
        break;
    }
    if (!pckt_move(pHead)) {
        return 0;
    }
    return 1;
}

#endif
