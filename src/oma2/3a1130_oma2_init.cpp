// Recovered from oma2.cpp: oma2_init at 0x3a1130, 340 bytes.
// oma2_init: adj box, two cube models, base height

// Recovered from oma2.cpp: oma2_init at 0x3a1130, 340 bytes.
// Sets up object a2: shows its model parts, registers a 152 x 400 x 17
// adjust box, adds its two collision boxes (-145..145, 0..400, -10..10)
// once, records its base height 450 below its position and sets weight 10.

#ifndef RECOVERED_OMA2_INIT_CPP
#define RECOVERED_OMA2_INIT_CPP

#include "include/vu0.h"

class classWORK_CORE;
struct ADJ_OBJ_WORK;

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
    ADJ_OBJ_WORK *init(classWORK_CORE *pParent, int work_num, unsigned int attr);
    ADJ_OBJ_WORK *work_set(float (*size)[4], float (*pMat)[4][4], float (*pPos)[4]);
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x3c];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x12];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x9c];
};

struct OMA2_FREE {
    unsigned char _pad_0[4];
    int mAdd_flag;                  // +0x4
    float mBase_y;                  // +0x8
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
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_150[0x120];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0x83];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x466];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern float DAT_004821c0[4];
extern float DAT_004821d0[4];

void set_parts_disp(classMODEL *pMod, classWORK_CORE *pWork);

static inline void oma2_adj_add(classOM *pOm)
{
    OMA2_FREE *pOf = (OMA2_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y,
                                    DAT_004821c0, DAT_004821d0, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree + 1,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y,
                                    DAT_004821c0, DAT_004821d0, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

void oma2_init(classOM *pOm)
{
    OMA2_FREE *pOf = (OMA2_FREE *)pOm->mOm_free;
    classMODEL *pMod = &pOm->mModel;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pMod->mFlag |= 4;
    pOm->mKind = 0;
    set_parts_disp(pMod, (classWORK_CORE *)pOm);
    {
        sceVu0FVECTOR size = { 152.0f, 400.0f, 17.0f, 0.0f };

        pOm->mAdj.init((classWORK_CORE *)pOm, 1, 0x3022);
        pOm->mAdj.work_set(&size, 0, 0);
    }
    oma2_adj_add(pOm);
    pOf->mBase_y = pMod->mPos[1] - 450.0f;
    pOm->mWeight = 10;
}

#endif
