// Recovered from c_effect_common.cpp: move_line2_alpha at 0x1ecd20, 476 bytes.

#ifndef RECOVERED_MOVE_LINE2_ALPHA_CPP
#define RECOVERED_MOVE_LINE2_ALPHA_CPP

// Recovered from c_effect_common.cpp: classEFC_PCKT_SYS::move_line2_alpha at 0x1ecd20, 476 bytes.
// Walks the live two-point line packets with an alpha envelope (fade in,
// hold, fade out). A packet that has faded out is closed; otherwise the
// trail shifts back one point, velocity is added to the head and the shared
// acceleration Add to the velocity. Returns the number of packets still alive.

#include "include/vu0.h"

struct EFC_PCKT_ALPHA {
    unsigned char mState;           // +0x0
    unsigned char _pad_1;
    unsigned char mMax;             // +0x2
    unsigned char mAdd;             // +0x3
    unsigned short mTimer;          // +0x4
    unsigned char _pad_6[2];
};

struct EFC_PCKT_HEAD {
    short mNo;
    short mNext;
    short mPrev;
    unsigned char mAlpha;           // +0x6
    unsigned char mSub;             // +0x7
    EFC_PCKT_ALPHA mWork;           // +0x8
};

struct EFC_PCKT_LINE2 {
    EFC_PCKT_HEAD mHead;
    sceVu0FVECTOR mSpd;             // +0x10
    sceVu0FVECTOR mPos[3];          // +0x20
};

class classEFC_PCKT_SYS {
public:
    unsigned char _pad_0[8];
    short mTop;                     // +0x8
    unsigned char _pad_a[6];
    EFC_PCKT_LINE2 mPckt[1];        // +0x10

    short close(EFC_PCKT_HEAD *);
    unsigned int move_line2_alpha(float *Add);
};

// One step of the alpha envelope. Returns 0 when the particle has faded out.
static inline int pckt_alpha_step(EFC_PCKT_HEAD *pHead)
{
    EFC_PCKT_ALPHA *pWork = &pHead->mWork;
    unsigned int alpha;

    switch (pWork->mState) {
    case 0:
        alpha = pHead->mAlpha + pWork->mAdd;
        if (alpha < pWork->mMax) {
            pHead->mAlpha = alpha;
            break;
        }
        pHead->mAlpha = pWork->mMax;
        pWork->mState = pWork->mTimer != 0 ? 1 : 2;
        break;
    case 1:
        if (--pWork->mTimer == 0) {
            pWork->mState = 2;
        }
        break;
    case 2:
        if (pHead->mAlpha <= pHead->mSub) {
            return 0;
        }
        pHead->mAlpha -= pHead->mSub;
        break;
    }
    return 1;
}

unsigned int classEFC_PCKT_SYS::move_line2_alpha(float *Add)
{
    EFC_PCKT_LINE2 *pPckt_top = mPckt;
    EFC_PCKT_LINE2 *pPckt;
    short pckt_no = mTop;
    unsigned int result = 0;

    while (pckt_no != -1) {
        pPckt = &pPckt_top[pckt_no];
        if (!pckt_alpha_step(&pPckt->mHead)) {
            pckt_no = close(&pPckt->mHead);
        } else {
            Vu0CopyVector(pPckt->mPos[2], pPckt->mPos[1]);
            Vu0CopyVectorMove(pPckt->mPos[1], pPckt->mPos[0]);
            Vu0AddVector(pPckt->mPos[0], pPckt->mPos[0], pPckt->mSpd);
            Vu0AddVector(pPckt->mSpd, pPckt->mSpd, Add);
            result++;
            pckt_no = pPckt->mHead.mNext;
        }
    }
    return result;
}

#endif
