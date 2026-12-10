// Recovered from c_efc19.cpp: efc1900_pckt_move at 0x30bac0, 536 bytes.
// group3 clean C

// efc1900_pckt_move at 0x30bac0 (c_efc19.cpp).
// Smoke packet: scroll the texture offsets, move by the speed, fade in,
// hold, fade out, then step the packet list.

#ifndef RECOVERED_EFC1900_PCKT_MOVE_CPP
#define RECOVERED_EFC1900_PCKT_MOVE_CPP

#include "include/vu0.h"

struct EFC19_PARAM {
    unsigned char _pad_0[2];
    unsigned char mFade_in;         // +0x2
    unsigned char mFade_out;        // +0x3
    unsigned char _pad_4[8];
    unsigned short mScroll_u;                // +0xc
    unsigned short mScroll_v;                // +0xe
    unsigned char _pad_10[8];
    float mRise;                    // +0x18
    unsigned char _pad_1c[8];
};

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[2];
    unsigned char m2;
    unsigned char m3;
};

struct EFC19_FADE {
    unsigned int mSpd;              // +0x0
    unsigned int mAlpha;            // +0x4
    unsigned char mRno;             // +0x8
};

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[7];
    unsigned char m7;
    int m8;
    int mc;
    unsigned char _pad_10;
    unsigned char m11;
    unsigned char _pad_12[2];
    EFC_PCKT_POLYGON *m14;
    unsigned char _pad_18[3];
    unsigned char m1b;
    unsigned short m1c;
    unsigned short m1e;
    sceVu0FVECTOR m20;
    sceVu0FVECTOR m30;
    EFC19_FADE m40;
};

extern EFC19_PARAM DAT_00469b20[];

inline unsigned int pckt_move(unsigned char *pCnt, EFC_PCKT_POLYGON **ppPckt)
{
    EFC_PCKT_POLYGON *pPckt;

    if (--*pCnt == 0) {
        *ppPckt = (EFC_PCKT_POLYGON *)((unsigned int)*ppPckt + 4);
        pPckt = *ppPckt;
        if (pPckt->m2 == 0) {
            return 0;
        }
        if (pPckt->m3 & 0x10) {
            *ppPckt = (EFC_PCKT_POLYGON *)((unsigned char *)pPckt - (pPckt->m2 << 2));
            *pCnt = (*ppPckt)->m2;
        } else {
            *pCnt = pPckt->m2;
        }
    }
    return 1;
}

unsigned int efc1900_pckt_move(EFC_PCKT_HEAD *pHead)
{
    EFC19_FADE *pFade;
    EFC19_PARAM *pParam;

    pFade = &pHead->m40;
    pParam = &DAT_00469b20[pHead->mc];
    pHead->m1c += pParam->mScroll_u;
    pHead->m1e += pParam->mScroll_v;
    sceVu0AddVector(pHead->m20, pHead->m20, pHead->m30);
    pHead->m30[1] += pParam->mRise;
    switch (pFade->mRno) {
    case 0:
        pFade->mAlpha += pFade->mSpd;
        pHead->m1b = pFade->mAlpha >> 24;
        if (--pHead->m8 == 0) {
            pHead->m8 = pParam->mFade_in;
            pHead->m1b = pHead->m7;
            pFade->mRno = 1;
        }
        break;
    case 1:
        if (--pHead->m8 == 0) {
            pFade->mSpd = (int)(pHead->m7 << 24) / (int)pParam->mFade_out;
            pFade->mAlpha = pHead->m1b << 24;
            pFade->mRno = 2;
        }
        break;
    case 2:
        if (pFade->mAlpha <= pFade->mSpd) {
            pHead->m1b = 0;
            return 0;
        }
        pFade->mAlpha -= pFade->mSpd;
        pHead->m1b = pFade->mAlpha >> 24;
        break;
    default:
        return 0;
    }
    if (!pckt_move((unsigned char *)((unsigned int)pHead + 0x11), (EFC_PCKT_POLYGON **)((unsigned int)pHead + 0x14))) {
        return 0;
    }
    return 1;
}

#endif
