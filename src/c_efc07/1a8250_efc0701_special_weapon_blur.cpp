// Recovered from c_efc07.cpp: efc0701_special_weapon_blur at 0x1a8250, 1176 bytes.
// efc0701_special_weapon_blur

#ifndef RECOVERED_EFC0701_SPECIAL_WEAPON_BLUR_CPP
#define RECOVERED_EFC0701_SPECIAL_WEAPON_BLUR_CPP

// Recovered from c_efc07.cpp: classEFC07_BLUR::efc0701_special_weapon_blur
// at 0x1a8250, 1176 bytes. A blur trail swept by a special weapon. It ends
// once the holder or the weapon is hidden or dying, and does nothing while
// the weapon is put away. Every frame it takes the trail's two edge points
// from the weapon: either a point on the joint's matrix (the weapon's scale
// times its model's size, scaled by the effect's length) and the joint
// itself, or the positions of two joints. The trail is shown while the
// weapon's flag bit is set, its alpha rising to the maximum, and fades out
// otherwise; once the weapon leaves its swing state the trail fades out and
// ends. The vertices are moved while it is shown.

#include "include/vu0.h"

class classEFFECT;

class classOBJ_MODEL {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0xe0 - 1];
    float (*mpMtx)[4][4];          // +0xe0
    unsigned char _pad_e4[0x260 - 0xe4];
    float mScale[3];               // +0x260
    unsigned char _pad_26c[0x4f9 - 0x26c];
    unsigned char mState;          // +0x4f9
    unsigned char mBlur_bit;       // +0x4fa
    unsigned char mHide;           // +0x4fb
    float (*mpSize)[4];            // +0x4fc
};

class classEFC07_BLUR {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x23 - 0x12];
    unsigned char mAlpha;          // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x40 - 0x2d];
    classOBJ_MODEL * mpObj;        // +0x40
    classOBJ_MODEL * mpWep;        // +0x44
    unsigned char _pad_48[0x50 - 0x48];
    sceVu0FVECTOR mPos0;           // +0x50
    sceVu0FVECTOR mPos1;           // +0x60
    unsigned char _pad_70[0x91 - 0x70];
    unsigned char mBit;            // +0x91
    unsigned char mJnt_no;         // +0x92
    unsigned char mJnt_ofs;        // +0x93
    unsigned char mVtx_type;       // +0x94
    unsigned char mVtx_num;        // +0x95
    unsigned char mAlpha_max;      // +0x96
    unsigned char mAlpha_spd;      // +0x97
    float mLength;                 // +0x98
    unsigned char mType;           // +0x9c
    void efc0701_special_weapon_blur(void);
};

extern "C" unsigned int vertex_malloc(classEFFECT *, unsigned int);
extern "C" void vertex_move(classEFFECT *, unsigned int);

#define SPR ((float *)0x70000000)
#define SET_RNO(n) (*(unsigned int *)&mRno0 = (n))

// Whether the weapon's blur bit for this trail is set.
inline int blur_on(classOBJ_MODEL * pWep, unsigned char bit)
{
    if (!(pWep->mBlur_bit & (1 << bit))) {
        return 0;
    }
    return 1;
}

#define BLUR_ON() blur_on(mpWep, mBit)

void classEFC07_BLUR::efc0701_special_weapon_blur(void)
{
    float (*pMat)[4];
    unsigned int flag = 1;
    int atemp;

    if ((mpObj->mFlag & 0x18) || (mpWep->mFlag & 0x18)) {
        mStatus |= 0x8000;
        return;
    }
    if (mpWep->mHide) {
        return;
    }
    if (!mType) {
        pMat = mpWep->mpMtx[mJnt_no];
        SPR[0] = mpWep->mScale[0] * (mpWep->mpSize + mJnt_ofs)[1][0];
        SPR[1] = mpWep->mScale[1] * (mpWep->mpSize + mJnt_ofs)[2][0];
        SPR[2] = mpWep->mScale[2] * (mpWep->mpSize + mJnt_ofs)[3][0];
        SPR[3] = 1.0f;
        sceVu0ScaleVector(SPR, SPR, mLength);
        SPR[3] = 1.0f;
        sceVu0ApplyMatrix(mPos1, pMat, mpWep->mpSize[mJnt_ofs]);
        sceVu0ApplyMatrix(mPos0, pMat, SPR);
    } else {
        sceVu0CopyVector(mPos1, mpWep->mpMtx[mJnt_no][3]);
        sceVu0CopyVector(mPos0, mpWep->mpMtx[(unsigned char)mJnt_no + (unsigned char)mJnt_ofs][3]);
    }
    switch (mRno0) {
    case 0:
        if (!vertex_malloc((classEFFECT *)this, (mVtx_type << 8) | 4 | (mVtx_num << 24))) {
            mStatus |= 0x8000;
            return;
        }
        if (BLUR_ON()) {
            mStatus |= 1;
            mAlpha = mAlpha_spd;
            SET_RNO(1);
        } else {
            mStatus &= 0xfffe;
            flag = 0;
            mAlpha = 0;
            SET_RNO(3);
        }
        break;
    case 1:
        if (BLUR_ON()) {
            mAlpha += mAlpha_spd;
            if (mAlpha >= mAlpha_max) {
                mAlpha = mAlpha_max;
                SET_RNO(2);
            }
        } else {
            atemp = mAlpha - mAlpha_spd;
            if (atemp <= 0) {
                mStatus &= 0xfffe;
                flag = 0;
                mAlpha = 0;
                SET_RNO(3);
            } else {
                mAlpha = atemp;
            }
        }
        if (mpWep->mState != 2) {
            SET_RNO(4);
        }
        break;
    case 2:
        if (!BLUR_ON()) {
            mAlpha -= mAlpha_spd;
            SET_RNO(1);
        }
        if (mpWep->mState != 2) {
            SET_RNO(4);
        }
        break;
    case 3:
        if (BLUR_ON()) {
            mStatus |= 1;
            flag = 3;
            mAlpha = mAlpha_spd;
            SET_RNO(1);
        } else {
            flag = 0;
        }
        if (mpWep->mState != 2) {
            SET_RNO(4);
        }
        break;
    case 4:
        if (mAlpha <= mAlpha_spd) {
            mStatus |= 0x8000;
            return;
        }
        mAlpha -= mAlpha_spd;
        break;
    }
    if (flag) {
        vertex_move((classEFFECT *)this, flag);
    }
}

#endif
