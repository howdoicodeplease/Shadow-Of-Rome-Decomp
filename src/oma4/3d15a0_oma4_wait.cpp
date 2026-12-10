// Recovered from oma4.cpp: oma4_wait at 0x3d15a0, 388 bytes.
// big10 clean C

// Recovered from oma4.cpp: oma4_wait at 0x3d15a0.
// Object a4 waiting: adds its collision boxes (sized by type) once, then
// switches to state 1/1/1 on event flag mFree0 + 70, or to the fall state
// 1/1/2 on event flag mFree0 + 74, removing the boxes.

#ifndef RECOVERED_OMA4_WAIT_CPP
#define RECOVERED_OMA4_WAIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classEFFECT;
class classWORK_CORE;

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

struct _JNT_WK {
    sceVu0FMATRIX mMat;             // +0x0
    unsigned char _pad_40[0xa0];
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x3c];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x12];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x1c];
    _JNT_WK *mpJnt;                 // +0x80
};

struct OMA4_FREE {
    unsigned char _pad_0[4];
    unsigned char mAdd_flag;        // +0x4
    unsigned char _pad_5;
    unsigned char mType;            // +0x6
};

struct OMA4_TYPE {
    sceVu0FVECTOR mRad0;            // +0x00
    sceVu0FVECTOR mRad1;            // +0x10
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel;              // +0x50
    unsigned char _pad_e0[0x164];
    float mSpd_y;                   // +0x244
    unsigned char _pad_248[0x28];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x4fa];
    char *mpFree;                   // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern OMA4_TYPE DAT_00485490[];
extern unsigned int DAT_00552230[];

static inline unsigned int oma4_flag_check(unsigned int no)
{
    unsigned int *p = &DAT_00552230[no >> 5];
    return *p & (1 << (no & 31));
}

static inline void oma4_adj_add(classOM *pOm)
{
    OMA4_FREE *pOf = (OMA4_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree,
                                    pOm->mModel.mPos, pOm->mModel.mDir_y,
                                    DAT_00485490[pOf->mType].mRad0, DAT_00485490[pOf->mType].mRad1, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12),
                                    pOm->mModel.mPos, pOm->mModel.mDir_y,
                                    DAT_00485490[pOf->mType].mRad0, DAT_00485490[pOf->mType].mRad1, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

static inline void oma4_adj_remove(classOM *pOm)
{
    OMA4_FREE *pOf = (OMA4_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag != 0 && pOm->mpFree != 0) {
        DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpFree);
        DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)(pOm->mpFree + 12));
        pOf->mAdd_flag = 0;
    }
}

void oma4_wait(classOM *pOm)
{
    oma4_adj_add(pOm);
    if (oma4_flag_check(pOm->mFree0 + 70)) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 1;
        pOm->mRno3 = 0;
    } else if (oma4_flag_check(pOm->mFree0 + 74)) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 2;
        pOm->mRno3 = 0;
        oma4_adj_remove(pOm);
    }
}

#endif
