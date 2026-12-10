// Recovered from c_hit.cpp: prepare at 0x1732c0, 120 bytes.
// first copy Vu0CopyVector, second Vu0CopyVectorMove (retail's move before lq)

#ifndef RECOVERED_PREPARE_CPP
#define RECOVERED_PREPARE_CPP

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char m0[3];
    unsigned char m3;
    unsigned char _pad_4[0x20 - 4];
    sceVu0FVECTOR m20;
    sceVu0FVECTOR m30;
    sceVu0FVECTOR m40;
    sceVu0FVECTOR m50;
    unsigned char _pad_60[0xc0 - 0x60];
};

class classHIT {
public:
    int num;
    HIT_WORK* work;
    void prepare();
};

void classHIT::prepare()
{
    HIT_WORK* pHit;
    int i;
    if (num == 0 || (pHit = work) == 0) {
        return;
    }
    for (i = 0; i < num; i++) {
        Vu0CopyVector(pHit->m40, pHit->m20);
        Vu0CopyVectorMove(pHit->m50, pHit->m30);
        pHit->m3 <<= 1;
        pHit++;
    }
}

#endif
