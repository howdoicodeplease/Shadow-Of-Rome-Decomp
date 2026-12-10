// Recovered from om5f.cpp: om5f_set_scr at 0x3e55c0, 1192 bytes.
// fable2 clean C

// Recovered from om5f.cpp: om5f_set_scr at 0x3e55c0, 1192 bytes.
// om5f_set_scr: adds the collision boxes of object 5f (the breakable door)
// to the two scenery managers for one of its four states: 0 closed,
// 1 broken, 2 opened, 3 broken and placed at init. Does nothing when the
// boxes are already in.

#ifndef RECOVERED_OM5F_SET_SCR_CPP
#define RECOVERED_OM5F_SET_SCR_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classOM;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

struct classMODEL {
    unsigned char _pad_0[0x90];
    sceVu0FMATRIX * mpMat;          // +0x90
};

struct OM5F_FREE {
    unsigned char _pad_0[0x10];
    int mAdd_flag;                  // +0x10
    unsigned char mNum0;            // +0x14
    unsigned char mNum1;            // +0x15
};

class classOM {
public:
    unsigned char _pad_0[0x50];
    classMODEL mModel;              // +0x50
    unsigned char _pad_e4[0x76c - 0xe4];
    ADJ_SCR_PRIM_HANDLE * mpFree;   // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    unsigned char mFree[0x80];      // +0x780
};

extern int DAT_004c8ad0;
extern int DAT_004c8a60;
extern sceVu0FVECTOR DAT_00488890[];

extern "C" unsigned int * add_cube_model(classADJ_SCR_MAN *, classOM *, ADJ_SCR_PRIM_HANDLE *, float (*)[4], float *, float *, int, int);

void om5f_set_scr(classOM * pOm, unsigned char no)
{
    OM5F_FREE * pOf = (OM5F_FREE *)pOm->mFree;
    classMODEL * pMod = &pOm->mModel;

    if (pOf->mAdd_flag) {
        return;
    }
    switch (no) {
    case 0:
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8ad0, pOm, &pOm->mpFree[0], pMod->mpMat[1], DAT_00488890[0], DAT_00488890[1], 16, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8ad0, pOm, &pOm->mpFree[1], pMod->mpMat[1], DAT_00488890[2], DAT_00488890[3], 16, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8ad0, pOm, &pOm->mpFree[2], pMod->mpMat[1], DAT_00488890[4], DAT_00488890[5], 16, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8ad0, pOm, &pOm->mpFree[3], pMod->mpMat[2], DAT_00488890[6], DAT_00488890[7], 16, 0);
        pOf->mNum0 = 4;
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, &pOm->mpFree[4], pMod->mpMat[1], DAT_00488890[8], DAT_00488890[9], 0, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, &pOm->mpFree[5], pMod->mpMat[2], DAT_00488890[14], DAT_00488890[15], 0, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, &pOm->mpFree[6], pMod->mpMat[1], DAT_00488890[10], DAT_00488890[11], 0, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, &pOm->mpFree[7], pMod->mpMat[1], DAT_00488890[12], DAT_00488890[13], 0, 0);
        pOf->mNum1 = 4;
        break;
    case 1:
        pOf->mNum0 = 0;
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, &pOm->mpFree[0], pMod->mpMat[1], DAT_00488890[20], DAT_00488890[21], 0, 0);
        pOf->mNum1 = 1;
        break;
    case 2:
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8ad0, pOm, &pOm->mpFree[0], pMod->mpMat[1], DAT_00488890[0], DAT_00488890[1], 16, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8ad0, pOm, &pOm->mpFree[1], pMod->mpMat[1], DAT_00488890[2], DAT_00488890[3], 16, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8ad0, pOm, &pOm->mpFree[2], pMod->mpMat[1], DAT_00488890[4], DAT_00488890[5], 16, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8ad0, pOm, &pOm->mpFree[3], pMod->mpMat[2], DAT_00488890[6], DAT_00488890[7], 16, 0);
        pOf->mNum0 = 4;
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, &pOm->mpFree[4], pMod->mpMat[1], DAT_00488890[8], DAT_00488890[9], 0, 32);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, &pOm->mpFree[5], pMod->mpMat[2], DAT_00488890[14], DAT_00488890[15], 0, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, &pOm->mpFree[6], pMod->mpMat[1], DAT_00488890[16], DAT_00488890[17], 32, 0);
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, &pOm->mpFree[7], pMod->mpMat[1], DAT_00488890[18], DAT_00488890[19], 32, 0);
        pOf->mNum1 = 4;
        break;
    case 3:
        pOf->mNum0 = 0;
        add_cube_model((classADJ_SCR_MAN *)&DAT_004c8a60, pOm, &pOm->mpFree[0], pMod->mpMat[0], DAT_00488890[22], DAT_00488890[23], 0, 0);
        pOf->mNum1 = 1;
        break;
    }
    pOf->mAdd_flag = 1;
}

#endif
