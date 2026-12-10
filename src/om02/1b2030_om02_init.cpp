// Recovered from om02.cpp: om02_init at 0x1b2030, 460 bytes.

#ifndef RECOVERED_OM02_INIT_CPP
#define RECOVERED_OM02_INIT_CPP

// Recovered from om02.cpp: om02_init at 0x1b2030, 460 bytes.
// Sets up object 02: an adjust box of 200 x 250 x 200 offset 50 back, two
// collision boxes (-100..100, 0..220, -95..155) around its position when it
// has a primitive handle, and its action attribute entry (owner = this
// object), printing a warning when the entry is missing.

#include "include/vu0.h"

class classWORK_CORE;
struct ADJ_OBJ_WORK;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

struct ACT_ATR_PARAM {
    unsigned char _pad_0[0x10];
    void *mpOwner;                  // +0x10
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *data_get(unsigned char group, unsigned char type, unsigned char kind);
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

struct OM02_FREE {
    unsigned char mFlag0;           // +0x0
    unsigned char mFlag1;           // +0x1
    unsigned char _pad_2[10];
    ACT_ATR_PARAM *mpAtr;           // +0xc
    ADJ_SCR_PRIM_HANDLE *mpHandle0; // +0x10
    ADJ_SCR_PRIM_HANDLE *mpHandle1; // +0x14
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
    unsigned char _pad_18[0x78];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x1bc];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0x4eb];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classACT_ATR DAT_004e8080;
extern char DAT_0049e640[];
extern "C" void printf(const char *, ...);

static inline void om02_adj_set(classOM *pOm)
{
    sceVu0FVECTOR size = { 200.0f, 250.0f, 200.0f, 0.0f };
    sceVu0FVECTOR ofst = { 0.0f, 0.0f, -50.0f, 0.0f };

    pOm->mAdj.init((classWORK_CORE *)pOm, 1, 0x1060);
    pOm->mAdj.work_set(&size, 0, &ofst);
}

static inline void om02_cube_add(classOM *pOm, OM02_FREE *pOf)
{
    if (pOm->mpFree != 0) {
        sceVu0FVECTOR rad0;
        sceVu0FVECTOR rad1;
        sceVu0FVECTOR center;

        pOf->mpHandle0 = pOm->mpFree;
        pOf->mpHandle1 = pOf->mpHandle0 + 1;
        center[0] = pOm->mPos[0];
        center[1] = pOm->mPos[1];
        center[2] = pOm->mPos[2];
        center[3] = 1.0f;
        rad0[0] = -100.0f;
        rad0[1] = 0.0f;
        rad0[2] = -95.0f;
        rad0[3] = 1.0f;
        rad1[0] = 100.0f;
        rad1[1] = 220.0f;
        rad1[2] = 155.0f;
        rad1[3] = 1.0f;
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOf->mpHandle0, center, pOm->mDir_y,
                                    rad0, rad1, 0, 16);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, pOf->mpHandle1, center, pOm->mDir_y,
                                    rad0, rad1, 16, 16);
    }
}

void om02_init(classOM *pOm)
{
    OM02_FREE *pOf = (OM02_FREE *)pOm->mOm_free;
    float ofs[4] = {0};

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pOm->mOm_free[1] = 0;
    om02_adj_set(pOm);
    om02_cube_add(pOm, pOf);
    pOf->mpAtr = DAT_004e8080.data_get(1, 1, pOm->mKind);
    if (pOf->mpAtr != 0) {
        pOf->mpAtr->mpOwner = pOm;
    } else {
        printf(DAT_0049e640);
    }
}

#endif
