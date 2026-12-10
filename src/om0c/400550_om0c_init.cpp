// Recovered from om0c.cpp: om0c_init at 0x400550, 212 bytes.
// two local vector initializers

#ifndef RECOVERED_OM0C_INIT_CPP
#define RECOVERED_OM0C_INIT_CPP

#include "include/vu0.h"

class classWORK_CORE;
struct ADJ_SCR_PRIM_HANDLE;

class classADJ_SCR_MAN {
public:
    unsigned int * add_cube_model(classWORK_CORE * pParent, ADJ_SCR_PRIM_HANDLE * pHandle, float * pos, int rot, float * rad0, float * rad1, int type, int noadj_flag);
};

struct OM0C_CUBE {
    unsigned char _pad_0[8];
    unsigned char flag; // +0x8
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[120];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[444];
    short mTimer0; // +0x270
    unsigned char _pad_272[146];
    short mWeight; // +0x304
    unsigned char _pad_306[1126];
    char * mpFree; // +0x76c
    unsigned char _pad_770[16];
    OM0C_CUBE cube; // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;

void om0c_init(classOM * pOm)
{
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
    sceVu0FVECTOR rad0 = { -40.0f, 0.0f, -15.0f, 1.0f };
    sceVu0FVECTOR rad1 = { 40.0f, 40.0f, 15.0f, 1.0f };
    OM0C_CUBE * pCube = &pOm->cube;
    if (pCube->flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12), pOm->mPos, pOm->mb2, rad0, rad1, 0x42, 0);
        pCube->flag = 1;
    }
    pOm->mWeight = 10;
}

#endif
