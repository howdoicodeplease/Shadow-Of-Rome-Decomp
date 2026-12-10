// Recovered from om02.cpp: om02_set_ready_check at 0x1b04a0, 360 bytes.
// DeepSeek rewrite: (float)pOm->mDir_y instead of Vu0IntToFloat, ready stores through pOm->mOm_free[1]

// om02_set_ready_check  0x1b04a0  (360 bytes)
#ifndef RECOVERED_OM02_SET_READY_CHECK_CPP
#define RECOVERED_OM02_SET_READY_CHECK_CPP
#include "include/vu0.h"
extern "C" float sinf(float x);
extern "C" float cosf(float x);
class classPLAYER { public: unsigned char _pad_0[0x90]; sceVu0FVECTOR mPos; };
struct OM02_TARGET { unsigned char _pad_0[0x4c]; float mRad; };
struct OM02_FREE { unsigned char mFlag; unsigned char mReady; unsigned char _pad_2[10]; OM02_TARGET *pTarget; };
class classOM { public: unsigned char _pad_0[0x90]; sceVu0FVECTOR mPos; unsigned char _pad_a0[0x12]; short mDir_y; unsigned char _pad_b4[0x6cc]; unsigned char mOm_free[32]; };
extern classPLAYER *DAT_004e6e60;
extern unsigned int DAT_004bd318;

int om02_set_ready_check(classOM *pOm)
{
    OM02_FREE *pOf = (OM02_FREE *)pOm->mOm_free;
    classPLAYER *pPl = DAT_004e6e60;
    sceVu0FVECTOR pos;
    unsigned int trg;
    int ret = 0;
    float dist2;

    trg = DAT_004bd318;
    if (trg & 0x200000) {
        sceVu0CopyVector(pos, pOm->mPos);
        pos[0] += -200.0f * sinf(3.1415927f * (float)pOm->mDir_y / 2048.0f);
        pos[2] += -200.0f * cosf(3.1415927f * (float)pOm->mDir_y / 2048.0f);
        dist2 = (pos[0] - pPl->mPos[0]) * (pos[0] - pPl->mPos[0])
              + (pos[2] - pPl->mPos[2]) * (pos[2] - pPl->mPos[2]);
        if (pOf->pTarget != 0 && dist2 < pOf->pTarget->mRad * pOf->pTarget->mRad) {
            ret = -1;
        }
    }
    if (ret != 0) {
        pOm->mOm_free[1] = 1;
    } else {
        pOm->mOm_free[1] = 0;
    }
    return ret;
}

#endif
