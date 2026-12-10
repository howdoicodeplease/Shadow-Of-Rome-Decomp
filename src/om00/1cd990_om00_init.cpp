// Recovered from om00.cpp: om00_init at 0x1cd990, 340 bytes.

// Recovered from om00.cpp: om00_init at 0x1cd990, 340 bytes.
// Sets up object 00: links the free-work position pointers, clears a global
// flag bit, sets state (1, 1) and weight 1000. For kind 0 it also registers
// a hit sphere between two bones, a 40 x 180 adjust cylinder, a lock-on
// point at its position and its screen hit.

#ifndef RECOVERED_OM00_INIT_CPP
#define RECOVERED_OM00_INIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;
struct HIT_WORK;
struct LOCKON_WORK;
struct ADJ_OBJ_WORK;

class classHIT {
public:
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pPos0)[4], float (*pPos1)[4], float rad0, float rad1, int hit_num, float time_div);
};

class classLOCKON {
public:
    LOCKON_WORK *init(classOBJ_MODEL *pParent, int work_num);
    LOCKON_WORK *lockon_work_set(int id, unsigned char a2, unsigned char a3, float (*pMat)[4][4], float (*pPos)[4], float ofs);
};

class classADJ_OBJ {
public:
    ADJ_OBJ_WORK *init(classWORK_CORE *pParent, int work_num, unsigned int attr);
    ADJ_OBJ_WORK *work_set(float (*size)[4], float (*pMat)[4][4], float (*pPos)[4]);
};

struct OM00_FREE {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[7];
    short mCnt;                     // +0x8
    unsigned char _pad_a[2];
    float *mpPos[3];                // +0xc
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[15];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpMat)[4];              // +0xe0
    unsigned char _pad_e4[0x270 - 0xe4];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x280 - 0x272];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0x304 - 0x281];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x430 - 0x306];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x43c - 0x431];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x76c - 0x43d];
    void *mpFree;                   // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    unsigned char mOm_free[32];     // +0x780
};

extern unsigned int DAT_00552244;

int om00_add_scr_hit(classOM *pOm, unsigned char type);

void om00_init(classOM *pOm)
{
    OM00_FREE *pOf = (OM00_FREE *)pOm->mOm_free;
    float *pFree;

    pFree = (float *)pOm->mpFree;
    if (pFree != 0) {
        pOf->mpPos[0] = pFree;
        pOf->mpPos[1] = pFree + 3;
        pOf->mpPos[2] = pFree + 6;
    }
    DAT_00552244 &= ~8;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mWeight = 1000;
    pOf->mCnt = 0;
    if (pOm->mKind == 0) {
        pOm->mTimer0 = 0;
        pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
        pOm->mHit.hit_work_set(0, 5, (int)pOm, &pOm->mpMat[3], &pOm->mpMat[7], 100.0f, 100.0f, 4, 1.0f);
        {
            sceVu0FVECTOR size = { 40.0f, 180.0f, 0.0f, 0.0f };

            pOm->mAdj.init((classWORK_CORE *)pOm, 1, 0x1020);
            pOm->mAdj.work_set(&size, 0, 0);
        }
        pOm->mLockon.init((classOBJ_MODEL *)pOm, 1);
        pOm->mLockon.lockon_work_set(0, 1, 0, 0, &pOm->mPos, 0.0f);
        pOf->mFlag = 0;
        om00_add_scr_hit(pOm, 1);
    }
}

#endif
