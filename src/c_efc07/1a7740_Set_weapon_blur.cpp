// Recovered from c_efc07.cpp: Set_weapon_blur at 0x1a7740, 556 bytes.
// Set_weapon_blur; attr = x; attr |= K split gives the join pad

#ifndef RECOVERED_SET_WEAPON_BLUR_CPP
#define RECOVERED_SET_WEAPON_BLUR_CPP

#include "include/vu0.h"

class classEFC_SYS_COMMON;

struct EFC_ANIM_HEAD {
    int pad0[2];
    int mTop[1];
};

struct WEP_BLUR_INIT_TBL {
    unsigned char mType;    // +0x0
    unsigned char mNum;     // +0x1
    unsigned char mMat_no;  // +0x2
};

struct WEP_BLUR_TBL {
    unsigned char mNo;          // +0x0
    unsigned char mSub;         // +0x1
    unsigned char mVtx_type;    // +0x2
    unsigned char mVtx_num;     // +0x3
    unsigned int mAttr;         // +0x4
    unsigned int mRgba;         // +0x8
    float mLength;              // +0xc
    unsigned char mTex0;        // +0x10
    unsigned char mTex1;        // +0x11
    unsigned char mAnim;        // +0x12
    unsigned char mPrio;        // +0x13
};

class classWEAPON {
public:
    unsigned char _pad_0[1273];
    unsigned char m4f9;             // +0x4f9
    unsigned char m4fa;             // +0x4fa
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[800];
    unsigned int mEfc_flag; // +0x320
};

class classEFC07_BLUR {
public:
    unsigned char _pad_0[0x12];
    unsigned char m12;             // +0x12
    unsigned char m13;             // +0x13
    unsigned char _pad_14[4];
    EFC_ANIM_HEAD *m18;            // +0x18
    unsigned char *m1c;            // +0x1c
    unsigned char mR;              // +0x20
    unsigned char mG;              // +0x21
    unsigned char mB;              // +0x22
    unsigned char mAlpha;          // +0x23
    unsigned char _pad_24b[6];
    unsigned char m2a;             // +0x2a
    unsigned char _pad_2b[0x40 - 0x2b];
    classOBJ_MODEL *mpObj;         // +0x40
    classWEAPON *mpWep;            // +0x44
    unsigned char _pad_48[0x90 - 0x48];
    unsigned char mBlur_type;      // +0x90
    unsigned char mBlur_no;        // +0x91
    unsigned char mJnt_no;         // +0x92
    unsigned char mJnt_ofs;        // +0x93
    unsigned char mVtx_type;       // +0x94
    unsigned char mVtx_num;        // +0x95
    unsigned char mAlpha_max;      // +0x96
    unsigned char mAlpha_spd;      // +0x97
    float mLength;                 // +0x98
    unsigned char mType;           // +0x9c
    unsigned char _pad_9d[3];
    unsigned int mpModel;    // +0xa0
};

extern WEP_BLUR_TBL DAT_00436630[];
extern classEFC_SYS_COMMON Efc_sys;
extern unsigned int DAT_004ea16c;

extern "C" classEFC07_BLUR *call(classEFC_SYS_COMMON *, unsigned long);

unsigned int Set_weapon_blur(classWEAPON *pWep, unsigned int Blur_type, unsigned int Blur_num, unsigned int Mat_no)
{
    WEP_BLUR_TBL *pTbl;
    classEFC07_BLUR *pEfc;
    unsigned int ctr;
    unsigned int attr;

    if (pWep == 0 || Blur_num == 0) {
        return 0;
    }
    pTbl = &DAT_00436630[Blur_type];
    if (DAT_004ea16c & 0x40000000) {
        attr = 2;
    } else {
        attr = pTbl->mAttr;
        attr |= 0xc00000;
    }
    switch (pTbl->mPrio) {
    case 0:
        pWep->m4f9 = 0;
        break;
    case 1:
        pWep->m4f9 = 2;
        break;
    default:
        return 0;
    }
    pWep->m4fa = 1;
    for (ctr = 0; ctr < Blur_num; ctr++) {
        if ((pEfc = call(&Efc_sys, (((unsigned long)attr & 0xffffffff) << 32) | (((unsigned long)pTbl->mPrio << 24) | (0x70000 | ((unsigned long)pTbl->mNo | ((unsigned long)pTbl->mSub << 8)))))) != 0) {
            pEfc->mpObj = 0;
            pEfc->mpWep = pWep;
            *(unsigned int *)&pEfc->mR = pTbl->mRgba;
            pEfc->m12 = pTbl->mTex0;
            pEfc->m13 = pTbl->mTex1;
            pEfc->m1c = (unsigned char *)((int *)pEfc->m18 + pEfc->m18->mTop[pTbl->mAnim]);
            pEfc->m2a = pEfc->m1c[2];
            pEfc->mBlur_type = Blur_type;
            pEfc->mBlur_no = ctr;
            pEfc->mJnt_no = Mat_no;
            pEfc->mJnt_ofs = ctr * 2;
            pEfc->mVtx_type = pTbl->mVtx_type;
            pEfc->mVtx_num = pTbl->mVtx_num;
            pEfc->mAlpha_max = pEfc->mAlpha;
            pEfc->mAlpha_spd = pEfc->mAlpha >> 2;
            pEfc->mLength = pTbl->mLength;
            pEfc->mType = 0;
        } else {
            return ctr;
        }
    }
    return ctr;
}

#endif
