// Recovered from om56.cpp: om56_push at 0x3cfcd0, 720 bytes.
// big10 clean C

// om56_push at 0x3cfcd0, 720 bytes.

#ifndef RECOVERED_OM56_PUSH_CPP
#define RECOVERED_OM56_PUSH_CPP

// Object 56 being pushed: waits for its trigger bit, plays the push sounds,
// sets its event flags, counts down, then slides joint 1 back up to rest.

#include "include/vu0.h"

class classWORK_CORE;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
};

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;             // +0x30
    unsigned char _pad_40[0x82];
    short mRot_y;                   // +0xc2
    unsigned char _pad_c4[0x1c];
};

struct OMC5_TARGET {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

struct OMC5_ATTACKER {
    unsigned char _pad_0[1];
    unsigned char mHold;            // +0x1
    unsigned char _pad_2[0x1e];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x4e
};

struct OMC5_FREE {
    unsigned char _pad_0[4];
    OMC5_TARGET *pTarget;           // +0x4
    unsigned char _pad_8[4];
    OMC5_ATTACKER *pAttacker;       // +0xc
    unsigned char mAdd_flag;        // +0x10
    unsigned char mAtk;             // +0x11
};

struct OMC5_JNT_PARAM {
    unsigned short mWait;
    unsigned short mNum;
    float mRate;
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x3c];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x12];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x1c];
    _JNT_WK *mpJnt;                 // +0x50
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char mFree1;           // +0x19
    unsigned char mFree2;           // +0x1a
    unsigned char mFree3;           // +0x1b
    unsigned char _pad_1c[0x34];
    classMODEL mModel;              // +0x50
    unsigned char _pad_e0[0x190];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x4fa];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern OMC5_JNT_PARAM DAT_00485300[];
extern unsigned int DAT_00552230[];

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);
void Se_kill(unsigned int G_I_T_R, unsigned int dis_id);
int Dir_get(float x0, float z0, float x1, float z1);
void Om_jnt_make_matrix(_JNT_WK *pJnt);

static inline void om56_flag_set(unsigned int no)
{
    DAT_00552230[no >> 5] |= 1 << (no & 31);
}

static inline int om56_flag_check(unsigned int no)
{
    unsigned int *p = &DAT_00552230[no >> 5];
    return *p & (1 << (no & 31));
}

void om56_push(classOM *pOm)
{
    OMC5_FREE *pOf;
    _JNT_WK *pJnt;

    pOf = (OMC5_FREE *)pOm->mOm_free;
    pJnt = &pOm->mModel.mpJnt[1];
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        break;
    case 1:
        if (pOm->mFree3 & 1) {
            pOm->mFree3 = 0;
            pOm->mRno3++;
            se_call(0x1560b00, (unsigned int)pJnt, pJnt->mPos, 0, 0, 0);
            pJnt->mPos[1] = -25.0f;
            se_call(0x3560b00, (unsigned int)pJnt, pJnt->mPos, 0, 0, 0);
            om56_flag_set(pOm->mFree0 + 102);
            if (pOf->pAttacker->mHold == 0) {
                om56_flag_set(pOm->mFree0 + 154);
            }
        } else if (!(pOf->pAttacker->mCondition & 0x20000000000000)) {
            if (pOf->pTarget != 0) {
                pOf->pTarget->mFlag &= ~2;
            }
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        }
        break;
    case 2:
        if (!om56_flag_check(pOm->mFree0 + 102)) {
            pOm->mRno3++;
            pOm->mTimer0 = 300;
        }
        se_call(0x3560b00, (unsigned int)pJnt, pJnt->mPos, 4, 0, 0);
        break;
    case 3:
        if (--pOm->mTimer0 == 0) {
            pOm->mRno3++;
            se_call(0x2560b00, (unsigned int)pJnt, pJnt->mPos, 0, 0, 0);
        }
        break;
    case 4:
        pJnt->mPos[1] += 1.0f;
        if (pJnt->mPos[1] >= 0.0f) {
            pJnt->mPos[1] = 0.0f;
            if (pOf->pTarget != 0) {
                pOf->pTarget->mFlag &= ~2;
            }
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        }
        break;
    }
    Om_jnt_make_matrix(pJnt);
}

#endif
