// Recovered from c_efc20.cpp: efc2000_pckt_move at 0x38cd40, 460 bytes.

#ifndef RECOVERED_EFC2000_PCKT_MOVE_CPP
#define RECOVERED_EFC2000_PCKT_MOVE_CPP

// Recovered from c_efc20.cpp: efc2000_pckt_move at 0x38cd40, 460 bytes.
// Polygon packet for effect 2000: moves by its velocity and accelerates.
// In mode 0 it counts down, then reverses its acceleration and enters mode
// 1; in mode 1 it counts down, spawns a follow-up packet and returns to mode
// 0. It spins by its rotation step, fades its alpha after a wait (finishing
// when the alpha runs out) and steps its animation table. Returns 0 when the
// packet is finished.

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

extern "C" void efc2000_add_set(EFC_PCKT_POLYGON_EX *);

static inline int efc2000_anim(EFC_PCKT_POLYGON_EX *pPckt)
{
    EFC_ANIM_TYPE *pTbl;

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

unsigned int efc2000_pckt_move(EFC_PCKT_HEAD *pHead)
{
    EFC_PCKT_POLYGON_EX *pPckt = (EFC_PCKT_POLYGON_EX *)pHead;
    EFC2000_PCKT_FREE *pFree = (EFC2000_PCKT_FREE *)pPckt->mFree;

    Vu0AddVector(pPckt->mPos, pPckt->mSpd, pPckt->mPos);
    Vu0AddVector(pPckt->mSpd, pPckt->mAcc, pPckt->mSpd);
    switch (pFree->mMode) {
    case 0:
        if (--pFree->mTimer0 == 0) {
            pFree->mMode = 1;
            pPckt->mAcc[0] = -pPckt->mAcc[0];
            pPckt->mAcc[1] = -pPckt->mAcc[1];
            pPckt->mAcc[2] = -pPckt->mAcc[2];
        }
        break;
    case 1:
        if (--pFree->mTimer1 == 0) {
            efc2000_add_set(pPckt);
            pFree->mMode = 0;
        }
        break;
    }
    pPckt->mRot += pFree->mRot_add;
    if (pFree->mWait) {
        pFree->mWait--;
    } else {
        if (pPckt->mAlpha8 < 9) {
            return 0;
        }
        pPckt->mAlpha8 -= 8;
    }
    if (!efc2000_anim(pPckt)) {
        return 0;
    }
    return 1;
}

#endif
