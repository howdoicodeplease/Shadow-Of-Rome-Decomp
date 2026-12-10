// Recovered from c_efc07.cpp: efc0700_normal_weapon_blur at 0x1a86f0, 1428 bytes.
// efc0700_normal_weapon_blur

#ifndef RECOVERED_EFC0700_NORMAL_WEAPON_BLUR_CPP
#define RECOVERED_EFC0700_NORMAL_WEAPON_BLUR_CPP

// Recovered from c_efc07.cpp: classEFC07_BLUR::efc0700_normal_weapon_blur
// at 0x1a86f0, 1428 bytes. A blur trail swept by a held weapon. It ends
// once the weapon is hidden or dying or has no blur, and is hidden while
// nobody holds the weapon. Its colour and length come from one of two
// tables (the second while an enemy holder is in a special state). Every
// frame it takes the trail's two edge points from the weapon: either the
// joint and a point along the weapon (the weapon's scale times its model's
// size, scaled by the effect's length, then by the table's length), or the
// positions of two joints. The trail is shown while the weapon is swung and
// its flag bit is set, its alpha rising to the maximum, and fades out
// otherwise. The vertices are moved while it is shown.

#include "include/vu0.h"

class classEFFECT;

class classOBJ_MODEL {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0xe0 - 1];
    float (*mpMtx)[4][4];          // +0xe0
    unsigned char _pad_e4[0x260 - 0xe4];
    float mScale[3];               // +0x260
    unsigned char _pad_26c[0x384 - 0x26c];
    classOBJ_MODEL * mpOwner;      // +0x384
    unsigned char _pad_388[0x448 - 0x388];
    unsigned long mCondition;      // +0x448
    unsigned char _pad_450[0x4f9 - 0x450];
    unsigned char mState;          // +0x4f9
    unsigned char mBlur_bit;       // +0x4fa
    unsigned char mHide;           // +0x4fb
    float (*mpSize)[4];            // +0x4fc
    unsigned char _pad_500[0x651 - 0x500];
    signed char mSpecial;          // +0x651
};

// Blur colour (alpha unused) and length, by blur type.
struct BLUR_COL {
    unsigned int mRgb;             // +0x00
    float mScale;                  // +0x04
    unsigned char _pad_8[12];
};

class classEFC07_BLUR {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x20 - 0x12];
    unsigned int mRgba;            // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x40 - 0x2d];
    classOBJ_MODEL * mpObj;        // +0x40
    classOBJ_MODEL * mpWep;        // +0x44
    unsigned char _pad_48[0x50 - 0x48];
    sceVu0FVECTOR mPos0;           // +0x50
    sceVu0FVECTOR mPos1;           // +0x60
    unsigned char _pad_70[0x90 - 0x70];
    unsigned char mCol;            // +0x90
    unsigned char mBit;            // +0x91
    unsigned char mJnt_no;         // +0x92
    unsigned char mJnt_ofs;        // +0x93
    unsigned char mVtx_type;       // +0x94
    unsigned char mVtx_num;        // +0x95
    unsigned char mAlpha_max;      // +0x96
    unsigned char mAlpha_spd;      // +0x97
    float mLength;                 // +0x98
    unsigned char mType;           // +0x9c
    void efc0700_normal_weapon_blur(void);
};

extern BLUR_COL DAT_00436638[];
extern BLUR_COL DAT_0043664c[];

extern "C" unsigned int vertex_malloc(classEFFECT *, unsigned int);
extern "C" void vertex_move(classEFFECT *, unsigned int);

#define SPR ((float *)0x70000000)
#define mAlpha (((unsigned char *)&mRgba)[3])
#define SET_RNO(n) (*(unsigned int *)&mRno0 = (n))

// Whether the weapon is being swung with this trail's blur bit set.
inline int blur_on(classEFC07_BLUR * p)
{
    classOBJ_MODEL * pWep = p->mpWep;

    if (pWep->mState != 1 || !(pWep->mBlur_bit & (1 << p->mBit))) {
        return 0;
    }
    return 1;
}

#define BLUR_ON() blur_on(this)

void classEFC07_BLUR::efc0700_normal_weapon_blur(void)
{
    float (*pMat)[4];
    unsigned int flag = 1;
    int atemp;
    float scale;
    unsigned int rgb;
    classOBJ_MODEL * pOwner;

    if ((mpWep->mFlag & 0x18) || mpWep->mBlur_bit == 255) {
        mStatus |= 0x8000;
        return;
    }
    if (!(pOwner = mpWep->mpOwner)) {
        mStatus &= 0xfffe;
        return;
    }
    if (mpWep != pOwner && (pOwner->mSpecial > 0 || (pOwner->mCondition & 0x20))) {
        rgb = DAT_0043664c[mCol].mRgb & 0xffffff;
        mRgba = (mAlpha << 24) | rgb;
        scale = DAT_0043664c[mCol].mScale;
    } else {
        rgb = DAT_00436638[mCol].mRgb & 0xffffff;
        mRgba = (mAlpha << 24) | rgb;
        scale = DAT_00436638[mCol].mScale;
    }
    mpObj = mpWep->mpOwner;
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
        sceVu0ApplyMatrix(SPR, pMat, SPR);
        Vu0SubVector(SPR, SPR, mPos1);
        sceVu0ScaleVector(SPR, SPR, scale);
        Vu0AddVector(mPos0, mPos1, SPR);
    } else {
        sceVu0CopyVector(mPos1, mpWep->mpMtx[(unsigned char)mJnt_no][3]);
        sceVu0CopyVector(mPos0, mpWep->mpMtx[(unsigned char)mJnt_no - (unsigned char)mJnt_ofs][3]);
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
        break;
    case 2:
        if (!BLUR_ON()) {
            mAlpha -= mAlpha_spd;
            SET_RNO(1);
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
        break;
    }
    if (flag) {
        vertex_move((classEFFECT *)this, flag);
    }
}

#endif
