// Unit state: the retail c_efc13.cpp unit had compiled a function with two-operand
// double arithmetic before this one.  From then on CodeWarrior keeps a0/a1
// away from ordinary temporaries in every later function of the unit that
// uses the double helpers.  This stand-in puts the compiler in the same
// state; it is never called and is not part of the compared code.
double zz_unit_double_state(double a, double b)
{
    return a * b;
}

// Recovered from c_efc13.cpp: efc1301_pckt_move at 0x2a6a10, 1060 bytes.
// Rain splash particle: halves its timer between moves; every second frame
// it picks a random point in front of the camera, drops it onto the floor
// and keeps it when the floor hit is within 2000 units of the camera.

#ifndef RECOVERED_EFC1301_PCKT_MOVE_CPP
#define RECOVERED_EFC1301_PCKT_MOVE_CPP

#include "include/vu0.h"

struct EFC_PCKT_HEAD {
    unsigned char _pad[0x40];
};

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[8];
    int mWait;                      // +0x08
    unsigned char _pad_c[0x1c - 0xc];
    int mTimer;                     // +0x1c
    sceVu0FVECTOR mPos;             // +0x20
};

struct CAMERA_POS {
    float mPos[4];
};

class classADJ_SCR_MAN;

extern int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float (*)[4], float (*)[4]);
extern classADJ_SCR_MAN DAT_004c8ad0;
extern float DAT_004d39b0[4][4];
extern unsigned int DAT_004ec270;
extern CAMERA_POS Camera;
extern "C" float sqrtf(float);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
static inline unsigned int rand_get(void)
{
    return RAND_STEP();
}
#define RAND_F(sh) ((float)((rand_get() >> (sh)) & 0xffff) * 1.525879e-05)
#define SPR       ((float *)0x70000000)

unsigned int efc1301_pckt_move(EFC_PCKT_HEAD *pHead)
{
    EFC_PCKT_POLYGON *pPckt;
    float w;
    float h;
    float rate;
    sceVu0FMATRIX invMat;

    pPckt = (EFC_PCKT_POLYGON *)pHead;
    if (--pPckt->mWait != 0) {
        *(unsigned short *)&pPckt->mTimer >>= 1;
        return 1;
    }
    pPckt->mWait = 2;
    pPckt->mTimer = (RAND_STEP() & 0x0fff000f) + 64;
    rate = 0.1f + 0.9f * RAND_F(0);
    SPR[2] = 100.0f + 2000.0f * rate;
    rate += 1.0f;
    w = 400.0f * ((float)RAND_F(6) - 0.5f);
    SPR[0] = w * rate;
    h = 300.0f * ((float)RAND_F(12) - 0.5f);
    SPR[1] = h * rate;
    SPR[3] = 1.0f;
    sceVu0InversMatrix(invMat, DAT_004d39b0);
    sceVu0ApplyMatrix(SPR, invMat, SPR);
    SPR[1] += 6000.0f;
    if (!Adj_scr_floor_height_check(&DAT_004c8ad0, SPR, (float (*)[4])0x70000010, (float (*)[4])0x70000020)) {
        pPckt->mTimer = 0;
        pPckt->mWait = 1;
    } else {
        float dx = Camera.mPos[0] - SPR[4];
        float dy;
        float dz;
        dx *= dx;
        dy = Camera.mPos[1] - SPR[5];
        dy *= dy;
        dz = Camera.mPos[2] - SPR[6];
        if (!(sqrtf(dx + dy + dz * dz) <= 2000.0f)) {
            pPckt->mTimer = 0;
            pPckt->mWait = 1;
        } else {
            sceVu0CopyVector(pPckt->mPos, SPR + 4);
            pPckt->mPos[1] += 10.0f;
        }
    }
    return 1;
}

#endif
