// Recovered from omc2.cpp: omc2_init at 0x3f55f0, 364 bytes.
// big10 clean C

// Recovered from omc2.cpp: omc2_init at 0x3f55f0.
// Adds two collision cubes on joint matrix 3 and a 100/140-radius hit
// capsule on joint matrix 1 that hits for 600 damage, 500 power.

#ifndef RECOVERED_OMC2_INIT_CPP
#define RECOVERED_OMC2_INIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x67];
    short mDamage;                  // +0x68
    unsigned char _pad_6a[2];
    short mPower;                   // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[8];
    unsigned char mHit_type;        // +0x80
};

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float (*pMat)[4][4], float *rad0, float *rad1, int type,
                                 int noadj_flag);
};

class classHIT {
public:
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pMat)[4][4], float (*pOfs0)[4], float (*pOfs1)[4], float rad0, float rad1, int hit_num, float time_div);
    HIT_WORK *get_hit_work_adr(int id);
};

class classMODEL {
public:
    unsigned char _pad_0[0x90];
    float (*mpWmat)[4][4];          // +0x90
    unsigned char _pad_94[0x1c];
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_100[0x330];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xe3];
    classOM *mpParent;              // +0x514
    unsigned char _pad_518[0x254];
    char *mpFree;                   // +0x76c
};

extern float DAT_00494150[4];
extern float DAT_00494160[4];
extern float DAT_00494170[4];
extern float DAT_00494180[4];
extern float DAT_00494190[4];
extern float DAT_004941a0[4];
extern classADJ_SCR_MAN DAT_004c8a60;

void omc2_init(classOM *pOm)
{
    char *pFree = pOm->mpFree;

    DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pFree,
                                pOm->mModel.mpWmat + 3, DAT_00494150, DAT_00494160, 0, 0);
    DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pFree + 12),
                                pOm->mModel.mpWmat + 3, DAT_00494170, DAT_00494180, 0, 0);
    pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
    pOm->mHit.hit_work_set(0, 4, (int)pOm->mpParent, pOm->mModel.mpWmat + 1, (float (*)[4])DAT_00494190,
                           (float (*)[4])DAT_004941a0, 100.0f, 140.0f, 6, 3.0f);
    pOm->mHit.get_hit_work_adr(0)->mAttr = ((unsigned long)260 << 32) | 8;
    pOm->mHit.get_hit_work_adr(0)->mDamage = 600;
    pOm->mHit.get_hit_work_adr(0)->mPower = 500;
    pOm->mHit.get_hit_work_adr(0)->mHit_type = 5;
    pOm->mHit.get_hit_work_adr(0)->mFlag = 0;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
}

#endif
