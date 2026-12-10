// Recovered from em22.cpp: em22_battle_target_down at 0x35ea70, 1096 bytes.
// em22_battle_target_down

#ifndef RECOVERED_EM22_BATTLE_TARGET_DOWN_CPP
#define RECOVERED_EM22_BATTLE_TARGET_DOWN_CPP

#include "include/vu0.h"

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x30 - 3];
    unsigned long mCondition1;     // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0x665 - 0xb4];
    signed char m665;              // +0x665
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                   // +0xc
    unsigned char _pad_10[2];
    short mDir;                    // +0x12
    unsigned char _pad_14[0x2c - 0x14];
    unsigned char m2c;             // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;             // +0x35
    unsigned char _pad_36[2];
    unsigned char mWait0;          // +0x38
    unsigned char mWait1;          // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0x4c9 - 0xb4];
    unsigned char m4c9;            // +0x4c9
    unsigned char _pad_4ca[3];
    signed char m4cd;              // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classEMNPC_CORE *mpTarget;     // +0x514
    unsigned char _pad_518[4];
    classEMNPC_CORE *mpWeapon;     // +0x51c
    unsigned char _pad_520[0x739 - 0x520];
    unsigned char mEmnpc_rno1;     // +0x739
    unsigned char mEmnpc_rno2;     // +0x73a
    unsigned char mEmnpc_rno3;     // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    signed char mEmnpc_free[96];   // +0x9a0
};

extern int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)
#define ABS(x) ((x) < 0 ? -(x) : (x))

extern "C" float sqrtf(float);

void em22_battle_target_down(classEMNPC_EX * pEm)
{
    EM22_FREE *pFree = (EM22_FREE *)pEm->mEmnpc_free;
    float dist;
    short dir;
    unsigned char result;
    unsigned char result_action;

    result = 1;
    if (!pEm->mpTarget) result = 0;
    if (result && !(pEm->mpTarget->mCondition1 & 8)) result = 0;
    if (result) {
        dist = sqrtf((pEm->mpTarget->mPos[0] - pEm->mPos[0]) * (pEm->mpTarget->mPos[0] - pEm->mPos[0])
                   + (pEm->mpTarget->mPos[2] - pEm->mPos[2]) * (pEm->mpTarget->mPos[2] - pEm->mPos[2]));
        if (!(dist <= 200.0f)) result = 0;
    }
    if (result) {
        if (pEm->mpTarget->m665) result = 0;
        else if (!(pEm->mpTarget->mCondition1 & 0x100000000)) result = 0;
    }
    if (result) {
        dir = ABS(pEm->mDir_y - pEm->mpTarget->mDir_y);
        if (dir > 2048) dir = 4096 - dir;
        if (ABS(pFree->mDir) < 400 && dir > 1536) {
            switch (pEm->mEmnpc_rno2) {
            case 0:
                result = 0;
                break;
            case 1:
                if (pEm->mpWeapon && pEm->mpWeapon->mId != 188) result = 0;
                if ((unsigned int)RAND_STEP() % 100 < 50) result = 0;
                break;
            case 2:
                break;
            }
        } else {
            switch (pEm->mEmnpc_rno3) {
            case 0:
            case 1:
                result = 0;
                break;
            case 2:
                break;
            }
        }
    }
    if (result) {
        result_action = 25;
    } else if (pFree->mWait0 == 0) {
        result_action = 21;
        pFree->mWait0 = (unsigned int)RAND_STEP() % 3 + 2;
    } else if (pFree->mWait1 == 0) {
        if ((unsigned int)RAND_STEP() % 100 < 50) {
            result_action = 38;
        } else {
            result_action = 39;
        }
        pFree->mWait1 = (unsigned int)RAND_STEP() % 4 + 3;
    } else if (pFree->mDist < 200.0f) {
        if ((unsigned int)RAND_STEP() % 100 < 60) {
            result_action = 5;
        } else {
            result_action = 0;
        }
    } else {
        if ((unsigned int)RAND_STEP() % 100 < 60) {
            result_action = 0;
        } else {
            result_action = 9;
        }
    }
    pEm->mRno2 = result_action;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->m4c9 = 0;
    ((EM22_FREE *)pEm->mEmnpc_free)->m2c = 0;
    ((EM22_FREE *)pEm->mEmnpc_free)->m35 = 0;
    pFree = (EM22_FREE *)pEm->mEmnpc_free;
    if (pEm->m4cd < 0) pEm->m4cd = 1;
    if (pFree->mWait0) pFree->mWait0--;
    if (pFree->mWait1) pFree->mWait1--;
}

#endif
