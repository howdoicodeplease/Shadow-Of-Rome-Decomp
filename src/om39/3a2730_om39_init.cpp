// Recovered from om39.cpp: om39_init at 0x3a2730, 360 bytes.
// big10 clean C

// Recovered from om39.cpp: om39_init at 0x3a2730.
// Sets up om39: hides model part 21, registers a 67.5-radius hit capsule
// and a lock-on point on its matrix, sets up its push-out box, weight 1000
// and both reach values 1100. Outside area 245 it is also flagged 0x40000.

#ifndef RECOVERED_OM39_INIT_CPP
#define RECOVERED_OM39_INIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;

struct HIT_WORK {
    unsigned char _pad_0[0x70];
    unsigned long mAttr;            // +0x70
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

class classLOCKON {
public:
    void init(classOBJ_MODEL *pParent, int work_num);
    void lockon_work_set(int id, unsigned char type, unsigned char jnt, float (*pMat)[4][4], float (*pOfs)[4], float rad);
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x8c];
    float (*mpWmat)[4][4];          // +0x90
    unsigned char _pad_94[0x1c];
    void parts_disp_change(int no, int ctrl);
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
    unsigned char _pad_431[0xb];
    classLOCKON mLockon;            // +0x43c
};

extern float DAT_004831f0[4];
extern float DAT_00483200[4];
extern float DAT_00483210[4];
extern float DAT_00483220[4];
extern float DAT_0055fcc0[4];
extern unsigned short DAT_004be2e8;

void om39_init(classOM *pOm)
{
    classMODEL *pMod = &pOm->mModel;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pMod->parts_disp_change(0, 21);
    pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
    pOm->mHit.hit_work_set(0, 5, (int)pOm, pMod->mpWmat, (float (*)[4])DAT_004831f0,
                           (float (*)[4])DAT_00483200, 67.5f, 67.5f, 3, 1.0f);
    pOm->mHit.get_hit_work_adr(0)->mAttr = (unsigned long)0xa200000 << 32;
    pOm->mLockon.init((classOBJ_MODEL *)pOm, 1);
    pOm->mLockon.lockon_work_set(0, 1, 0, pMod->mpWmat, (float (*)[4])DAT_00483210, 200.0f);
    pOm->mAdj_obj.init((classWORK_CORE *)pOm, 1, 12576);
    pOm->mAdj_obj.work_set((float (*)[4])DAT_00483220, 0, (float (*)[4])DAT_0055fcc0);
    pOm->mWeight = 1000;
    pOm->mReach0 = 1100;
    pOm->mReach1 = 1100;
    if (DAT_004be2e8 != 245) {
        pMod->mFlag |= 0x40000;
    }
}

#endif
