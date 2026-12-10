// Recovered from om10.cpp: om10_init at 0x2f12a0, 536 bytes.
// om10 init

// Recovered from om10.cpp: om10_init at 0x2f12a0, 536 bytes.
// Sets up object 10 (a breakable tree): adds its collision box once, allocates
// its explosion buffer (128 bytes per part, stopping in state 2 if that
// fails), prepares the explosion, registers its hit sphere and push-out box,
// and gives it weight 100 and 3 hit points.

#ifndef RECOVERED_OM10_INIT_CPP
#define RECOVERED_OM10_INIT_CPP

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
};

int Om_explode_init(classMODEL *pMod, float *pBuf, unsigned int start, unsigned int end,
                    short dir0, short dir1, float spd, float grav, unsigned int flag);

struct OM10_FREE {
    float *mpBuf;                   // +0x0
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
    unsigned char _pad_18[3];
    unsigned char mFree3;           // +0x1b
    unsigned char _pad_1c[0x34];
    classMODEL mModel;              // +0x50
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
    unsigned char _pad_431[0x33b];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classHEAP DAT_004bd6c0;
extern classADJ_SCR_MAN DAT_004c8a60;

void om10_init(classOM *pOm)
{
    OM10_FREE *pOf = (OM10_FREE *)pOm->mOm_free;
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
    {
        sceVu0FVECTOR scr_ofs0 = { -250.0f, -100.0f, -25.0f, 1.0f };
        sceVu0FVECTOR scr_ofs1 = { 250.0f, 50.0f, 25.0f, 1.0f };

        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree, (float *)((char *)pOm + 0x90),
                                    *(short *)((char *)pOm + 0xb2), scr_ofs0, scr_ofs1, 0, 16);
    }
    pOm->mFree3 = 1;
    pOf->mpBuf = (float *)DAT_004bd6c0.malloc(pMod->mParts_num << 7, 16);
    if (pOf->mpBuf == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    Om_explode_init(pMod, pOf->mpBuf, 1, pMod->mParts_num - 1, 0, 4095, 9.0f, -1.5f, 0x14400fb);
    pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
    {
        static sceVu0FVECTOR rad1 = { -125.0f, 0.0f, 0.0f, 1.0f };
        static sceVu0FVECTOR rad0 = { 125.0f, 0.0f, 0.0f, 1.0f };

        pOm->mHit.hit_work_set(0, 5, (int)pOm, pMod->mpMat, &rad1, &rad0, 50.0f, 50.0f, 3, 1.0f);
    }
    pOm->mHit.get_hit_work_adr(0)->mAttr = (unsigned long)0xa200000 << 32;
    pOm->m4 = 0;
    pMod->set_parts_disp((classWORK_CORE *)pOm);
    {
        sceVu0FVECTOR obj_size = { 250.0f, 100.0f, 37.0f, 0.0f };
        sceVu0FVECTOR obj_ofs = { 0.0f, -50.0f, 0.0f, 0.0f };

        pOm->mAdj_obj.init((classWORK_CORE *)pOm, 1, 4194);
        pOm->mAdj_obj.work_set(&obj_size, 0, &obj_ofs);
    }
    pOm->mWeight = 100;
    pOm->mLife_max = 3;
    pOm->mLife = 3;
}

#endif
