// Recovered from om03.cpp: om03_init at 0x1d9de0, 744 bytes.
// big10 clean C

#ifndef RECOVERED_OM03_INIT_CPP
#define RECOVERED_OM03_INIT_CPP

// Recovered from om03.cpp: om03_init at 0x1d9de0.
#ifndef RECOVERED_om03_init_CPP
#define RECOVERED_om03_init_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;
class classWORLD_ROUTE;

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
    unsigned char _pad_0[12];
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pMat)[4][4],
                           float (*pOfs0)[4], float (*pOfs1)[4], float rad0, float rad1,
                           int hit_num, float time_div);
    HIT_WORK *get_hit_work_adr(int id);
};

class classLOCKON {
public:
    unsigned char _pad_0[12];
};

class classADJ_OBJ {
public:
    unsigned char _pad_0[0x84];
    void init(classWORK_CORE *pWork, int num, unsigned int attr);
    void work_set(float (*size)[4], float (*mat)[4][4], float (*offset)[4]);
};

class classMODEL {
public:
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR mRect_pos;        // +0x10
    unsigned char _pad_20[0x20];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x12];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[6];
    unsigned short mParts_num;      // +0x6a
    unsigned char _pad_6c[0x24];
    float (*mpMat)[4][4];           // +0x90
    unsigned char _pad_94[0x1c0 - 0x94];
    int set_parts_disp(classWORK_CORE *pWork);
    void parts_disp_change(int no, int flag);
};

int Om_explode_init(classMODEL *pMod, float *pBuf, unsigned int start, unsigned int end,
                    short dir0, short dir1, float spd, float grav, unsigned int flag);

struct OM03_FREE {
    float *mpBuf;                   // +0x0
    unsigned char _pad_4[4];
    unsigned char m8;               // +0x8
    unsigned char m9;               // +0x9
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
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel;              // +0x50
    unsigned char _pad_210[0x60];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj_obj;          // +0x280
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x7a];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0xac];
    classHIT mHit;                  // +0x430
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_448[0x76c - 0x448];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern "C" void lockon_init(classLOCKON *, classOBJ_MODEL *, int);
extern "C" void lockon_work_set(classLOCKON *, int, unsigned char, unsigned char, float (*)[4][4], float (*)[4], float);

extern classHEAP DAT_004bd6c0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classWORLD_ROUTE DAT_00526f50;
extern sceVu0FVECTOR DAT_00438120;
extern sceVu0FVECTOR DAT_00438130;
extern sceVu0FVECTOR DAT_00438100;
extern sceVu0FVECTOR DAT_00438110;
extern sceVu0FVECTOR DAT_004380a0;
extern sceVu0FVECTOR DAT_004380b0;
extern sceVu0FVECTOR DAT_004380c0;
extern sceVu0FVECTOR DAT_004380d0;
extern sceVu0FVECTOR DAT_004380e0;
extern sceVu0FVECTOR DAT_004380f0;

void area_rect_suspend_set(classWORLD_ROUTE *, int, int, float (*)[4], float *, float *);

void om03_init(classOM *pOm)
{
    OM03_FREE *pOf = (OM03_FREE *)pOm->mOm_free;
    classMODEL *pMod = &pOm->mModel;

    if (pOm->mpFree == 0) {
        return;
    }
    if (pOf->m8 == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree, pOm->mModel.mPos,
                                    pOm->mModel.mDir_y, DAT_00438120, DAT_00438130, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree + 1, pOm->mModel.mPos,
                                    pOm->mModel.mDir_y, DAT_00438120, DAT_00438130, 16, 0);
        pOf->m8 = 1;
    }
    pOf->m9 = 1;
    area_rect_suspend_set(&DAT_00526f50, 1, -1, &pOm->mModel.mRect_pos, DAT_00438100, DAT_00438110);
    pOf->mpBuf = (float *)DAT_004bd6c0.malloc(pMod->mParts_num << 7, 16);
    if (pOf->mpBuf == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    Om_explode_init(pMod, pOf->mpBuf, 2, pMod->mParts_num - 2, 0, 4095, 8.0f, -1.0f, 0x24800fb);
    pOm->mHit.init((classOBJ_MODEL *)pOm, 2);
    pOm->mHit.hit_work_set(0, 5, (int)pOm, pOm->mModel.mpMat, &DAT_004380a0, &DAT_004380b0, 100.0f, 100.0f, 5, 1.0f);
    pOm->mHit.hit_work_set(1, 5, (int)pOm, pOm->mModel.mpMat, &DAT_004380c0, &DAT_004380d0, 80.0f, 80.0f, 5, 1.0f);
    pOm->mHit.get_hit_work_adr(0)->mAttr = (unsigned long)0xa200000 << 32;
    pOm->mHit.get_hit_work_adr(1)->mAttr = (unsigned long)0xa200000 << 32;
    lockon_init(&pOm->mLockon, (classOBJ_MODEL *)pOm, 1);
    lockon_work_set(&pOm->mLockon, 0, 1, 0, 0, &pOm->mModel.mPos, 0.0f);
    pOm->mWeight = 1000;
    pOm->mAdj_obj.init((classWORK_CORE *)pOm, 1, 4130);
    pOm->mAdj_obj.work_set(&DAT_004380e0, 0, &DAT_004380f0);
    pOm->mFree0 = 0;
    if (pOm->mFree0 >= 3) {
        pOm->mModel.parts_disp_change(1, 21);
    } else {
        pOm->m4 = pOm->mFree0;
        pOm->mModel.set_parts_disp((classWORK_CORE *)pOm);
    }
    pOm->mLife_max = 1200;
    pOm->mLife = 1200;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
}

#endif

#endif
