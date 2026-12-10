// Recovered from om56.cpp: om56_wait at 0x3cffa0, 368 bytes.
// switch object waits to be pressed

// Recovered from om56.cpp: om56_wait at 0x3cffa0, 368 bytes.
// Object 56 waits on its switch: it adds its collision and push-out boxes
// once, and when the switch is pressed it records who pressed it (and the
// presser's grip kind), marks its linked object, drops both boxes and moves
// to state (1, 1, 1).  Its joint matrices are rebuilt every frame.

#ifndef RECOVERED_OM56_WAIT_CPP
#define RECOVERED_OM56_WAIT_CPP

#include "include/vu0.h"

class classWORK_CORE;
class _JNT_WK;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x448];
    unsigned long m448;             // +0x448
};

struct OM_LINK {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

struct OM56_FREE {
    unsigned char _pad_0[4];
    OM_LINK *mpLink;                // +0x4
    unsigned char _pad_8[4];
    classCHARACTER *mpChr;          // +0xc
    unsigned char mAdd_flag;        // +0x10
    unsigned char mKind;            // +0x11
};

class classMODEL {
public:
    unsigned char _pad_0[0xe0];
    char mJnt[1];                   // +0xe0
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[2];
    unsigned char mFree2;           // +0x1a
    unsigned char mFree3;           // +0x1b
    unsigned char _pad_1c[0x74];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x1c];
    classMODEL *mpModel;            // +0xd0
    unsigned char _pad_d4[0x5a1 - 0xd4];
    unsigned char mSw_flag;         // +0x5a1
    unsigned char _pad_5a2[2];
    classCHARACTER *mpSw_chr;       // +0x5a4
    unsigned char _pad_5a8[0x76c - 0x5a8];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;

void Om_jnt_make_matrix(_JNT_WK *p);

static inline void om56_adj_remove(classOM *pOm)
{
    OM56_FREE *pOf = (OM56_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag != 0 && pOm->mpFree != 0) {
        DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpFree);
        DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12));
        pOf->mAdd_flag = 0;
    }
}

void om56_wait(classOM *pOm)
{
    OM56_FREE *pOf = (OM56_FREE *)pOm->mOm_free;
    _JNT_WK *pJnt = (_JNT_WK *)pOm->mpModel->mJnt;
    sceVu0FVECTOR rad0 = { -25.0f, 0.0f, -25.0f, 1.0f };
    sceVu0FVECTOR rad1 = { 25.0f, 30.0f, 25.0f, 1.0f };

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree,
                                    pOm->mPos, pOm->mDir_y, rad0, rad1, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12),
                                    pOm->mPos, pOm->mDir_y, rad0, rad1, 16, 0);
        pOf->mAdd_flag = 1;
    }
    pOm->mFree2 = 0;
    if (pOm->mSw_flag & 1) {
        pOm->mFree2 = 1;
        pOm->mFree3 = 0;
        pOf->mpChr = pOm->mpSw_chr;
        pOf->mKind = pOf->mpChr->m448 & 7;
        if (pOf->mpLink != 0)
            pOf->mpLink->mFlag |= 2;
        om56_adj_remove(pOm);
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 1;
        pOm->mRno3 = 0;
    }
    Om_jnt_make_matrix(pJnt);
}

#endif
