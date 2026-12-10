// Recovered from c_effect_common.cpp: move_particle_alpha at 0x1ed020, 440 bytes.

// Recovered from c_effect_common.cpp: classEFC_PCKT_SYS::move_particle_alpha at 0x1ed020, 440 bytes.
// Like move_particle, but each particle runs an alpha envelope: fade in by
// mAdd up to mMax, hold for mTimer frames, then fade out by mSub. A particle
// whose fade-out finishes is closed; the rest move as in move_particle.
// Returns the number of particles still alive.

#ifndef RECOVERED_MOVE_PARTICLE_ALPHA_CPP
#define RECOVERED_MOVE_PARTICLE_ALPHA_CPP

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

struct EFC_PCKT_PARTICLE {
    EFC_PCKT_HEAD mHead;
    sceVu0FVECTOR mSpd;             // +0x10
    sceVu0FVECTOR mPos;             // +0x20
    sceVu0FVECTOR mOld_pos;         // +0x30
};

class classEFC_PCKT_SYS {
public:
    unsigned char _pad_0[8];
    short mTop;                     // +0x8
    unsigned char _pad_a[6];
    EFC_PCKT_PARTICLE mPckt[1];     // +0x10

    short close(EFC_PCKT_HEAD *);
    unsigned int move_particle_alpha(float *Add);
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

unsigned int classEFC_PCKT_SYS::move_particle_alpha(float *Add)
{
    EFC_PCKT_PARTICLE *pPckt_top = mPckt;
    EFC_PCKT_PARTICLE *pPckt;
    short pckt_no = mTop;
    unsigned int result = 0;

    while (pckt_no != -1) {
        pPckt = &pPckt_top[pckt_no];
        if (!pckt_alpha_step(&pPckt->mHead)) {
            pckt_no = close(&pPckt->mHead);
        } else {
            Vu0CopyVector(pPckt->mOld_pos, pPckt->mPos);
            Vu0AddVector(pPckt->mPos, pPckt->mPos, pPckt->mSpd);
            Vu0AddVector(pPckt->mSpd, pPckt->mSpd, Add);
            result++;
            pckt_no = pPckt->mHead.mNext;
        }
    }
    return result;
}

#endif
