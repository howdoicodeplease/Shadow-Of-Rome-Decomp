// Recovered from om04.cpp: om04_init at 0x1e5c70, 864 bytes.
// group3 clean C

#ifndef RECOVERED_OM04_INIT_CPP
#define RECOVERED_OM04_INIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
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

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

struct HIT_WORK {
    unsigned char _pad_0[0x70];
    unsigned long mAttr;            // +0x70
};

class classHIT {
public:
    unsigned char _pad_0[1];
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pMat)[4][4],
                           float (*pOfs0)[4], float (*pOfs1)[4], float rad0, float rad1,
                           int hit_num, float time_div);
    HIT_WORK *get_hit_work_adr(int id);
};

class classADJ_OBJ {
public:
    unsigned char _pad_0[1];
    void init(classWORK_CORE *pWork, int num, unsigned int attr);
    void work_set(float (*size)[4], float (*mat)[4][4], float (*offset)[4]);
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mParts_num;      // +0x6a
    unsigned char _pad_6c[0x24];
    float (*mpMat)[4][4];           // +0x90
    unsigned char _pad_94[0x1c];
    int set_parts_disp(classWORK_CORE *pWork);
    void parts_disp_change(int, int);
};

int Om_explode_init(classMODEL *pMod, float *pBuf, unsigned int start, unsigned int end,
                    short dir0, short dir1, float spd, float grav, unsigned int flag);

class classLOCKON {
public:
    unsigned char _pad_0[1];
    void *init(classOBJ_MODEL *pParent, int work_num);
    void *lockon_work_set(int id, unsigned char a2, unsigned char a3, float (*pMat)[4][4], float (*pPos)[4], float ofs);
};

class classWORLD_ROUTE {
public:
    void area_rect_suspend_set(int, int, float (*)[4], float *, float *);
};

struct ACT_ATR_WORK {
    unsigned char _pad_0[0x10];
    void *mpParent;                 // +0x10
};

class classACT_ATR {
public:
    ACT_ATR_WORK *hit_set(unsigned char, unsigned char, float *, float, short, short, unsigned short, float (*)[4], unsigned char);
};

struct OM04_FREE {
    unsigned char _pad_0[8];
    float *mpBuf;                   // +0x8
    ACT_ATR_WORK *mpAct;            // +0xc
    unsigned char mScr;             // +0x10
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char m4;               // +0x4
    unsigned char _pad_5[15];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char m18;              // +0x18
    unsigned char _pad_19[0x37];
    union {
        classMODEL mModel;          // +0x50
        struct {
            unsigned char _pad_50[0x40];
            sceVu0FVECTOR mPos;     // +0x90
            unsigned char _pad_a0[0x12];
            short mAng_y;           // +0xb2
        } mW;
    };
    unsigned char _pad_100[0x170];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj_obj;          // +0x280
    unsigned char _pad_281[0x83];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x7a];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0xac];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xb];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x5a8 - 0x43d];
    short m5a8;                     // +0x5a8
    unsigned char _pad_5aa[0x76c - 0x5aa];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classHEAP DAT_004bd6c0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classWORLD_ROUTE DAT_00526f50;
extern classACT_ATR DAT_004e8080;
extern sceVu0FVECTOR DAT_00438260;
extern sceVu0FVECTOR DAT_00438270;
extern sceVu0FVECTOR DAT_00438280;
extern sceVu0FVECTOR DAT_00438290;
extern sceVu0FVECTOR DAT_004382a0;
extern sceVu0FVECTOR DAT_004382b0;

void om04_init(classOM *pOm)
{
    OM04_FREE *pOf = (OM04_FREE *)pOm->mOm_free;
    classMODEL *pMod = &pOm->mModel;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR rect_min;
    sceVu0FVECTOR rect_max;

    if (pOm->mpFree == 0) return;
    if (!pOf->mScr) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree, pOm->mW.mPos, pOm->mW.mAng_y, DAT_004382a0, DAT_004382b0, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree + 1, pOm->mW.mPos, pOm->mW.mAng_y, DAT_004382a0, DAT_004382b0, 16, 0);
        pOf->mScr = 1;
    }
    rect_min[0] = -97.0f;
    rect_min[1] = 0.0f;
    rect_min[2] = -12.0f;
    rect_min[3] = 1.0f;
    rect_max[0] = 97.0f;
    rect_max[1] = 298.0f;
    rect_max[2] = 12.0f;
    rect_max[3] = 1.0f;
    DAT_00526f50.area_rect_suspend_set(1, -1, pOm->mModel.mpMat[0], rect_min, rect_max);
    pOf->mpBuf = (float *)DAT_004bd6c0.malloc(pMod->mParts_num << 7, 16);
    if (pOf->mpBuf == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    Om_explode_init(pMod, pOf->mpBuf, 5, pMod->mParts_num - 5, 0, 4095, 8.0f, -1.0f, 0x24800fb);
    pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
    pOm->mHit.hit_work_set(0, 5, (int)pOm, pOm->mModel.mpMat, &DAT_00438260, &DAT_00438270, 97.0f, 97.0f, 3, 1.0f);
    pOm->mHit.get_hit_work_adr(0)->mAttr = (unsigned long)0xa100000 << 32;
    pOm->mLockon.init((classOBJ_MODEL *)pOm, 1);
    pOm->mLockon.lockon_work_set(0, 1, 0, 0, &pOm->mW.mPos, 0.0f);
    pOm->mWeight = 1000;
    pOm->mAdj_obj.init((classWORK_CORE *)pOm, 1, 0x1022);
    pOm->mAdj_obj.work_set(&DAT_00438280, 0, &DAT_00438290);
    pos[0] = pOm->mW.mPos[0];
    pos[1] = pOm->mW.mPos[1] + 50.0;
    pos[2] = pOm->mW.mPos[2];
    pOf->mpAct = DAT_004e8080.hit_set(8, 15, pos, 150.0f, 0, 0, 1, 0, 0);
        if (pOf->mpAct == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pOf->mpAct->mpParent = pOm;
    pOm->m5a8 = 28;
    pOm->m18 = 0;
    if (pOm->m18 >= 3) {
        pOm->mModel.parts_disp_change(1, 21);
    } else {
        pOm->m4 = pOm->m18;
        pOm->mModel.set_parts_disp((classWORK_CORE *)pOm);
    }
    pOm->mLife_max = 400;
    pOm->mLife = 400;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
}

#endif
