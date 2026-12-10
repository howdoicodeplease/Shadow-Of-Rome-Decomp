// Recovered from om06.cpp: om06_init at 0x1faa00, 336 bytes.
// pMod used only up to Om_explode_init; the final parts_disp_change/set_parts_disp calls go through pOm->mModel, which shortens pMod so pOm is coloured before it

// Recovered from om06.cpp: om06_init at 0x1faa00. Sets up the breakable
// object: allocates the explode work for its joints past the first two,
// adds one hit sphere chain along its first two joints, and shows the
// damage stage parts (stage 3 and up hides the base part).

#ifndef RECOVERED_OM06_INIT_CPP
#define RECOVERED_OM06_INIT_CPP

#include "include/vu0.h"

class classWORK_CORE;
class classOBJ_MODEL;

struct HIT_WORK;

class classHIT {
public:
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pOfs0)[4], float (*pOfs1)[4],
                           float rad0, float rad1, int hit_num, float time_div);
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x00
    unsigned char _pad_4[0x66];
    unsigned short mJnt_num;        // +0x6a
    unsigned char _pad_6c[0x24];
    float (*mpWmat)[4][4];          // +0x90
    unsigned char _pad_94[0x1c];
    void set_parts_disp(classWORK_CORE *pWork);
    void parts_disp_change(int no, int ctrl);
};

struct OM06_FREE {
    unsigned char _pad_0[4];
    short m4;                       // +0x4
    unsigned char _pad_6[2];
    float *pWork;                   // +0x8
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;            // +0x04
    unsigned char _pad_5[0xf];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel;              // +0x50
    unsigned char _pad_100[0x170];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x92];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x12a];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x34f];
    unsigned char mOm_free[32];     // +0x780
};

class classHEAP {
public:
    unsigned int malloc(unsigned int, int);
};

extern classHEAP DAT_004bd6c0;

void Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);

extern "C" void om06_init(classOM *pOm);

void om06_init(classOM *pOm)
{
    classMODEL *pMod;
    OM06_FREE *pOf;

    pOf = (OM06_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pOf->pWork = (float *)DAT_004bd6c0.malloc(pOm->mModel.mJnt_num << 7, 16);
    if (pOf->pWork == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    Om_explode_init(pMod, pOf->pWork, 2, pMod->mJnt_num - 2, 0, 0xfff, 10.0f, -1.0f, 0x4000f3);
    pOm->mHit.init((classOBJ_MODEL *)pOm, 1);
    pOm->mHit.hit_work_set(0, 5, (int)pOm, &pOm->mModel.mpWmat[0][3], &pOm->mModel.mpWmat[1][3],
                           200.0f, 200.0f, 3, 1.0f);
    pOm->mWeight = 1000;
    pOm->mFree0 = 0;
    pOf->m4 = 0;
    if (pOm->mFree0 >= 3) {
        pOm->mModel.parts_disp_change(1, 21);
    } else {
        pOm->mKind = pOm->mFree0;
        pOm->mModel.set_parts_disp((classWORK_CORE *)pOm);
    }
}

#endif
