// Recovered from omc3.cpp: omc3_init at 0x3eb3d0, 400 bytes.

// Recovered from omc3.cpp: omc3_init at 0x3eb3d0, 392 bytes.
// Sets up object c3: with no collision handle it goes straight to state
// (1, 2). Otherwise it hides model part 21 and, unless free flag 3 is set,
// registers a 75-radius hit sphere and a lock-on point 62.5 units up its
// matrix, adds its collision box once, and sets its weight to 10.

#ifndef RECOVERED_OMC3_INIT_CPP
#define RECOVERED_OMC3_INIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;
struct LOCKON_WORK;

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

class classHIT {
public:
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pMat)[4][4], float (*pOfs0)[4], float (*pOfs1)[4], float rad0, float rad1, int hit_num, float time_div);
    HIT_WORK *get_hit_work_adr(int id);
};

class classLOCKON {
public:
    LOCKON_WORK *init(classOBJ_MODEL *pParent, int work_num);
    LOCKON_WORK *lockon_work_set(int id, unsigned char a2, unsigned char a3, float (*pMat)[4][4], float (*pPos)[4], float ofs);
};

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x12];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x2c];
    float (*mpWmat)[4][4];          // +0x90
    unsigned char _pad_94[0x1c];

    void parts_disp_change(int no, int ctrl);
};

struct OMC3_FREE {
    unsigned char _pad_0[8];
    unsigned char mAdd_flag;        // +0x8
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[3];
    unsigned char mFree3;           // +0x1b
    unsigned char _pad_1c[0x34];
    classMODEL mModel;              // +0x50 (position +0x90, heading +0xb2, matrix +0xe0)
    unsigned char _pad_100[0x170];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x92];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x12a];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xb];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x32f];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern float DAT_00493960[4];
extern classADJ_SCR_MAN DAT_004c8a60;

static inline void omc3_adj_add(classOM *pOm)
{
    OMC3_FREE *pOf = (OMC3_FREE *)pOm->mOm_free;
    sceVu0FVECTOR rad0 = { -75.0f, 0.0f, -45.0f, 1.0f };
    sceVu0FVECTOR rad1 = { 75.0f, 125.0f, 45.0f, 1.0f };

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y, rad0, rad1, 2, 0);
        pOf->mAdd_flag = 1;
    }
}

void omc3_init(classOM *pOm)
{
    classMODEL *pMod = &pOm->mModel;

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
    if (pOm->mFree3 == 0) {
        pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
        pOm->mHit.hit_work_set(0, 5, (int)pOm, pOm->mModel.mpWmat, (float (*)[4])DAT_00493960,
                               (float (*)[4])DAT_00493960, 75.0f, 75.0f, 1, 1.0f);
        pOm->mHit.get_hit_work_adr(0)->mAttr = (unsigned long)0xa100000 << 32;
        pOm->mLockon.init((classOBJ_MODEL *)pOm, 1);
        pOm->mLockon.lockon_work_set(0, 1, 0, pMod->mpWmat, (float (*)[4])DAT_00493960, 270.0f);
        omc3_adj_add(pOm);
    }
    pOm->mWeight = 10;
}

#endif
