// Recovered from om3d.cpp: om3d_wep_set at 0x3ac690, 360 bytes.
// group3 clean C

#ifndef RECOVERED_OM3D_WEP_SET_CPP
#define RECOVERED_OM3D_WEP_SET_CPP

// om3d_wep_set at 0x3ac690 (om3d.cpp).

#include "include/vu0.h"

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;             // +0x30
    unsigned char _pad_40[0xe0 - 0x40];
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x10];
    unsigned char m10;              // +0x10
    unsigned char _pad_11[7];
    unsigned char m18;              // +0x18
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x390 - 0x1a];
    float m390[4];                  // +0x390
    short m3a0;                     // +0x3a0
    short m3a2;                     // +0x3a2
};

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x62 - 0x50];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x80 - 0x64];
    _JNT_WK *mpJnt;                 // +0x80
};

struct OM3D_FREE {
    classOBJ_MODEL *mpObj;          // +0x00
    classOBJ_MODEL *mpNew;          // +0x04
    classOBJ_MODEL *mpHolder;       // +0x08
    unsigned char _pad_c;
    unsigned char m0d;              // +0x0d
    unsigned char mTimer;           // +0x0e
};

class classOM {
public:
    unsigned char _pad_0[0x19];
    unsigned char mFree0;           // +0x19
    unsigned char _pad_1a[0x50 - 0x1a];
    classMODEL mModel;              // +0x50
    unsigned char _pad_e0[0x780 - 0xe0];
    OM3D_FREE mFree;                // +0x780
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int, unsigned int, unsigned int, unsigned int);
};

extern classWORK_MAN DAT_004e69e0;

int om3d_wep_set(classOM *pOm)
{
    OM3D_FREE *pOf = &pOm->mFree;
    _JNT_WK *pJnt = pOm->mModel.mpJnt;

    if (pOm->mFree0 < 7 || pOm->mFree0 > 9) {
        pOf->m0d = 0;
        if ((pOf->mpObj = DAT_004e69e0.malloc(2, 15, 0, 0)) == 0) {
            return 0;
        }
        pOf->mpObj->m18 = 1;
        pOf->mpObj->m10 = 0;
        if (pOm->mFree0 == 255) {
            pOf->mpObj->m19 = 0;
        } else {
            pOf->mpObj->m19 = pOm->mFree0;
        }
    } else {
        pOf->m0d = 1;
        if ((pOf->mpHolder = DAT_004e69e0.malloc(4, pOm->mFree0, 0, 0)) == 0) {
            return 0;
        }
        pOf->mpObj = pOf->mpHolder;
        pOf->mpObj->m18 = 11;
        pOf->mpObj->m19 = 0;
    }
    pOf->mpObj->m390[0] = pOm->mModel.mPos[0];
    pOf->mpObj->m390[1] = -350.0f + pOm->mModel.mPos[1];
    pOf->mpObj->m390[2] = pOm->mModel.mPos[2];
    pOf->mpObj->m3a2 = pOm->mModel.mDir_y;
    pJnt[1].mPos[1] = -350.0f + pOm->mModel.mPos[1];
    return 1;
}

#endif
