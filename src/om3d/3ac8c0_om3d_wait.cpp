// Recovered from om3d.cpp: om3d_wait at 0x3ac8c0, 944 bytes.

// Recovered from om3d.cpp: om3d_wait at 0x3ac8c0, 944 bytes.
// Weapon stand state machine. Step 0 waits out a delay, then either puts an
// existing weapon on the stand (om3d_wep_set) or creates a new one 350
// units below and starts raising it. Step 1 raises the weapon with a dust
// effect every 60 frames. Step 2 waits until the weapon is taken. Step 3
// raises the created weapon (om3d_wep_fall, inlined) and step 4 waits until
// it is taken. Every frame it rebuilds joint 1's matrix.
//
// Note: classOM's model sits at +0x50 and holds the position (+0x90) and
// facing (+0xb2); it is 0x90 bytes because of the aligned vector.

#ifndef RECOVERED_OM3D_WAIT_CPP
#define RECOVERED_OM3D_WAIT_CPP

#include "include/vu0.h"

class classEFFECT;
class classWORK_MAN;

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;             // +0x30
    unsigned char _pad_40[0xe0 - 0x40];
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;            // +0x00
    unsigned char _pad_1[4];
    unsigned char m5;               // +0x05
    unsigned char _pad_6[0x18 - 0x6];
    unsigned char m18;              // +0x18
    unsigned char _pad_19[2];
    unsigned char m1b;              // +0x1b
    unsigned char _pad_1c[4];
    unsigned long m20;              // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x390 - 0xa0];
    sceVu0FVECTOR m390;             // +0x390
    unsigned char _pad_3a0[2];
    short m3a2;                     // +0x3a2
};

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x62 - 0x50];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x80 - 0x64];
    _JNT_WK * mpJnt;                // +0x80
};

struct OM3D_FREE {
    classOBJ_MODEL * mpObj;         // +0x00
    classOBJ_MODEL * mpNew;         // +0x04
    unsigned char _pad_8[0xd - 0x8];
    unsigned char m0d;              // +0x0d
    unsigned char mTimer;           // +0x0e
};

class classOM {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char mFree1;           // +0x19
    unsigned char mFree2;           // +0x1a
    unsigned char mFree3;           // +0x1b
    unsigned char _pad_1c[0x50 - 0x1c];
    classMODEL mModel;              // +0x50 (mPos at +0x90, mDir_y at +0xb2)
    unsigned char _pad_e0[0x394 - 0xe0];
    float m394;                     // +0x394
    unsigned char _pad_398[0x780 - 0x398];
    OM3D_FREE mFree;                // +0x780
};

extern classWORK_MAN DAT_004e69e0;

extern "C" int om3d_wep_set(classOM *);
extern "C" classOBJ_MODEL * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void om3d_snd_manager(classOM *, unsigned char);
extern "C" int om3d_wep_rise(classOM *);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);

static inline int om3d_wep_fall(classOM * pOm)
{
    OM3D_FREE * pOf = &pOm->mFree;
    _JNT_WK * pJnt = pOm->mModel.mpJnt;
    int ret = 1;

    pJnt[1].mPos[1] += 2.1875f;
    if (pJnt[1].mPos[1] >= pOm->mModel.mPos[1]) {
        pJnt[1].mPos[1] = pOm->mModel.mPos[1];
        ret = 0;
        if (pOf->m0d != 0) {
            pOf->mpObj->m18 = 0;
        }
    }
    pOf->mpObj->mPos[1] = pJnt[1].mPos[1];
    if (ret == 0) {
        pJnt[1].mPos[1] = pOm->m394;
        pOf->mpObj->m1b = 1;
    }
    return ret;
}

void om3d_wait(classOM * pOm)
{
    OM3D_FREE * pOf = &pOm->mFree;
    classMODEL * pMod = &pOm->mModel;

    switch (pOm->mRno3) {
    case 0:
        if (pOm->mFree3 != 0) {
            pOm->mFree3--;
            break;
        }
        if (pOm->mFree1 != 0) {
            if (om3d_wep_set(pOm) != 0) {
                pOm->mRno3++;
                pOf->mTimer = 1;
            } else {
                pOm->mFree1 = 0;
            }
            break;
        }
        if (pOm->mFree2 != 0) {
            _JNT_WK * pJnt = pMod->mpJnt;
            int flag;
            pOf->m0d = 0;
            if ((pOf->mpNew = malloc(&DAT_004e69e0, 8, pOm->mFree2, 0, 0)) == 0) {
                flag = 0;
            } else {
                pOf->mpObj = pOf->mpNew;
                flag = 1;
                pOf->mpNew->m5 = pOm->mFree0 + 32;
                pOf->mpNew->m390[0] = pOm->mModel.mPos[0];
                pOf->mpNew->m390[1] = pOm->mModel.mPos[1] + -350.0f;
                pOf->mpNew->m390[2] = pOm->mModel.mPos[2];
                pOf->mpNew->m390[3] = pOm->mModel.mPos[3];
                pOf->mpNew->m3a2 = pOm->mModel.mDir_y;
                pJnt[1].mPos[1] = pOm->mModel.mPos[1] + -350.0f;
            }
            if (flag != 0) {
                pOm->mRno3 = 3;
                pOf->mTimer = 1;
            } else {
                pOm->mFree2 = 0;
            }
        }
        break;
    case 1:
        if (--pOf->mTimer == 0) {
            sceVu0FVECTOR pos;
            pOf->mTimer = 60;
            sceVu0CopyVector(pos, pOm->mModel.mPos);
            pos[1] += 2.5f;
            Set_all_tbl_efc_pos(63, 0x108000, pos);
        }
        om3d_snd_manager(pOm, 1);
        if (om3d_wep_rise(pOm) == 0) {
            pOm->mRno3++;
            om3d_snd_manager(pOm, 3);
        }
        break;
    case 2:
        if (pOf->m0d != 0) {
            if (!(pOf->mpObj->m20 & 1)) {
                pOm->mFree1 = 0;
                pOm->mRno3 = 0;
            }
        } else if (pOf->mpObj->mFlag & 8) {
            pOm->mFree1 = 0;
            pOm->mRno3 = 0;
        }
        break;
    case 3:
        if (--pOf->mTimer == 0) {
            sceVu0FVECTOR pos;
            pOf->mTimer = 60;
            sceVu0CopyVector(pos, pOm->mModel.mPos);
            pos[1] += 2.5f;
            Set_all_tbl_efc_pos(63, 0x108000, pos);
        }
        om3d_snd_manager(pOm, 1);
        if (om3d_wep_fall(pOm) == 0) {
            pOm->mRno3++;
            om3d_snd_manager(pOm, 2);
        }
        break;
    case 4:
        if (pOf->mpObj->mFlag & 8) {
            pOm->mFree2 = 0;
            pOm->mRno3 = 0;
        }
        break;
    }
    Om_jnt_make_matrix(&pMod->mpJnt[1]);
}

#endif
