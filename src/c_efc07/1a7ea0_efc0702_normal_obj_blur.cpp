// Recovered from c_efc07.cpp: efc0702_normal_obj_blur at 0x1a7ea0, 936 bytes.
// efc0702_normal_obj_blur

#ifndef RECOVERED_EFC0702_NORMAL_OBJ_BLUR_CPP
#define RECOVERED_EFC0702_NORMAL_OBJ_BLUR_CPP

// Recovered from c_efc07.cpp: classEFC07_BLUR::efc0702_normal_obj_blur at
// 0x1a7ea0, 936 bytes. A blur trail swept by an object's weapon. It ends
// once the object is hidden or dying, or its end bit is set. Every frame it
// takes the trail's two edge points: either a point on the joint's matrix
// (the object's scale times the model's size, scaled by the effect's
// length) and the joint itself, or the positions of two joints. The trail
// is shown while the object's flag bit is set, its alpha rising to the
// maximum, and fades out otherwise; the vertices are moved while it is
// shown.

#include "include/vu0.h"

class classEFFECT;

struct EFC07_MODEL {
    unsigned char _pad_0[4];
    float (*mpVec)[4];             // +0x04
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0xe0 - 1];
    float (*mpMtx)[4][4];          // +0xe0
    unsigned char _pad_e4[0x260 - 0xe4];
    float mScale[3];               // +0x260
    unsigned char _pad_26c[0x320 - 0x26c];
    unsigned int mEfc_flag;        // +0x320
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
    unsigned char _pad_44[0x50 - 0x44];
    sceVu0FVECTOR mPos0;           // +0x50
    sceVu0FVECTOR mPos1;           // +0x60
    unsigned char _pad_70[0x92 - 0x70];
    unsigned char mJnt_no;         // +0x92
    unsigned char mJnt_ofs;        // +0x93
    unsigned char mVtx_type;       // +0x94
    unsigned char mVtx_num;        // +0x95
    unsigned char mAlpha_max;      // +0x96
    unsigned char mAlpha_spd;      // +0x97
    float mLength;                 // +0x98
    unsigned char mType;           // +0x9c
    unsigned char mBit;            // +0x9d
    unsigned char _pad_9e[2];
    EFC07_MODEL * mpModel;         // +0xa0
    void efc0702_normal_obj_blur(void);
};

extern "C" unsigned int vertex_malloc(classEFFECT *, unsigned int);
extern "C" void vertex_move(classEFFECT *, unsigned int);

#define SPR ((float *)0x70000000)
#define SET_RNO(n) (*(unsigned int *)&mRno0 = (n))

void classEFC07_BLUR::efc0702_normal_obj_blur(void)
{
    float (*pMat)[4];
    unsigned int flag = 1;
    int atemp;

    if ((mpObj->mFlag & 0x18) || (mpObj->mEfc_flag & (1 << (mBit + 4)))) {
        mStatus |= 0x8000;
        return;
    }
    if (!mType) {
        pMat = mpObj->mpMtx[mJnt_no];
        SPR[0] = mpObj->mScale[0] * (mpModel->mpVec + mJnt_ofs)[1][0];
        SPR[1] = mpObj->mScale[1] * (mpModel->mpVec + mJnt_ofs)[2][0];
        SPR[2] = mpObj->mScale[2] * (mpModel->mpVec + mJnt_ofs)[3][0];
        SPR[3] = 1.0f;
        sceVu0ScaleVector(SPR, SPR, mLength);
        SPR[3] = 1.0f;
        sceVu0ApplyMatrix(mPos1, pMat, mpModel->mpVec[mJnt_ofs]);
        sceVu0ApplyMatrix(mPos0, pMat, SPR);
    } else {
        sceVu0CopyVector(mPos1, mpObj->mpMtx[mJnt_no][3]);
        sceVu0CopyVector(mPos0, mpObj->mpMtx[(unsigned char)mJnt_no - (unsigned char)mJnt_ofs][3]);
    }
    switch (mRno0) {
    case 0:
        if (!vertex_malloc((classEFFECT *)this, (mVtx_type << 8) | 4 | (mVtx_num << 24))) {
            mStatus |= 0x8000;
            return;
        }
        if (mpObj->mEfc_flag & (1 << mBit)) {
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
        if (mpObj->mEfc_flag & (1 << mBit)) {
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
        if (!(mpObj->mEfc_flag & (1 << mBit))) {
            mAlpha -= mAlpha_spd;
            SET_RNO(1);
        }
        break;
    case 3:
        if (mpObj->mEfc_flag & (1 << mBit)) {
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
