// Recovered from c_efc11.cpp: efc1103_pckt_powder_smoke_screen_move at 0x27b570, 248 bytes.
// efc1103 pckt move

#ifndef RECOVERED_EFC1103_PCKT_POWDER_SMOKE_SCREEN_MOVE_CPP
#define RECOVERED_EFC1103_PCKT_POWDER_SMOKE_SCREEN_MOVE_CPP

// efc1103_pckt_powder_smoke_screen_move at 0x27b570 (c_efc11.cpp).

#include "include/vu0.h"

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[2];
    unsigned char m2;               // +0x2
    unsigned char m3;               // +0x3
};

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[7];
    unsigned char mSub;             // +0x7
    unsigned char _pad_8[0x11 - 8];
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

unsigned int efc1103_pckt_powder_smoke_screen_move(EFC_PCKT_HEAD * pHead)
{
    pHead->m1c++;
    pHead->m1e += 2;
    sceVu0AddVector(pHead->mPos, pHead->mPos, pHead->mSpd);
    if (pHead->mAlpha < 3) {
        return 0;
    }
    pHead->mAlpha -= 2;
    if (!pckt_move(pHead)) {
        return 0;
    }
    return 1;
}

#endif
