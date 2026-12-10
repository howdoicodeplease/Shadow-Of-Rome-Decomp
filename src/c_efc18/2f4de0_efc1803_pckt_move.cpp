// Recovered from c_efc18.cpp: efc1803_pckt_move at 0x2f4de0, 320 bytes.

// Recovered from c_efc18.cpp: efc1803_pckt_move at 0x2f4de0, 320 bytes.
// Neck-cut blood polygon packet: spins by four times the frame step, moves
// by four times its velocity, falls by 0.32 per frame, fades its alpha out
// (ending at zero), and steps its animation table, looping on a flagged
// entry. Returns 0 when the packet is finished.

#ifndef RECOVERED_EFC1803_PCKT_MOVE_CPP
#define RECOVERED_EFC1803_PCKT_MOVE_CPP

#include "include/vu0.h"

struct EFC_PCKT_HEAD;

struct NECK_CUT_TYPE {
    unsigned char mU;
    unsigned char mV;
    unsigned char mTime;        // +0x2
    unsigned char mFlag;        // +0x3
};

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[8];
    unsigned int mAlpha;        // +0x8
    unsigned char _pad_c[5];
    unsigned char mTimer;       // +0x11
    unsigned char _pad_12[2];
    NECK_CUT_TYPE *mpTbl;       // +0x14
    unsigned char _pad_18[3];
    unsigned char mAlpha8;      // +0x1b
    unsigned short mRot;        // +0x1c
    unsigned char _pad_1e[2];
    sceVu0FVECTOR mPos;         // +0x20
    sceVu0FVECTOR mSpd;         // +0x30
};

struct SPR_SYSTEM {
    unsigned char _pad_0[0x18];
    unsigned short mFrame_step; // +0x18
};

static inline int efc1803_anim(EFC_PCKT_POLYGON *pPckt)
{
    NECK_CUT_TYPE *pTbl;

    if (--pPckt->mTimer == 0) {
        pPckt->mpTbl++;
        pTbl = pPckt->mpTbl;
        if (pTbl->mTime == 0) {
            return 0;
        }
        if (pTbl->mFlag & 0x10) {
            pPckt->mpTbl = pTbl - pTbl->mTime;
            pPckt->mTimer = pPckt->mpTbl->mTime;
        } else {
            pPckt->mTimer = pTbl->mTime;
        }
    }
    return 1;
}

unsigned int efc1803_pckt_move(EFC_PCKT_HEAD *pHead)
{
    EFC_PCKT_POLYGON *pPckt = (EFC_PCKT_POLYGON *)pHead;
    sceVu0FVECTOR spd;

    pPckt->mRot += (unsigned short)((*(SPR_SYSTEM **)0x700002e4)->mFrame_step << 2);
    sceVu0ScaleVector(spd, pPckt->mSpd, 4.0f);
    Vu0AddVector(pPckt->mPos, pPckt->mPos, spd);
    pPckt->mSpd[1] += -0.32f;
    if (pPckt->mAlpha <= 1024) {
        return 0;
    }
    pPckt->mAlpha -= 1024;
    pPckt->mAlpha8 = pPckt->mAlpha >> 8;
    if (!efc1803_anim(pPckt)) {
        return 0;
    }
    return 1;
}

#endif
