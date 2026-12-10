// Recovered from c_efc1b.cpp: efc1b03_move at 0x31e570, 1188 bytes.
// Fable C with vu0.h helper

// classEFC1B::efc1b03_move at 0x31e570, 1188 bytes.

#ifndef RECOVERED_EFC1B03_MOVE_CPP
#define RECOVERED_EFC1B03_MOVE_CPP

// Burst of 24 polygon packets: each gets one of two sequences at random, a
// random upward speed turned by a random yaw and pitch, and a random offset
// from the effect position scaled by the effect size.

#include "include/vu0.h"

struct EFC_PCKT_HEAD;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[7];
    unsigned char m7;              // +0x07
    unsigned int mLife;            // +0x08
    unsigned char _pad_c[4];
    unsigned char mFlag;           // +0x10
    unsigned char mWait;           // +0x11
    unsigned char mType;           // +0x12
    unsigned char _pad_13;
    unsigned int *mpSeq;           // +0x14
    unsigned int mRgba;            // +0x18
    unsigned int mRot;             // +0x1c
    sceVu0FVECTOR mPos;            // +0x20
    sceVu0FVECTOR mSpd;            // +0x30
};

class classEFC_PCKT_SYS {
public:
    EFC_PCKT_POLYGON *call();
    int move(void (*func)(EFC_PCKT_HEAD *));
};

class classEFC1B {
public:
    unsigned char _pad_0[0x10];
    unsigned short mFlag;          // +0x10
    unsigned char _pad_12[6];
    unsigned int *mpEfd;           // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;            // +0x20
    unsigned short mSize;          // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno;            // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS *mpPckt;     // +0x38
    unsigned char _pad_3c[0x50 - 0x3c];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned int packet_malloc(unsigned char kind, unsigned short num, unsigned int size);
    void efc1b03_move();
};

extern float DAT_004272f0[64];
extern unsigned int DAT_004ec270;
void Vu0_make_matrix_Y(float (*)[4], short);
void Vu0_make_matrix_X(float (*)[4], short);
void efc1b03_pckt_move(EFC_PCKT_HEAD *);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR       ((float *)0x70000000)
#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_ROT2  ((float (*)[4])0x70000240)
#define SPR_SCALE (*(float *)0x700002e0)

void classEFC1B::efc1b03_move()
{
    classEFC_PCKT_SYS *pSys;
    EFC_PCKT_POLYGON *pPckt;
    int i;

    switch (mRno) {
    case 0:
        if (packet_malloc(4, 24, 0) == 0) {
            mFlag |= 0x8000;
            return;
        }
        mRno = 1;
    case 1:
        pSys = mpPckt;
        for (i = 0; i < 24; i++) {
            if ((pPckt = pSys->call()) == 0) continue;
            pPckt->m7 = 5;
            pPckt->mType = 1;
            pPckt->mRgba = mRgba;
            pPckt->mRot = mSize + (RAND_STEP() & 0xfff0000);
            pPckt->mFlag = 1;
            pPckt->mLife = (unsigned int)(0.05f * Vu0IntToFloat(mSize));
            if (pPckt->mLife == 0) {
                pPckt->mLife = 1;
            }
            pPckt->mpSeq = mpEfd + mpEfd[(RAND_STEP() & 1) + 3];
            pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
            SPR[1] = 3.0f + 0.3f * DAT_004272f0[RAND_STEP() & 0x3f];
            ((int *)SPR)[3] = 0;
            ((int *)SPR)[2] = 0;
            ((int *)SPR)[0] = 0;
            Vu0_make_matrix_Y(SPR_ROT, RAND_STEP() & 0xfff);
            Vu0_make_matrix_X(SPR_ROT2, ((RAND_STEP() >> 12) & 0x7ff) - 1024);
            sceVu0MulMatrix(SPR_ROT, SPR_ROT, SPR_ROT2);
            sceVu0ApplyMatrix(pPckt->mSpd, SPR_ROT, SPR);
            SPR_SCALE = Vu0IntToFloat(mSize >> 2);
            SPR[0] = SPR_SCALE * DAT_004272f0[RAND_STEP() & 0x3f];
            SPR[1] = SPR_SCALE * DAT_004272f0[RAND_STEP() & 0x3f];
            SPR[2] = SPR_SCALE * DAT_004272f0[RAND_STEP() & 0x3f];
            SPR[3] = 0.0f;
            sceVu0AddVector(pPckt->mPos, mPos, SPR);
        }
        mRno = 2;
    case 2:
        break;
    }
    pSys = mpPckt;
    if (pSys->move(efc1b03_pckt_move) == 0) {
        mFlag |= 0x8000;
        return;
    }
}

#endif
