// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

// Unit state: the retail c_efc13.cpp unit had compiled a function with two-operand
// double arithmetic before this one.  From then on CodeWarrior keeps a0/a1
// away from ordinary temporaries in every later function of the unit that
// uses the double helpers.  This stand-in puts the compiler in the same
// state; it is never called and is not part of the compared code.
double zz_unit_double_state(double a, double b)
{
    return a * b;
}

// efc1300_pckt_move at 0x2a6fd0, 848 bytes.

#ifndef RECOVERED_EFC1300_PCKT_MOVE_CPP
#define RECOVERED_EFC1300_PCKT_MOVE_CPP

#include "include/vu0.h"

struct EFC_PCKT_HEAD {
    unsigned char _pad[0x40];
};

struct EFC_PCKT_PARTICLE {
    unsigned char _pad_0[6];
    unsigned char mAlpha; // +0x6
    unsigned char _pad_7[9];
    sceVu0FVECTOR mSpd; // +0x10
    sceVu0FVECTOR mPos; // +0x20
    sceVu0FVECTOR mPos_old; // +0x30
};

class classADJ_SCR_MAN;

extern int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float (*)[4], float (*)[4]);
extern classADJ_SCR_MAN DAT_004c8ad0;
extern float DAT_004d39b0[4][4];
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
static inline unsigned int rand_get(void)
{
    return RAND_STEP();
}
#define RAND_F(sh) ((float)((rand_get() >> (sh)) & 0xffff) * 1.525879e-05)
#define SPR       ((float *)0x70000000)
#define SPR_FLAG  (*(int *)0x700002e0)

unsigned int efc1300_pckt_move(EFC_PCKT_HEAD *pHead)
{
    EFC_PCKT_PARTICLE *pPckt;
    float w;
    float h;
    float rate;
    sceVu0FMATRIX invMat;

    rate = 0.1f + 0.9f * RAND_F(0);
    pPckt = (EFC_PCKT_PARTICLE *)pHead;
    SPR[2] = 100.0f + 1000.0f * rate;
    rate += 1.0f;
    w = 400.0f * ((float)RAND_F(6) - 0.5f);
    SPR[0] = w * rate;
    h = 300.0f * ((float)RAND_F(12) - 0.5f);
    SPR[1] = h * rate;
    SPR[3] = 1.0f;
    sceVu0InversMatrix(invMat, DAT_004d39b0);
    sceVu0ApplyMatrix(pPckt->mPos, invMat, SPR);
    sceVu0AddVector(pPckt->mPos_old, pPckt->mPos, pPckt->mSpd);
    if (SPR_FLAG & 1) {
        pPckt->mAlpha = 127;
        ((int *)SPR)[0] = 0;
        SPR[1] = 6000.0f;
        ((int *)SPR)[2] = 0;
        ((int *)SPR)[3] = 0;
        sceVu0AddVector(SPR, pPckt->mPos, SPR);
        if (Adj_scr_floor_height_check(&DAT_004c8ad0, SPR, (float (*)[4])0x70000010, (float (*)[4])0x70000020)) {
            if (!(SPR[5] < pPckt->mPos[1])) {
                pPckt->mAlpha = 0;
            }
        }
    }
    return 1;
}

#endif
