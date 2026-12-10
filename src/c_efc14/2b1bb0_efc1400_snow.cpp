// Recovered from c_efc14.cpp: efc1400_snow at 0x2b1bb0, 1152 bytes.
// efc1400_snow

#ifndef RECOVERED_EFC1400_SNOW_CPP
#define RECOVERED_EFC1400_SNOW_CPP

// classEFC14::efc1400_snow at 0x2b1bb0, 1152 bytes (c_efc14.cpp). Snowfall
// around the camera. The first frame allocates the flakes and waits two
// frames; then every flake gets the effect's colour, a random spin and the
// snow pattern, and is dropped at a random point of the box in front of the
// camera (in view space, turned to world space). From then on it publishes
// the ending flag for the mover and moves the flakes, ending once no flake is
// left or the effect is told to stop.

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[7];
    unsigned char m7;              // +0x07
    unsigned char _pad_8[8];
    unsigned char mFlag;           // +0x10
    unsigned char mWait;           // +0x11
    unsigned char mType;           // +0x12
    unsigned char _pad_13;
    unsigned int * mpSeq;          // +0x14
    unsigned int mRgba;            // +0x18
    unsigned int mRot;             // +0x1c
    sceVu0FVECTOR mPos;            // +0x20
};

// Mersenne Twister state.
class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
};

class classEFC14 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;            // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[2];
    unsigned char mTimer;          // +0x2f
    unsigned char _pad_30[0x38 - 0x30];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[0x90 - 0x3c];
    int mEnd;                      // +0x90
    unsigned char mStop;           // +0x94
    void efc1400_snow(void);
};

extern classRANDOM DAT_00544840;
// World to view matrix.
extern float DAT_004d39b0[4][4];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" void next_table(classRANDOM *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc1400_pckt_move(void);

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

// Mersenne Twister draw as a float in [0, 1).
inline float rand_float(classRANDOM * pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return 2.3283064e-10f * y;
}

#define SPR       ((float *)0x70000000)
#define SPR_INV   ((float (*)[4])0x70000200)
#define SPR_FLAG  (*(int *)0x700002e0)

void classEFC14::efc1400_snow(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    float z;
    float x;
    float y;

    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 128, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
        mTimer = 2;
        break;
    case 1:
        if (mTimer) {
            mTimer--;
            break;
        }
        if (mStop) {
            mRno0 = 3;
            break;
        }
        pSys = mpSys;
        sceVu0InversMatrix(SPR_INV, DAT_004d39b0);
        while ((pPckt = call(pSys))) {
            pPckt->m7 = 0;
            pPckt->mType = 1;
            pPckt->mRgba = mRgba;
            pPckt->mRot = (RAND_STEP() & 0xfff0007) + 96;
            pPckt->mFlag = 1;
            pPckt->mpSeq = mpEfd + mpEfd[9];
            pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
            z = rand_float(&DAT_00544840);
            x = rand_float(&DAT_00544840) - 0.5f;
            y = rand_float(&DAT_00544840);
            SPR[2] = 750.0f * z;
            SPR[0] = 1150.0f * x;
            SPR[1] = 890.0f * (y - 0.5f);
            SPR[3] = 1.0f;
            sceVu0ApplyMatrix(pPckt->mPos, SPR_INV, SPR);
        }
        mRno0 = 2;
        break;
    default:
        pSys = mpSys;
        SPR_FLAG = mEnd;
        sceVu0InversMatrix(SPR_INV, DAT_004d39b0);
        if (!move(pSys, (void *)efc1400_pckt_move) || mStop) {
            mStatus |= 0x8000;
            return;
        }
        break;
    }
}

#endif
