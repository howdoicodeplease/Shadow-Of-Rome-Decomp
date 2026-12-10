// Recovered from c_efc14.cpp: efc1400_pckt_move at 0x2b1700, 1188 bytes.
// efc1400_pckt_move

#ifndef RECOVERED_EFC1400_PCKT_MOVE_CPP
#define RECOVERED_EFC1400_PCKT_MOVE_CPP

// efc1400_pckt_move at 0x2b1700, 1188 bytes (c_efc14.cpp). Mover of one
// snowflake: random sideways jitter now and then, a fall with a little
// flutter, then wraps its view-space position into the box around the camera
// and turns it back to world space. When the shower is ending it hides any
// flake that is below the floor under it. Always returns 1.

#include "include/vu0.h"

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[0x1b];
    unsigned char mAlpha;           // +0x1b
    unsigned short m1c;             // +0x1c
    unsigned short m1e;             // +0x1e
    sceVu0FVECTOR mPos;             // +0x20
};

class classADJ_SCR_MAN {
public:
    int floor_height_check(float *pos, float (*is_pos)[4], float (*is_norm)[4]);
};

extern classADJ_SCR_MAN DAT_004c8ad0;
// World to view matrix.
extern float DAT_004d39b0[4][4];

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR       ((float *)0x70000000)
#define SPR_INV   ((float (*)[4])0x70000200)
#define SPR_FLAG  (*(int *)0x700002e0)
#define SPR_WRAP  (*(int *)0x700002e4)

#define WRAP(v, size) \
    SPR_WRAP = (int)((1.0f / (size)) * (v)); \
    if (((v) -= (size) * (float)SPR_WRAP) < 0.0f) { \
        (v) += (size); \
    }

unsigned int efc1400_pckt_move(EFC_PCKT_HEAD * pHead)
{
    if ((RAND_STEP() & 3) == 0) {
        pHead->mPos[0] += (float)((RAND_STEP() >> 3) & 3) - 2.0f;
        pHead->mPos[2] += (float)((RAND_STEP() >> 9) & 3) - 2.0f;
    }
    pHead->mPos[1] += -3.5f + (float)((RAND_STEP() >> 6) & 1);
    sceVu0ApplyMatrix(SPR, DAT_004d39b0, pHead->mPos);
    SPR[2] -= 150.0f;
    WRAP(SPR[2], 750.0f)
    SPR[2] += 150.0f;
    SPR[0] += 575.0f;
    WRAP(SPR[0], 1150.0f)
    SPR[0] -= 575.0f;
    SPR[1] += 445.0f;
    WRAP(SPR[1], 890.0f)
    SPR[1] -= 445.0f;
    sceVu0ApplyMatrix(pHead->mPos, SPR_INV, SPR);
    pHead->m1e += 2;
    if (SPR_FLAG & 1) {
        pHead->mAlpha = 127;
        ((int *)SPR)[0] = 0;
        SPR[1] = 6000.0f;
        ((int *)SPR)[2] = 0;
        ((int *)SPR)[3] = 0;
        sceVu0AddVector(SPR, pHead->mPos, SPR);
        if (DAT_004c8ad0.floor_height_check(SPR, (float (*)[4])0x70000010, (float (*)[4])0x70000020)) {
            if (!(SPR[5] < pHead->mPos[1])) {
                pHead->mAlpha = 0;
            }
        }
    }
    return 1;
}

#endif
