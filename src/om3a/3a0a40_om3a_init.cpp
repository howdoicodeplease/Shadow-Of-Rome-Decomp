// Recovered from om3a.cpp: om3a_init at 0x3a0a40, 464 bytes.
// big10 clean C

// Recovered from om3a.cpp: om3a_init at 0x3a0a40.
// Sets up om3a from the first of its two parameter sets that matches its
// group and kind: hit capsule and push-out box on the set's joint matrix,
// a collision cube once, weight 10 and both reach values from the set.
// Without its free work it switches to state 1/2.

#ifndef RECOVERED_OM3A_INIT_CPP
#define RECOVERED_OM3A_INIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;

struct HIT_WORK {
    unsigned char _pad_0[0x70];
    unsigned long mAttr;            // +0x70
};

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
};

class classADJ_OBJ {
public:
    void init(classWORK_CORE *pWork, int num, unsigned int attr);
    void work_set(float (*size)[4], float (*mat)[4][4], float (*offset)[4]);
};

class classHIT {
public:
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pMat)[4][4], float (*pOfs0)[4], float (*pOfs1)[4], float rad0, float rad1, int hit_num, float time_div);
    HIT_WORK *get_hit_work_adr(int id);
};

struct OM3A_PARAM {
    unsigned char mGroup;           // +0x00
    unsigned char mKind;            // +0x01
    unsigned char mHit_num;         // +0x02
    unsigned char mJnt;             // +0x03
    unsigned char _pad_4[2];
    unsigned short mReach;          // +0x06
    float mRad0;                    // +0x08
    float mRad1;                    // +0x0c
    unsigned long mHit_attr;        // +0x10
    unsigned int mAdj_attr;         // +0x18
    unsigned char _pad_1c[4];
    sceVu0FVECTOR mHit_ofs0;        // +0x20
    sceVu0FVECTOR mHit_ofs1;        // +0x30
    sceVu0FVECTOR mAdj_size;        // +0x40
    sceVu0FVECTOR mAdj_ofs;         // +0x50
    sceVu0FVECTOR mCube_rad0;       // +0x60
    sceVu0FVECTOR mCube_rad1;       // +0x70
};

struct OM3A_FREE {
    unsigned char _pad_0[4];
    OM3A_PARAM *mpParam;            // +0x4
    unsigned char mAdd_flag;        // +0x8
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x3c];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x12];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x2c];
    float (*mpWmat)[4][4];          // +0x90
    unsigned char _pad_94[0x1c];
    void parts_disp_change(int no, int ctrl);
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char mGroup;           // +0x02
    unsigned char _pad_3;
    unsigned char mKind;            // +0x04
    unsigned char _pad_5[0xf];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_100[0x170];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj_obj;          // +0x280
    unsigned char _pad_281[0x83];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x7a];
    short mReach0;                  // +0x380
    short mReach1;                  // +0x382
    unsigned char _pad_384[0xac];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x33b];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern OM3A_PARAM DAT_004820b0[];
extern classADJ_SCR_MAN DAT_004c8a60;

static inline void om3a_adj_add(classOM *pOm)
{
    OM3A_FREE *pOf = (OM3A_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y,
                                    pOf->mpParam->mCube_rad0, pOf->mpParam->mCube_rad1, 64, 0);
        pOf->mAdd_flag = 1;
    }
}

void om3a_init(classOM *pOm)
{
    OM3A_FREE *pOf;
    classMODEL *pMod;
    unsigned int i;

    pOf = (OM3A_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    if (pOm->mpFree == 0) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pMod->parts_disp_change(0, 21);
    for (i = 0; i < 2; i++) {
        pOf->mpParam = &DAT_004820b0[i];
        if (pOf->mpParam->mGroup == pOm->mGroup && pOf->mpParam->mKind == pOm->mKind) {
            break;
        }
    }
    pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
    pOm->mHit.hit_work_set(0, 5, (int)pOm, pOm->mModel.mpWmat + pOf->mpParam->mJnt,
                           &pOf->mpParam->mHit_ofs0, &pOf->mpParam->mHit_ofs1,
                           pOf->mpParam->mRad0, pOf->mpParam->mRad1, pOf->mpParam->mHit_num, 1.0f);
    pOm->mHit.get_hit_work_adr(0)->mAttr = pOf->mpParam->mHit_attr;
    pOm->mAdj_obj.init((classWORK_CORE *)pOm, 1, pOf->mpParam->mAdj_attr);
    pOm->mAdj_obj.work_set(&pOf->mpParam->mAdj_size, pOm->mModel.mpWmat + pOf->mpParam->mJnt,
                           &pOf->mpParam->mAdj_ofs);
    om3a_adj_add(pOm);
    pOm->mWeight = 10;
    pOm->mReach0 = pOf->mpParam->mReach;
    pOm->mReach1 = pOf->mpParam->mReach;
}

#endif
