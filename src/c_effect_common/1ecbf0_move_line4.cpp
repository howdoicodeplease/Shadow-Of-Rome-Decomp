// Recovered from c_effect_common.cpp: move_line4 at 0x1ecbf0, 304 bytes.

// Recovered from c_effect_common.cpp: classEFC_PCKT_SYS::move_line4 at 0x1ecbf0, 304 bytes.
// Walks the live 4-point line packets: one whose life is used up is
// closed; otherwise its life is reduced, the trail shifts back one point,
// velocity is added to the head and the shared acceleration Add to the
// velocity. Returns the number of packets still alive.

#ifndef RECOVERED_MOVE_LINE4_CPP
#define RECOVERED_MOVE_LINE4_CPP

#include "include/vu0.h"

struct EFC_PCKT_HEAD {
    short mNo;
    short mNext;
    short mPrev;
    unsigned char mLife;
    unsigned char mLife_sub;
    unsigned char pad8[8];
};

struct EFC_PCKT_LINE4 {
    EFC_PCKT_HEAD mHead;
    sceVu0FVECTOR mSpd;         // +0x10
    sceVu0FVECTOR mPos[5];      // +0x20
};

class classEFC_PCKT_SYS {
public:
    unsigned char _pad_0[8];
    short mTop;                         // +0x8
    unsigned char _pad_a[6];
    EFC_PCKT_LINE4 mPckt[1];            // +0x10

    short close(EFC_PCKT_HEAD *);
    unsigned int move_line4(float *Add);
};

unsigned int classEFC_PCKT_SYS::move_line4(float *Add)
{
    EFC_PCKT_LINE4 *pPckt_top = mPckt;
    EFC_PCKT_LINE4 *pPckt;
    short pckt_no = mTop;
    short ctr;
    unsigned int result = 0;

    while (pckt_no != -1) {
        pPckt = &pPckt_top[pckt_no];
        if (pPckt->mHead.mLife <= pPckt->mHead.mLife_sub) {
            pckt_no = close(&pPckt->mHead);
        } else {
            pPckt->mHead.mLife -= pPckt->mHead.mLife_sub;
            ctr = 4;
            do {
                Vu0CopyVector(pPckt->mPos[ctr], pPckt->mPos[ctr - 1]);
                ctr--;
            } while (ctr);
            Vu0AddVector(pPckt->mPos[0], pPckt->mPos[0], pPckt->mSpd);
            Vu0AddVector(pPckt->mSpd, pPckt->mSpd, Add);
            result++;
            pckt_no = pPckt->mHead.mNext;
        }
    }
    return result;
}

#endif
