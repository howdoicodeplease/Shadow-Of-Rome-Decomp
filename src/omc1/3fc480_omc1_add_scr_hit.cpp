// Recovered from omc1.cpp: omc1_add_scr_hit at 0x3fc480, 252 bytes.
// omc1_add_scr_hit

#ifndef RECOVERED_OMC1_ADD_SCR_HIT_CPP
#define RECOVERED_OMC1_ADD_SCR_HIT_CPP

// omc1_add_scr_hit at 0x3fc480 (252 bytes, omc1.cpp).

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classWORK_CORE;

struct ADJ_SCR_PRIM_HANDLE {
    int mActive;
};

struct OMC1_FREE {
    ADJ_SCR_PRIM_HANDLE * mpHandle; // +0x0
};

class classOM {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir;                // +0xb2
    unsigned char _pad_b4[0x780 - 0xb4];
    OMC1_FREE mFree;           // +0x780
};

extern unsigned char DAT_004c8ad0[];

extern "C" void remove_add_model(classADJ_SCR_MAN *, ADJ_SCR_PRIM_HANDLE *);
extern "C" unsigned int * add_cube_model(classADJ_SCR_MAN *, classWORK_CORE *, ADJ_SCR_PRIM_HANDLE *, float *, int, float *, float *, int, int);

#define OM_HANDLE(p) (*(ADJ_SCR_PRIM_HANDLE **)((char *)(p) + 0x76c))

int omc1_add_scr_hit(classOM * pOm, unsigned char type)
{
    OMC1_FREE * pOf;
    sceVu0FVECTOR rad0;
    sceVu0FVECTOR rad1;
    sceVu0FVECTOR center;

    pOf = &pOm->mFree;
    switch (type) {
    case 0:
        if (pOf->mpHandle && pOf->mpHandle->mActive) {
            remove_add_model((classADJ_SCR_MAN *)DAT_004c8ad0, pOf->mpHandle);
            pOf->mpHandle = 0;
        }
        break;
    case 1:
        center[0] = pOm->mPos[0];
        center[1] = pOm->mPos[1];
        center[2] = pOm->mPos[2];
        center[3] = 1.0f;
        rad0[0] = -20.0f;
        rad0[1] = 0.0f;
        rad0[2] = -2.0f;
        rad0[3] = 1.0f;
        rad1[0] = 20.0f;
        rad1[1] = 40.0f;
        rad1[2] = 20.0f;
        rad1[3] = 1.0f;
        if (OM_HANDLE(pOm)) {
            pOf->mpHandle = OM_HANDLE(pOm);
            add_cube_model((classADJ_SCR_MAN *)DAT_004c8ad0, (classWORK_CORE *)pOm, pOf->mpHandle, center, pOm->mDir, rad0, rad1, 17, 0);
        }
        break;
    }
    return 0;
}

#endif
