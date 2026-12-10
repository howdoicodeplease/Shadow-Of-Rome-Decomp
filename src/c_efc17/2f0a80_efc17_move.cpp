// Recovered from c_efc17.cpp: efc17_move at 0x2f0a80, 1040 bytes.
// efc17_move

#ifndef RECOVERED_EFC17_MOVE_CPP
#define RECOVERED_EFC17_MOVE_CPP

// Recovered from efc17.cpp: classEFC17::efc17_move at 0x2f0a80, 1040
// bytes. An effect around an enemy (em58) made of nine parts. It ends when
// the enemy is hidden or dying. The first frame allocates nine packets.
// Every 48 frames it re-emits all nine from the parameter table: pattern,
// colour and alpha, a random rotation and turn within each part's range,
// the enemy's position, whether the part fades (and its time), and two
// signed offsets, each with an optional random spread. The packet mover
// reads the effect through the scratchpad.

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;

struct EFC17_PCKT_PARAM {
    unsigned char pat;             // +0x00
    unsigned char _pad_1;
    unsigned char rot_bits;        // +0x02
    unsigned char turn_bits;       // +0x03
    unsigned short rot;            // +0x04
    unsigned short ofs_x;          // +0x06
    unsigned short turn;           // +0x08
    unsigned short ofs_y;          // +0x0a
    unsigned short no_fade;        // +0x0c
    unsigned short fade_time;      // +0x0e
    unsigned char _pad_10[4];
    unsigned int rgba;             // +0x14
    unsigned char _pad_18[8];
};

struct EFC17_PCKT_FREE {
    unsigned char no;              // +0x00
    unsigned char fade;            // +0x01
    unsigned short time;           // +0x02
    short ofs_x;                   // +0x04
    short ofs_y;                   // +0x06
};

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[6];
    unsigned char mA;              // +0x06
    unsigned char _pad_7;
    EFC17_PCKT_FREE mFree;         // +0x08
    unsigned char mFlag;           // +0x10
    unsigned char mWait;           // +0x11
    unsigned char _pad_12[2];
    unsigned int * mpSeq;          // +0x14
    unsigned char mRgba[4];        // +0x18
    unsigned short mRot;           // +0x1c
    unsigned short mTurn;          // +0x1e
    sceVu0FVECTOR mPos;            // +0x20
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;            // +0x90
};

class classEFC17 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[0x28 - 0x1c];
    short mZ_ofs;                  // +0x28
    unsigned char _pad_2a[2];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[0x90 - 0x44];
    short mTimer;                  // +0x90
    void efc17_move(void);
};

extern EFC17_PCKT_PARAM DAT_004660f0[9];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" void efc_em58_pckt_move(void);

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR_EFC (*(classEFC17 **)0x700002e0)

// A signed offset: bit 11 is the sign, bits 0-10 the size, and the top four
// bits (when set) the number of random bits added to the size.
inline short ofs_calc(unsigned short ofs, unsigned short r)
{
    int v;

    if (!(ofs & 0xf000)) {
        if (ofs & 0x800) {
            v = -(short)(ofs & 0x7ff);
        } else {
            v = (short)(ofs & 0x7ff);
        }
        return v;
    } else {
        short t = (ofs & 0x7ff) + (r & (0xfff >> (12 - (ofs >> 12))));
        if (ofs & 0x800) {
            v = -t;
        } else {
            v = t;
        }
        return v;
    }
}

void classEFC17::efc17_move(void)
{
    classEFC_PCKT_SYS * pSys = mpSys;
    EFC_PCKT_POLYGON * pPckt;
    EFC17_PCKT_FREE * pFree;
    EFC17_PCKT_PARAM * pParam;
    unsigned int ctr;

    if (mpObj->mFlag & 0x18) {
        mStatus |= 0x8000;
        return;
    }
    if (mRno0 == 0) {
        if (!packet_malloc((classEFFECT *)this, 4, 9, 0)) {
            mStatus |= 0x8000;
            return;
        }
        pSys = mpSys;
        mStatus |= 1;
        mZ_ofs = -40;
        mTimer = 0;
        mRno0 = 1;
    }
    if (mTimer == 0) {
        for (ctr = 0; ctr < 9; ctr++) {
            if ((pPckt = call(pSys))) {
                pParam = &DAT_004660f0[ctr];
                pPckt->mpSeq = mpEfd + mpEfd[pParam->pat + 2];
                pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
                *(unsigned int *)pPckt->mRgba = pParam->rgba;
                pPckt->mA = pPckt->mRgba[3];
                pPckt->mRot = pParam->rot + ((0xfff >> (12 - pParam->rot_bits)) & RAND_STEP());
                pPckt->mTurn = (pParam->turn + ((0xfff >> (12 - pParam->turn_bits)) & (RAND_STEP() >> 3))) & 0xfff;
                pPckt->mFlag = 1;
                sceVu0CopyVector(pPckt->mPos, mpObj->mPos);
                pFree = &pPckt->mFree;
                pFree->no = ctr;
                if (pParam->no_fade == 0) {
                    pFree->fade = 1;
                    pFree->time = pParam->fade_time;
                } else {
                    pPckt->mRgba[3] = 0;
                    pFree->fade = 0;
                    pFree->time = 0;
                }
                pFree->ofs_x = ofs_calc(pParam->ofs_x, RAND_STEP() >> 9);
                pFree->ofs_y = ofs_calc(pParam->ofs_y, RAND_STEP() >> 12);
            }
        }
        mTimer = 48;
    } else {
        mTimer--;
    }
    SPR_EFC = this;
    move(pSys, (void *)efc_em58_pckt_move);
}

#endif
