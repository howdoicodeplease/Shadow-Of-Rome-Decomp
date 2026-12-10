// Recovered from om44.cpp: om44_fall at 0x3e2a30, 460 bytes.
// om44_fall

#ifndef RECOVERED_OM44_FALL_CPP
#define RECOVERED_OM44_FALL_CPP

// Recovered from om44.cpp: om44_fall at 0x3e2a30, 460 bytes. Object 44
// falling. It keeps the point of joint 2 as the start of a line, spins the
// object about its axis, lets gravity pull on its speed and moves it, then
// checks the line from the old to the new joint point against the scenery.
// On a hit it puts the object on the hit point, goes to the landed state,
// sets up a controller at the hit point (12, 8, 2 with timers 120 and
// 1800), plays the landing sound, stops the falling sound and clears the
// sound check bit.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classWORK_MAN;

struct _JNT_WK {
    sceVu0FMATRIX mMat;            // +0x00
    unsigned char _pad_40[0xe0 - 0x40];
};

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;            // +0x40
    unsigned char _pad_50[0x60 - 0x50];
    short mDir_x;                  // +0x60
    unsigned char _pad_62[0x80 - 0x62];
    _JNT_WK * mpJnt;               // +0x80
};

struct OM44_FREE {
    sceVu0FVECTOR mOld;            // +0x00
    unsigned char _pad_10[4];
    int mRot_spd;                  // +0x14
    int mRot;                      // +0x18
};

class classCTRL {
public:
    unsigned char _pad_0[0x18];
    unsigned char m18;             // +0x18
    unsigned char _pad_19[0x90 - 0x19];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x270 - 0xa0];
    short mTimer0;                 // +0x270
    short mTimer1;                 // +0x272
    unsigned char _pad_274[0x380 - 0x274];
    void * mpData;                 // +0x380
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel;             // +0x50
    unsigned char _pad_e0[0x240 - 0xe0];
    sceVu0FVECTOR mSpd;            // +0x240
    unsigned char _pad_250[0x3a6 - 0x250];
    short mSecall_check;           // +0x3a6
    unsigned char _pad_3a8[0x780 - 0x3a8];
    unsigned char mFree[0x80];     // +0x780
};

extern int DAT_004c8ad0;
extern int DAT_004e69e0;

extern "C" void Om_jnt_make_matrix(_JNT_WK *);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" classCTRL * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" void Se_kill(unsigned int, void *);

void om44_fall(classOM * pOm)
{
    classCTRL * pCtrl;
    classMODEL * pMod = &pOm->mModel;
    OM44_FREE * pOf = (OM44_FREE *)pOm->mFree;
    _JNT_WK * pJnt = &pMod->mpJnt[2];
    sceVu0FVECTOR check;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR norm;

    Vu0AddVector(check, pMod->mPos, pJnt->mMat[3]);
    sceVu0CopyVector(pOf->mOld, check);
    pOf->mRot += pOf->mRot_spd;
    pMod->mDir_x = pOf->mRot >> 16;
    pOm->mSpd[1] -= 0.8f;
    Vu0AddVector(pMod->mPos, pOm->mSpd, pMod->mPos);
    Om_jnt_make_matrix(pJnt);
    Vu0AddVector(check, pMod->mPos, pJnt->mMat[3]);
    if (Adj_scr_line_check((classADJ_SCR_MAN *)&DAT_004c8ad0, 11, check, pOf->mOld, pos, norm)) {
        sceVu0CopyVector(pMod->mPos, pos);
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 2;
        pOm->mRno3 = 0;
        if ((pCtrl = malloc((classWORK_MAN *)&DAT_004e69e0, 12, 8, 2, 0))) {
            sceVu0CopyVector(pCtrl->mPos, pos);
            pCtrl->mTimer0 = 120;
            pCtrl->mTimer1 = 1800;
            pCtrl->m18 = 0;
            pCtrl->mpData = 0;
        }
        se_call(0x440b00, pOm, pOm->mModel.mPos, 0, 0, 0);
        Se_kill(0x10020c00, pOm);
        pOm->mSecall_check &= ~0x4000;
    }
}

#endif
