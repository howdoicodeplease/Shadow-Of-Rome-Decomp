// Recovered from om00.cpp: om00_add_scr_hit at 0x1cc150, 892 bytes.
// small clean C

// om00_add_scr_hit at 0x1cc150, 892 bytes.

#ifndef RECOVERED_OM00_ADD_SCR_HIT_CPP
#define RECOVERED_OM00_ADD_SCR_HIT_CPP

#include "include/vu0.h"

class classWORK_CORE;
struct ADJ_SCR_PRIM_HANDLE;
struct _JNT_WK;

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *);
    unsigned int *add_cube_model(classWORK_CORE *, ADJ_SCR_PRIM_HANDLE *, float *, int, float *, float *, int, int);
    unsigned int *add_cube_model(classWORK_CORE *, ADJ_SCR_PRIM_HANDLE *, float (*)[4], float *, float *, int, int);
};

struct OM00_FREE {
    unsigned char mType; // +0x0
    unsigned char _pad_1[0xb];
    ADJ_SCR_PRIM_HANDLE *mpHandle[3]; // +0xc
};

class classOM {
public:
    unsigned char _pad_0[0x90];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0x12];
    short mb2; // +0xb2
    unsigned char _pad_b4[0x1c];
    _JNT_WK *mpJnt; // +0xd0
    unsigned char _pad_d4[0xc];
    float (*mpMtx)[4]; // +0xe0
    unsigned char _pad_e4[0x69c];
    OM00_FREE mFree; // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern void Om_jnt_make_matrix(_JNT_WK *);

int om00_add_scr_hit(classOM *pOm, unsigned char type)
{
    _JNT_WK *pJnt;
    OM00_FREE *pOf;
    sceVu0FVECTOR rad0;
    sceVu0FVECTOR rad1;
    sceVu0FVECTOR center;
    unsigned char type_old;

    pJnt = pOm->mpJnt;
    pOf = &pOm->mFree;
    type_old = pOf->mType;
    switch (type_old) {
    case 0:
        break;
    case 1:
        DAT_004c8a60.remove_add_model(pOf->mpHandle[0]);
        DAT_004c8a60.remove_add_model(pOf->mpHandle[1]);
        break;
    case 2:
        DAT_004c8a60.remove_add_model(pOf->mpHandle[0]);
        DAT_004c8a60.remove_add_model(pOf->mpHandle[1]);
        DAT_004c8a60.remove_add_model(pOf->mpHandle[2]);
        break;
    }
    pOf->mType = type;
    switch (pOf->mType) {
    case 0:
        break;
    case 1:
        center[0] = pOm->mPos[0];
        center[1] = pOm->mPos[1];
        center[2] = pOm->mPos[2];
        center[3] = 1.0f;
        rad0[0] = -280.0f;
        rad0[1] = 0.0f;
        rad0[2] = 20.0f;
        rad0[3] = 1.0f;
        rad1[0] = 280.0f;
        rad1[1] = 50.0f;
        rad1[2] = 30.0f;
        rad1[3] = 1.0f;
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOf->mpHandle[0], center, pOm->mb2, rad0, rad1, 1, 0);
        rad0[0] = -280.0f;
        rad0[1] = 0.0f;
        rad0[2] = 530.0f;
        rad0[3] = 1.0f;
        rad1[0] = 280.0f;
        rad1[1] = 50.0f;
        rad1[2] = 540.0f;
        rad1[3] = 1.0f;
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOf->mpHandle[1], center, pOm->mb2, rad0, rad1, 1, 0);
        break;
    case 2:
        Om_jnt_make_matrix(pJnt);
        rad0[0] = -65.1f;
        rad0[1] = 25.0f;
        rad0[2] = -50.0f;
        rad0[3] = 1.0f;
        rad1[0] = -65.0f;
        rad1[1] = 550.0f;
        rad1[2] = 0.0f;
        rad1[3] = 1.0f;
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOf->mpHandle[0], pOm->mpMtx, rad0, rad1, 1, 0);
        rad0[0] = 65.0f;
        rad0[1] = 25.0f;
        rad0[2] = -50.0f;
        rad0[3] = 1.0f;
        rad1[0] = 65.1f;
        rad1[1] = 550.0f;
        rad1[2] = 0.0f;
        rad1[3] = 1.0f;
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOf->mpHandle[1], pOm->mpMtx, rad0, rad1, 1, 0);
        rad0[0] = -65.0f;
        rad0[1] = 25.0f;
        rad0[2] = 0.0f;
        rad0[3] = 1.0f;
        rad1[0] = 65.0f;
        rad1[1] = 550.0f;
        rad1[2] = 10.0f;
        rad1[3] = 1.0f;
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOf->mpHandle[2], pOm->mpMtx, rad0, rad1, 0, 0);
        break;
    }
    return type_old;
}

#endif
