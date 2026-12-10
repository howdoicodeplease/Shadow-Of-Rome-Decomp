// Recovered from om55.cpp: om55_fall at 0x3cf320, 1296 bytes.
// fable2 clean C

// Recovered from om55.cpp: om55_fall at 0x3cf320, 1296 bytes.
// Object 55 (a gate that drops): shakes its joint sideways at random, and
// lowers or raises it by 2 a frame as event flag 78 changes, with its
// sounds; flag 88 and the hit sphere follow whether it is below -120.

#ifndef RECOVERED_OM55_FALL_CPP
#define RECOVERED_OM55_FALL_CPP

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
};

class classHIT {
public:
    unsigned char _pad_0[1];
};

class classRANDOM {
public:
    unsigned int mt[624];           // +0x000
    unsigned int mti;               // +0x9c0
};

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    float mPos[4];                  // +0x30
    unsigned char _pad_40[0xe0 - 0x40];
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mEvent;           // +0x18
    unsigned char _pad_19[0x50 - 0x19];
    classMODEL mModel;              // +0x50
    unsigned char _pad_54[0x90 - 0x54];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xd0 - 0xa0];
    _JNT_WK *mpJnt;                 // +0xd0
    unsigned char _pad_d4[0x270 - 0xd4];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x430 - 0x272];
    classHIT mHit;                  // +0x430
};

#define FLAG_SET(tbl, no) ((tbl)[(unsigned int)(no) >> 5] |= 1 << ((no) & 0x1f))
#define FLAG_CLR(tbl, no) ((tbl)[(unsigned int)(no) >> 5] &= ~(1 << ((no) & 0x1f)))
static inline unsigned int FLAG_CHK(unsigned int *tbl, unsigned int no) { unsigned int *p = &tbl[no >> 5]; return *p & (1 << (no & 0x1f)); }

extern unsigned int DAT_00552230[];
extern classRANDOM DAT_00544840;

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void next_table(classRANDOM *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void Se_kill(unsigned int, unsigned int);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);

inline float rand_float(classRANDOM *pRnd)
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

void om55_fall(classOM *pOm)
{
    classMODEL *pMod;
    _JNT_WK *pJnt;
    unsigned int flag;

    pMod = &pOm->mModel;
    pJnt = &pOm->mpJnt[1];
    flag = 0;
    if (!FLAG_CHK(DAT_00552230, pOm->mEvent + 78))
        flag = 1;

    if (pJnt->mPos[1] <= -120.0f) {
        FLAG_SET(DAT_00552230, pOm->mEvent + 88);
        get_hit_work_adr(&pOm->mHit, 0)->mFlag = 0;
    }
    else {
        FLAG_CLR(DAT_00552230, pOm->mEvent + 88);
        get_hit_work_adr(&pOm->mHit, 0)->mFlag = 1;
    }

    pJnt->mPos[0] = 3.0f * rand_float(&DAT_00544840);
    pJnt->mPos[2] = 3.0f * rand_float(&DAT_00544840);

    switch (pOm->mRno3) {
    case 0:
        pOm->mTimer0 = 60;
        pOm->mRno3++;
        se_call(0x3550b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
    case 1:
        if (flag) {
            pOm->mRno3 = 5;
            break;
        }
        if (--pOm->mTimer0 == 0) {
            pOm->mRno3++;
            se_call(0x1550b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
            pMod->mFlag |= 8;
        }
        break;
    case 2:
        pJnt->mPos[1] -= 2.0f;
        if (flag) {
            pOm->mRno3 = 5;
            se_call(0x2550b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
            break;
        }
        if (pJnt->mPos[1] <= -260.0f) {
            pJnt->mPos[1] = -260.0f;
            pJnt->mPos[0] = 0.0f;
            pJnt->mPos[2] = 0.0f;
            pOm->mRno3++;
            Se_kill(0x1550b00, (unsigned int)pOm);
        }
        break;
    case 3:
        pJnt->mPos[0] = 0.0f;
        pJnt->mPos[2] = 0.0f;
        if (flag) {
            pOm->mRno3 = 5;
            se_call(0x2550b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
        }
        break;
    case 5:
        if (flag) {
            pJnt->mPos[1] += 2.0f;
            if (pJnt->mPos[1] >= 0.0f) {
                pJnt->mPos[1] = 0.0f;
                pJnt->mPos[0] = 0.0f;
                pJnt->mPos[2] = 0.0f;
                pOm->mRno0 = 1;
                pOm->mRno1 = 1;
                pOm->mRno2 = 0;
                pOm->mRno3 = 0;
                Se_kill(0x2550b00, (unsigned int)pOm);
                pMod->mFlag &= ~8;
            }
        }
        else {
            pOm->mRno3 = 2;
            se_call(0x1550b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
        }
        break;
    }
    Om_jnt_make_matrix(pJnt);
}

#endif
