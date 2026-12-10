// Recovered from em2e.cpp: em2e_pole_down_ck at 0x378aa0, 400 bytes.

// Recovered from em2e.cpp: em2e_pole_down_ck at 0x378aa0, 400 bytes.
// Checks whether enemy 2e has lost its pole: with no pole hold, or when the
// held pole object is gone, broken, or more than 70 units away on the ground
// plane, it releases the pole and switches to its fall state (257 armed,
// 258 unarmed) and returns 1. States 52 and 54 are never interrupted.

#ifndef RECOVERED_EM2E_POLE_DOWN_CK_CPP
#define RECOVERED_EM2E_POLE_DOWN_CK_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);

class classOBJ_MODEL;

class classOM {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x2e2];
    short mLife;                    // +0x382
};

class classWORK_MAN {
public:
    classOBJ_MODEL *set_no_work_get(int type, unsigned int set_no);
};

struct EM2E_FREE {
    unsigned char _pad_0[0x2d];
    signed char mPole_no2;          // +0x2d
    unsigned char _pad_2e[0x1e];
    unsigned char mHold;            // +0x4c
    signed char mPole_no;           // +0x4d
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x79];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x428];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x57];
    void *mpWeapon;                 // +0x520
    unsigned char _pad_524[0x214];
    int mEmnpc_rno0;                // +0x738
    unsigned char _pad_73c[0x264];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_00473280[];
extern classWORK_MAN DAT_004e69e0;

static inline void em2e_pole_release(classEMNPC_EX *pEm, EM2E_FREE *pFree)
{
    pFree->mPole_no = -1;
    pFree->mPole_no2 = -1;
    pFree->mHold = 0;
    pEm->mJump_flag = 0;
    if (pEm->mpWeapon != 0) {
        pEm->mEmnpc_rno0 = 257;
    } else {
        pEm->mEmnpc_rno0 = 258;
    }
}

static inline unsigned char em2e_pole_alive(classOM *pOm)
{
    unsigned char ret = 1;

    if (pOm != 0) {
        if (pOm->mLife <= 0) {
            ret = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}

unsigned char em2e_pole_down_ck(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;
    unsigned char result = 0;
    classOM *pOm;

    if (pFree->mHold == 0) {
        em2e_pole_release(pEm, pFree);
        return 1;
    }
    if (pEm->mRno2 == 52 || pEm->mRno2 == 54) {
        return 0;
    }
    pOm = (classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[pFree->mPole_no]);
    if (em2e_pole_alive(pOm)) {
        if (!(sqrtf((pOm->mPos[0] - pEm->mPos[0]) * (pOm->mPos[0] - pEm->mPos[0])
                    + (pOm->mPos[2] - pEm->mPos[2]) * (pOm->mPos[2] - pEm->mPos[2])) <= 70.0f)) {
            result = 1;
        }
    } else {
        result = 1;
    }
    if (result) {
        em2e_pole_release(pEm, pFree);
        return 1;
    }
    return 0;
}

#endif
