// Recovered from c_effect_common.cpp: move_particle at 0x1ed1e0, 248 bytes.

// Recovered from c_effect_common.cpp: classEFC_PCKT_SYS::move_particle at 0x1ed1e0, 248 bytes.
// Walks the live particle list: a particle whose life is used up is closed;
// otherwise its life is reduced, the old position saved, velocity added to
// position and the shared acceleration Add to velocity. Returns the number
// of particles still alive.

#ifndef RECOVERED_MOVE_PARTICLE_CPP
#define RECOVERED_MOVE_PARTICLE_CPP

#include "include/vu0.h"

struct EFC_PCKT_HEAD {
    short mNo;
    short mNext;
    short mPrev;
    unsigned char mLife;
    unsigned char mLife_sub;
    unsigned char pad8[8];
};

struct EFC_PCKT_PARTICLE {
    EFC_PCKT_HEAD mHead;
    sceVu0FVECTOR mSpd;         // +0x10
    sceVu0FVECTOR mPos;         // +0x20
    sceVu0FVECTOR mOld_pos;     // +0x30
};

class classEFC_PCKT_SYS {
public:
    unsigned char _pad_0[8];
    short mTop;                         // +0x8
    unsigned char _pad_a[6];
    EFC_PCKT_PARTICLE mPckt[1];         // +0x10

    short close(EFC_PCKT_HEAD *);
    unsigned int move_particle(float *Add);
};

unsigned int classEFC_PCKT_SYS::move_particle(float *Add)
{
    EFC_PCKT_PARTICLE *pPckt_top = mPckt;
    EFC_PCKT_PARTICLE *pPckt;
    short no = mTop;
    unsigned int num = 0;

    while (no != -1) {
        pPckt = &pPckt_top[no];
        if (pPckt->mHead.mLife <= pPckt->mHead.mLife_sub) {
            no = close(&pPckt->mHead);
        } else {
            pPckt->mHead.mLife -= pPckt->mHead.mLife_sub;
            Vu0CopyVector(pPckt->mOld_pos, pPckt->mPos);
            Vu0AddVector(pPckt->mPos, pPckt->mPos, pPckt->mSpd);
            Vu0AddVector(pPckt->mSpd, pPckt->mSpd, Add);
            num++;
            no = pPckt->mHead.mNext;
        }
    }
    return num;
}

#endif
