// Recovered from c_efc00.cpp: efc0000_particle at 0x1902a0, 1452 bytes.
// efc0000_particle

#ifndef RECOVERED_EFC0000_PARTICLE_CPP
#define RECOVERED_EFC0000_PARTICLE_CPP

// Recovered from efc00.cpp: classEFC00_PARTICLE::efc0000_particle at
// 0x1902a0, 1452 bytes. A particle burst. The first frame allocates the
// packets (particles per frame times frames). While frames remain, each
// frame emits its particles: a random pattern, a direction spread randomly
// around the effect's direction, a random speed, the wind when enabled, and
// a start position (optionally spread along the direction). Event effects
// draw from their own random seed. Then the particles are moved by the line
// or particle mover of the burst's type; the effect ends once nothing is
// left to move.

#include "include/vu0.h"

class classEFC_PCKT_SYS;
class classEFFECT;

struct EFC_PCKT_SYS_HEAD {
    unsigned char _pad_0;
    unsigned char pos_num;         // +0x01
};

struct EFC_PCKT_PARTICLE {
    unsigned char _pad_0[6];
    unsigned char a;               // +0x06
    unsigned char pat;             // +0x07
    unsigned char _pad_8[8];
    sceVu0FVECTOR spd;             // +0x10
    sceVu0FVECTOR pos[1];          // +0x20
};

class classEFC00_PARTICLE {
public:
    unsigned char _pad_0[4];
    unsigned int mFlag;            // +0x04
    unsigned char _pad_8[8];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x23 - 0x12];
    unsigned char mA;              // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[0x48 - 0x3c];
    short mDir[3];                 // +0x48
    unsigned char _pad_4e[2];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x80 - 0x60];
    sceVu0FVECTOR mAdd;            // +0x80
    unsigned char mNum;            // +0x90
    unsigned char mType;           // +0x91
    unsigned char mTime;           // +0x92
    unsigned char mPat;            // +0x93
    unsigned short mSpread_x;      // +0x94
    unsigned short mSpread_y;      // +0x96
    float mSpeed;                  // +0x98
    float mRange;                  // +0x9c
    unsigned char mWind_flag;      // +0xa0
    unsigned char mRange_flag;     // +0xa1
    void efc0000_particle(void);
};

// Table of 64 random fractions in [0, 1).
extern float DAT_004272f0[64];
// Wind: the particles' and the effect's.
extern sceVu0FVECTOR DAT_004e74d0;
extern sceVu0FVECTOR DAT_004e74e0;

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_PARTICLE * call(classEFC_PCKT_SYS *);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);
extern "C" unsigned int move_particle(classEFC_PCKT_SYS *, float *);
extern "C" unsigned int move_line2(classEFC_PCKT_SYS *, float *);
extern "C" unsigned int move_line4(classEFC_PCKT_SYS *, float *);
extern "C" unsigned int move_line8(classEFC_PCKT_SYS *, float *);

// Pseudo-random seeds: the shared one and the one of the event effects.
extern unsigned int DAT_004ec270;
extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define RAND_STEP_EVENT() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR_V(n)  ((float *)(0x70000000 + (n) * 16))
#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_ANGLE ((short *)0x70000280)

void classEFC00_PARTICLE::efc0000_particle(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_PARTICLE * pPckt;
    unsigned int rand_flag;
    unsigned int rand_dx;
    unsigned int rand_dy;
    unsigned int pckt_ctr;
    unsigned int pos_ctr;
    float speed;
    float * pFrnd = DAT_004272f0;

    if (mRno0 == 0) {
        if (!packet_malloc((classEFFECT *)this, mType, mNum * mTime, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mStatus |= 1;
        if (mWind_flag) {
            Vu0AddVector(mAdd, mAdd, DAT_004e74e0);
        }
        mRno0 = 1;
    }
    pSys = mpSys;
    if (mTime) {
        if (mFlag & 2) {
            rand_flag = 1;
        } else {
            rand_flag = 0;
        }
        rand_dx = (int)((mSpread_x & 0xfff) + 1) >> 1;
        rand_dy = (int)((mSpread_y & 0xfff) + 1) >> 1;
        SPR_ANGLE[2] = mDir[2];
        SPR_V(0)[0] = SPR_V(0)[1] = SPR_V(0)[3] = 0.0f;
        SPR_V(0)[2] = 1.0f;
        pckt_ctr = mNum;
        do {
            if ((pPckt = call(pSys))) {
                pPckt->a = mA;
                if (!rand_flag) {
                    pPckt->pat = mPat + (RAND_STEP() & 3);
                    SPR_ANGLE[0] = (mDir[0] + (short)((mSpread_x & (RAND_STEP() >> 3)) - rand_dx)) & 0xfff;
                    SPR_ANGLE[1] = (mDir[1] + (short)((mSpread_y & (RAND_STEP() >> 9)) - rand_dy)) & 0xfff;
                    speed = mSpeed * (1.0f + 0.5f * pFrnd[(RAND_STEP() >> 12) & 0x3f]);
                } else {
                    pPckt->pat = mPat + (RAND_STEP_EVENT() & 3);
                    SPR_ANGLE[0] = (mDir[0] + (short)((mSpread_x & (RAND_STEP_EVENT() >> 3)) - rand_dx)) & 0xfff;
                    SPR_ANGLE[1] = (mDir[1] + (short)((mSpread_y & (RAND_STEP_EVENT() >> 9)) - rand_dy)) & 0xfff;
                    speed = mSpeed * (1.0f + 0.5f * pFrnd[(RAND_STEP_EVENT() >> 12) & 0x3f]);
                }
                Vu0_make_matrix_YXZ(SPR_ROT, SPR_ANGLE);
                sceVu0ApplyMatrix(SPR_V(1), SPR_ROT, SPR_V(0));
                sceVu0ScaleVector(pPckt->spd, SPR_V(1), speed);
                if (mWind_flag) {
                    Vu0AddVector(pPckt->spd, pPckt->spd, DAT_004e74d0);
                }
                if (!mRange_flag) {
                    Vu0CopyVectorMove(pPckt->pos[0], mPos);
                } else {
                    sceVu0ScaleVector(SPR_V(2), SPR_V(1), mRange);
                    Vu0AddVector(pPckt->pos[0], mPos, SPR_V(2));
                }
                for (pos_ctr = ((EFC_PCKT_SYS_HEAD *)pSys)->pos_num - 1; pos_ctr; pos_ctr--) {
                    Vu0CopyVectorMove(pPckt->pos[pos_ctr], pPckt->pos[0]);
                }
            }
        } while (--pckt_ctr);
        mTime--;
    }
    switch (mType) {
    case 0:
        pckt_ctr = move_particle(pSys, mAdd);
        break;
    case 1:
        pckt_ctr = move_line2(pSys, mAdd);
        break;
    case 2:
        pckt_ctr = move_line4(pSys, mAdd);
        break;
    default:
        pckt_ctr = move_line8(pSys, mAdd);
        break;
    }
    if (!pckt_ctr && !mTime) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
