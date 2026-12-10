// Recovered from om3d.cpp: om3d_wep_rise at 0x3ac520, 364 bytes.
// small thread clean C

#ifndef RECOVERED_OM3D_WEP_RISE_CPP
#define RECOVERED_OM3D_WEP_RISE_CPP

// om3d_wep_rise  0x3ac520  (364 bytes)  from om3d.cpp
// Raises the dropped weapon's joint toward the object's height.  Once it
// gets there the rise is over (returns 0).  While a holder is attached
// (m0d), the weapon model follows the object with a sine bob taken from the
// holder's weapon offset table.  Otherwise it just tracks the joint height,
// unless the model has attribute bit 34.  When the rise ends the joint
// goes back to its rest height.

#include "include/vu0.h"

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;             // +0x30
    unsigned char _pad_40[0xc0 - 0x40];
    short mRot;                     // +0xc0
    unsigned char _pad_c2[0xe0 - 0xc2];
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x18];
    unsigned char m18;              // +0x18
    unsigned char _pad_19[0x30 - 0x19];
    unsigned long m30;              // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xd0 - 0xa0];
    _JNT_WK *mpJnt;                 // +0xd0
};

struct WEP_OFFSET_TBL {
    float m0;                       // +0x0
    unsigned char _pad_4[0xc - 0x4];
    float mc;                       // +0xc
};

struct HOLDER_PARAM {
    unsigned char _pad_0[0x108];
    WEP_OFFSET_TBL mWep_ofs;        // +0x108
};

class classHOLDER {
public:
    unsigned char _pad_0[0x397];
    unsigned char m397;             // +0x397
    unsigned char _pad_398[0x510 - 0x398];
    HOLDER_PARAM *mpParam;          // +0x510
};

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x80 - 0x50];
    _JNT_WK *mpJnt;                 // +0x80
};

struct OM3D_FREE {
    classOBJ_MODEL *mpObj;          // +0x00
    classOBJ_MODEL *mpNew;          // +0x04
    classHOLDER *mpHolder;          // +0x08
    unsigned char _pad_c;
    unsigned char m0d;              // +0x0d
    unsigned char mTimer;           // +0x0e
};

class classOM {
public:
    unsigned char _pad_0[0x50];
    classMODEL mModel;              // +0x50 (mPos at +0x90)
    unsigned char _pad_e0[0x394 - 0xe0];
    float m394;                     // +0x394
    unsigned char _pad_398[0x780 - 0x398];
    OM3D_FREE mFree;                // +0x780
};

extern "C" float sinf(float);

int om3d_wep_rise(classOM *pOm)
{
    OM3D_FREE *pOf = &pOm->mFree;
    _JNT_WK *pJnt = pOm->mModel.mpJnt;
    WEP_OFFSET_TBL *pOfs_tbl;
    unsigned int flag = 1;

    pJnt[1].mPos[1] += 2.1875f;
    if (pJnt[1].mPos[1] >= pOm->mModel.mPos[1]) {
        pJnt[1].mPos[1] = pOm->mModel.mPos[1];
        flag = 0;
        if (pOf->m0d != 0)
            pOf->mpObj->m18 = 0;
    }
    if (pOf->m0d != 0) {
        pOfs_tbl = &pOf->mpHolder->mpParam->mWep_ofs;
        pOf->mpObj->mPos[0] = pOm->mModel.mPos[0];
        pOf->mpObj->mPos[1] = pJnt[1].mPos[1] +
            (pOfs_tbl->mc + pOfs_tbl->m0 *
             sinf(3.1415927f * (float)pOf->mpObj->mpJnt->mRot / 2048.0f));
        pOf->mpObj->mPos[2] = pOm->mModel.mPos[2];
        if (flag == 0)
            pOf->mpHolder->m397 = 0;
    } else if (pOf->mpObj->m30 & 0x400000000) {
        flag = 0;
    } else {
        pOf->mpObj->mPos[1] = pJnt[1].mPos[1];
    }
    if (flag == 0)
        pJnt[1].mPos[1] = pOm->m394;
    return flag;
}

#endif
