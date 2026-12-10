// Recovered from om53.cpp: om53_init at 0x3cb3d0, 796 bytes.
// small clean C

// om53_init  0x3cb3d0  (796 bytes)
// Set-up of om53: needs its data block (else goes straight to state 2).
// Builds four hit capsules spaced 50 units apart along x (their end points
// are written to the shared point table), four lock-on points with their
// own hit spheres, the collision box, and sets weight 1000 and 100 life.

#ifndef RECOVERED_OM53_INIT_CPP
#define RECOVERED_OM53_INIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;
struct ADJ_OBJ_WORK;

class classMODEL {
public:
    unsigned int mAttr;             // +0x0
    unsigned char _pad_4[0x8c];
    float (*mpMat)[4][4];           // +0x90
};

struct HIT_WORK {
    unsigned char be_flag;          // +0x0
    unsigned char _pad_1[0x67];
    unsigned short m68;             // +0x68
    unsigned char _pad_6a[2];
    short m6c;                      // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[8];
    unsigned char m80;              // +0x80
    unsigned char _pad_81[0x2f];
    unsigned long mb0;              // +0xb0
};

class classHIT {
public:
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pMat)[4][4], float (*pPos0)[4], float (*pPos1)[4], float rad0, float rad1, int hit_num, float time_div);
    HIT_WORK *get_hit_work_adr(int);
};

struct LOCKON_WORK;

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

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_e4[0x280 - 0xe4];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0x83];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x7a];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0xac];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xb];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x32f];
    void *mpFree;                   // +0x76c
};

// Hit capsule end points, two per capsule.
extern sceVu0FVECTOR DAT_005675c0[8];
extern sceVu0FVECTOR DAT_00484fd0[4];
extern sceVu0FVECTOR DAT_00485010;
extern sceVu0FVECTOR DAT_00485020;
extern unsigned char DAT_004be304;
extern unsigned short DAT_004b18a8[] __attribute__((section(".sdata")));

void om53_init(classOM *pOm)
{
    classMODEL *pMod;
    unsigned int i;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pMod = &pOm->mModel;
    pOm->mRno3 = 0;
    pMod->mAttr |= 0x800;
    if (!pOm->mpFree) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pOm->mHit.init((classOBJ_MODEL *)pOm, 8);
    for (i = 0; i < 4; i++) {
        float x = -75.0f + 50.0f * i;

        DAT_005675c0[i << 1][0] = x;
        DAT_005675c0[i << 1][1] = 60.0f;
        DAT_005675c0[i << 1][2] = -75.0f;
        DAT_005675c0[i << 1][3] = 1.0f;
        DAT_005675c0[(i << 1) + 1][0] = x;
        DAT_005675c0[(i << 1) + 1][1] = 60.0f;
        DAT_005675c0[(i << 1) + 1][2] = 75.0f;
        DAT_005675c0[(i << 1) + 1][3] = 1.0f;
        pOm->mHit.hit_work_set(i, 4, (int)pOm, pMod->mpMat + 1, &DAT_005675c0[i << 1], &DAT_005675c0[(i << 1) + 1], 75.0f, 75.0f, 4, 1.0f);
        pOm->mHit.get_hit_work_adr(i)->mAttr = 0x0000038031000040UL;
        pOm->mHit.get_hit_work_adr(i)->m68 = DAT_004b18a8[DAT_004be304];
        pOm->mHit.get_hit_work_adr(i)->m6c = 1000;
        pOm->mHit.get_hit_work_adr(i)->m80 = 8;
        pOm->mHit.get_hit_work_adr(i)->mb0 = 1;
    }
    for (i = 0; i < 4; i++) {
        pOm->mHit.get_hit_work_adr(i)->be_flag = 0;
    }
    pOm->mLockon.init((classOBJ_MODEL *)pOm, 4);
    for (i = 0; i < 4; i++) {
        pOm->mHit.hit_work_set(i + 4, 5, (int)pOm, pMod->mpMat, &DAT_00484fd0[i], &DAT_00484fd0[i], 50.0f, 50.0f, 1, 1.0f);
        pOm->mHit.get_hit_work_adr(i + 4)->mAttr = 0x0a10000000000000UL;
        pOm->mLockon.lockon_work_set(i, 1, 0, pMod->mpMat + (i + 2), 0, 150.0f);
    }
    pOm->mAdj.init((classWORK_CORE *)pOm, 1, 0x3062);
    pOm->mAdj.work_set(&DAT_00485010, pMod->mpMat + 1, &DAT_00485020);
    pOm->mWeight = 1000;
    pOm->mLife_max = 100;
    pOm->mLife = 100;
}

#endif
