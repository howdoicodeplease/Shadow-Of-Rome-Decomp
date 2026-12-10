// Recovered from c_efc15.cpp: efc1500_flower_shower at 0x2e6b20, 1084 bytes.
// efc1500_flower_shower

#ifndef RECOVERED_EFC1500_FLOWER_SHOWER_CPP
#define RECOVERED_EFC1500_FLOWER_SHOWER_CPP

// Recovered from efc15.cpp: classEFC15::efc1500_flower_shower at 0x2e6b20,
// 1084 bytes. A shower of falling petals. The first frame allocates the
// packets. The next fills every packet: the effect's colour, a random
// rotation, the petal pattern, the effect's position and a fall velocity
// (the effect's direction, scaled by its speed, with a random spread), and a
// small sideways sway turned to face the direction of travel. Then it waits
// out its timer, publishing the time left for the packet mover, and ends
// when no petal is left.

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[7];
    unsigned char m7;              // +0x07
    float mSway_x;                 // +0x08
    float mSway_z;                 // +0x0c
    unsigned char mFlag;           // +0x10
    unsigned char mWait;           // +0x11
    unsigned char mType;           // +0x12
    unsigned char _pad_13;
    unsigned int * mpSeq;          // +0x14
    unsigned int mRgba;            // +0x18
    unsigned int mRot;             // +0x1c
    sceVu0FVECTOR mPos;            // +0x20
    sceVu0FVECTOR mSpd;            // +0x30
};

class classEFC15 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;            // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[0x48 - 0x3c];
    short mDir[3];                 // +0x48
    unsigned char _pad_4e[2];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x90 - 0x60];
    float mSpd;                    // +0x90
    int mTimer;                    // +0x94
    unsigned short mNum;           // +0x98
    void efc1500_flower_shower(void);
};

// Table of 64 random fractions in [0, 1).
extern float DAT_004272f0[64];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);
extern "C" float FUN_0011f840(float, float);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1500_pckt_move(void);

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR       ((float *)0x70000000)
#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_ANGLE ((short *)0x70000280)
#define SPR_TIMER (*(int *)0x700002e0)

void classEFC15::efc1500_flower_shower(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;

    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, mNum, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
    case 1:
        SPR_ANGLE[0] = mDir[0];
        SPR_ANGLE[1] = mDir[1];
        SPR_ANGLE[2] = mDir[2];
        SPR_ANGLE[3] = 0;
        Vu0_make_matrix_YXZ(SPR_ROT, SPR_ANGLE);
        SPR[2] = mSpd;
        ((int *)SPR)[3] = 0;
        ((int *)SPR)[1] = 0;
        ((int *)SPR)[0] = 0;
        sceVu0ApplyMatrix(SPR, SPR_ROT, SPR);
        ((int *)SPR)[3] = 0;
        pSys = mpSys;
        while ((pPckt = call(pSys))) {
            pPckt->m7 = 1;
            pPckt->mType = 1;
            pPckt->mRgba = mRgba;
            pPckt->mRot = (RAND_STEP() & 0xfff0007) + 16;
            pPckt->mFlag = 1;
            pPckt->mpSeq = mpEfd + mpEfd[12];
            pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
            sceVu0CopyVector(pPckt->mPos, mPos);
            Vu0CopyVectorMove(pPckt->mSpd, SPR);
            pPckt->mSpd[0] += 0.6f * mSpd * (DAT_004272f0[RAND_STEP() & 0x3f] - 0.5f);
            pPckt->mSpd[1] += 0.4f * mSpd * (DAT_004272f0[(RAND_STEP() >> 9) & 0x3f] - 0.5f);
            pPckt->mSpd[2] += 0.4f * mSpd * (DAT_004272f0[RAND_STEP() & 0x3f] - 0.5f);
            SPR_ANGLE[0] = FUN_0011f840(pPckt->mSpd[0], pPckt->mSpd[2]) * 651.8986206054688f;
            Vu0_make_matrix_Y(SPR_ROT, SPR_ANGLE[0]);
            SPR[6] = 0.06f;
            ((int *)SPR)[5] = 0;
            ((int *)SPR)[4] = 0;
            ((int *)SPR)[7] = 0;
            sceVu0ApplyMatrix(SPR + 4, SPR_ROT, SPR + 4);
            pPckt->mSway_x = SPR[4];
            pPckt->mSway_z = SPR[6];
        }
        mRno0 = 2;
        break;
    case 2:
        if (mTimer) {
            mTimer--;
        }
        break;
    case 3:
        break;
    }
    pSys = mpSys;
    SPR_TIMER = mTimer;
    if (!move(pSys, (void *)efc1500_pckt_move)) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
