// Recovered from c_chain.cpp: move at 0x3279e0, 1588 bytes.
// inline_miner clean C

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// classCHAIN::move 0x3279e0 (c_chain.cpp), written clean from retail.

#include "include/vu0.h"

class classRANDOM {
public:
    unsigned int mt[624];           // +0x000
    unsigned int mti;               // +0x9c0
    void next_table(void);
};

extern classRANDOM DAT_00544840;
extern unsigned int DAT_004ea1a4;
extern "C" float cosf(float);
extern "C" float sinf(float);

inline unsigned int rand_int(classRANDOM *pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        pRnd->next_table();
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return y;
}

inline float rand_float(classRANDOM *pRnd)
{
    return 2.3283064e-10f * rand_int(pRnd);
}

class classMODEL_BASE;

struct CHAIN_BOUNDARY {
    unsigned char attr;
    unsigned char m1;
    unsigned char jnt1;
    unsigned char jnt2;
    float radius;
    float p1[3];
    float p2[3];
};

struct CHAIN_BOUNDARY_WORK {
    sceVu0FVECTOR p1;
    sceVu0FVECTOR p2;
};

struct CHAIN_GROUP_TBL {
    unsigned char mFlag;
};

struct CHAIN_TBL {
    unsigned char _pad_0[4];
    unsigned char mGroup_num;       // +0x4
    unsigned char _pad_5;
    unsigned char mBoundary_num;    // +0x6
    unsigned char _pad_7[5];
    CHAIN_BOUNDARY *mpBoundary;     // +0xc
    CHAIN_GROUP_TBL *mpGroup[1];    // +0x10
};

class classCHAIN {
public:
    unsigned int mFlag0 : 1;
    unsigned int mMatrix : 1;
    unsigned int mReset : 1;
    unsigned int mDraw : 1;
    unsigned int mPad : 4;
    unsigned int mActive : 24;
    unsigned short mLoop;           // +0x4
    unsigned short mSpeed;          // +0x6
    CHAIN_TBL *mpTbl;               // +0x8
    CHAIN_BOUNDARY_WORK *mpBwk;     // +0xc
    sceVu0FVECTOR mWind;            // +0x10
    float mWind_rot_y;              // +0x20
    float mWind_rot_x;              // +0x24
    float mWind_pow;                // +0x28
    float mWind_t;                  // +0x2c
    float mWind_spd;                // +0x30
    float mWind_amp;                // +0x34
    float mWind_rnd;                // +0x38

    bool is_active(unsigned char index) { return ((mActive >> index) & 1) ? true : false; }
    void update_boundary(classMODEL_BASE *pMod, classMODEL_BASE *pParent_mod,
                         CHAIN_BOUNDARY *boundary, CHAIN_BOUNDARY_WORK *pWk);
    void reset(classMODEL_BASE *pMod);
    void update_chain_dt(classMODEL_BASE *pMod, classMODEL_BASE *pParent_mod, CHAIN_GROUP_TBL *ptbl, float dt);
    void update_chain(classMODEL_BASE *pMod, classMODEL_BASE *pParent_mod, CHAIN_GROUP_TBL *ptbl);
    void update_matrix(classMODEL_BASE *pMod, CHAIN_GROUP_TBL *ptbl);
    void move(classMODEL_BASE *pMod, bool pause, classMODEL_BASE *pParent_mod);
};

void D_draw_capsule(float *p1, float *p2, float radius, unsigned int Rgb);

void classCHAIN::move(classMODEL_BASE *pMod, bool pause, classMODEL_BASE *pParent_mod)
{
    float dt;
    unsigned int k;

    if (pMod == 0) {
        return;
    }
    {
        float c;

        c = cosf(mWind_rot_x);
        mWind[0] = c * cosf(mWind_rot_y);
        mWind[1] = 1.0f - c;
        mWind[2] = c * sinf(mWind_rot_y);
        mWind[3] = 0.0f;
    }
    sceVu0ScaleVector(mWind, mWind, mWind_pow + mWind_amp * (0.5f + 0.5f * sinf(mWind_t)));
    if (pause ? false : true) {
        mWind_t += mWind_spd * ((1.0f - mWind_rnd) + mWind_rnd * rand_float(&DAT_00544840));
    }
    mpBwk = (CHAIN_BOUNDARY_WORK *)0x70002000;
    update_boundary(pMod, pParent_mod, mpTbl->mpBoundary, mpBwk);
    dt = mSpeed / 100.0f;
    if (mReset) {
        mReset = 0;
        reset(pMod);
        for (k = 0; k < mLoop; k++) {
            int i;

            for (i = 0; i < mpTbl->mGroup_num; i++) {
                if (is_active(i) && !(mpTbl->mpGroup[i]->mFlag & 1)) {
                    if (mSpeed != 100) {
                        update_chain_dt(pMod, pParent_mod, mpTbl->mpGroup[i], dt);
                    } else {
                        update_chain(pMod, pParent_mod, mpTbl->mpGroup[i]);
                    }
                }
            }
            for (i = 0; i < mpTbl->mGroup_num; i++) {
                if (is_active(i) && (mpTbl->mpGroup[i]->mFlag & 1)) {
                    if (mSpeed != 100) {
                        update_chain_dt(pMod, pParent_mod, mpTbl->mpGroup[i], dt);
                    } else {
                        update_chain(pMod, pParent_mod, mpTbl->mpGroup[i]);
                    }
                }
            }
        }
    }
    if (!pause) {
        int i;

        for (i = 0; i < mpTbl->mGroup_num; i++) {
            if (is_active(i) && !(mpTbl->mpGroup[i]->mFlag & 1)) {
                if (mSpeed != 100) {
                    update_chain_dt(pMod, pParent_mod, mpTbl->mpGroup[i], dt);
                } else {
                    update_chain(pMod, pParent_mod, mpTbl->mpGroup[i]);
                }
            }
        }
    }
    if (!pause) {
        int i;

        for (i = 0; i < mpTbl->mGroup_num; i++) {
            if (is_active(i) && (mpTbl->mpGroup[i]->mFlag & 1)) {
                if (mSpeed != 100) {
                    update_chain_dt(pMod, pParent_mod, mpTbl->mpGroup[i], dt);
                } else {
                    update_chain(pMod, pParent_mod, mpTbl->mpGroup[i]);
                }
            }
        }
    }
    {
        int i;

        for (i = 0; i < mpTbl->mGroup_num; i++) {
            if (is_active(i) && !(mpTbl->mpGroup[i]->mFlag & 1) && mMatrix) {
                update_matrix(pMod, mpTbl->mpGroup[i]);
            }
        }
    }
    if (mDraw || (DAT_004ea1a4 & 0x20000)) {
        unsigned int i;

        for (i = 0; i < mpTbl->mBoundary_num; i++) {
            D_draw_capsule(mpBwk[i].p1, mpBwk[i].p2, mpTbl->mpBoundary[i].radius, 0x800000ff);
        }
    }
}

#endif
