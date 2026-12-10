// Recovered from om18.cpp: om18_init at 0x310990, 356 bytes.
// box setup: hit capsule, push-out box and collision box

// Recovered from om18.cpp: om18_init at 0x310990, 356 bytes.
// Sets up the om18 box: hides model part 21, registers an 80-radius hit
// capsule from 70 to 230 units up its matrix, sets up a 62.5 x 300 push-out
// box and adds its collision box once. Its weight is 10.

#ifndef RECOVERED_OM18_INIT_CPP
#define RECOVERED_OM18_INIT_CPP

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

struct OM18_FREE {
    unsigned char _pad_0[8];
    int mAdd_flag;                  // +0x8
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
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj_obj;          // +0x280
    unsigned char _pad_281[0x83];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x12a];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x33b];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern float DAT_00469ee0[4];
extern float DAT_00469ef0[4];
extern classADJ_SCR_MAN DAT_004c8a60;

void om18_init(classOM *pOm)
{
    classMODEL *pMod = &pOm->mModel;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pMod->parts_disp_change(0, 21);
    pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
    pOm->mHit.hit_work_set(0, 5, (int)pOm, pOm->mModel.mpWmat, (float (*)[4])DAT_00469ee0,
                           (float (*)[4])DAT_00469ef0, 80.0f, 80.0f, 3, 1.0f);
    pOm->mHit.get_hit_work_adr(0)->mAttr = (unsigned long)0xa100000 << 32;
    {
        sceVu0FVECTOR size = { 62.5f, 300.0f, 62.5f, 0.0f };
        pOm->mAdj_obj.init((classWORK_CORE *)pOm, 1, 12322);
        pOm->mAdj_obj.work_set(&size, 0, 0);
    }
    {
        OM18_FREE *pOf = (OM18_FREE *)pOm->mOm_free;
        sceVu0FVECTOR rad0 = { -62.5f, 0.0f, -62.5f, 1.0f };
        sceVu0FVECTOR rad1 = { 62.5f, 300.0f, 62.5f, 1.0f };

        if (pOf->mAdd_flag == 0) {
            DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12),
                                        pOm->mModel.mPos, pOm->mModel.mDir_y, rad0, rad1, 64, 0);
            pOf->mAdd_flag = 1;
        }
    }
    pOm->mWeight = 10;
}

#endif
