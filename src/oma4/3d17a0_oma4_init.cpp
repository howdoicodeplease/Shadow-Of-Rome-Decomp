// Recovered from oma4.cpp: oma4_init at 0x3d17a0, 304 bytes.
// oma4 init: switch on id, event flag check, adj obj setup

#ifndef RECOVERED_OMA4_INIT_CPP
#define RECOVERED_OMA4_INIT_CPP

#include "include/vu0.h"

class classWORK_CORE;

class classADJ_OBJ {
public:
    void init(classWORK_CORE *pWork, int num, unsigned int attr);
    void work_set(float (*size)[4], float (*mat)[4][4], float (*offset)[4]);
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x8c];
    float (*mpWmat)[4][4];          // +0x90
    void parts_disp_change(int no, int flag);
};

struct OMA4_FREE {
    unsigned char _pad_0[6];
    unsigned char mType;            // +0x6
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x11];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel;              // +0x50
    unsigned char _pad_e4[0x18c];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj_obj;          // +0x280
    unsigned char _pad_281[0x83];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x47a];
    unsigned char mOm_free[32];     // +0x780
};

extern unsigned int DAT_00552230[];
extern float DAT_004854d0[][2][4];

static inline unsigned int oma4_flag_check(unsigned int no)
{
    unsigned int *p = &DAT_00552230[no >> 5];
    return *p & (1 << (no & 31));
}

void oma4_init(classOM *pOm)
{
    OMA4_FREE *pOf;
    classMODEL *pMod;

    pOf = (OMA4_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    switch (pOm->mId) {
    case 0xad:
        pOf->mType = 1;
        break;
    default:
        pOf->mType = 0;
        break;
    }
    if (oma4_flag_check(pOm->mFree0 + 70)) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 1;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pMod->mFlag |= 4;
    pMod->parts_disp_change(0, 21);
    pOm->mWeight = 200;
    pOm->mAdj_obj.init((classWORK_CORE *)pOm, 1, 12386);
    pOm->mAdj_obj.work_set(&DAT_004854d0[pOf->mType][0], pMod->mpWmat + 1, &DAT_004854d0[pOf->mType][1]);
}

#endif
