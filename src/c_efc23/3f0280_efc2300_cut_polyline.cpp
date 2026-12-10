// Recovered from c_efc23.cpp: efc2300_cut_polyline at 0x3f0280, 464 bytes.
// Fable clean C (existing vu0.h helpers)

#ifndef RECOVERED_EFC2300_CUT_POLYLINE_CPP
#define RECOVERED_EFC2300_CUT_POLYLINE_CPP

// Recovered from c_efc23.cpp: classEFC23::efc2300_cut_polyline at 0x3f0280, 464 bytes.
// Cut trail polyline. Dies when its timer runs out. While attached to a
// weapon it follows the weapon joint (offset by its local offset); when the
// weapon is gone or thrown it detaches, keeping its last world position.
// Once detached it allocates its vertex trail, then drifts with its velocity,
// falling by 0.2 per frame and fading out over its last 16 frames.

#include "include/vu0.h"

class classWEAPON {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char _pad_1[0xdf];
    sceVu0FMATRIX *mpJnt_mat;       // +0xe0
};

class classEFFECT {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x11];
    unsigned char mA;               // +0x23
    unsigned char _pad_24[8];
    unsigned char mRno0;            // +0x2c
    unsigned char _pad_2d[0x21];
    unsigned char mVtx_data;        // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    sceVu0FVECTOR mSpd;             // +0x70
    unsigned char _pad_80[0x10];
    sceVu0FVECTOR mOfs;             // +0x90
    classWEAPON *mpWep;             // +0xa0
    float mAlpha_rate;              // +0xa4
    unsigned char _pad_a8[4];
    unsigned char mJnt_no;          // +0xac
    unsigned char mTimer;           // +0xad

    unsigned int vertex_malloc(unsigned int Data);
    void vertex_move(unsigned int Flag);
};

class classEFC23 : public classEFFECT {
public:
    void efc2300_cut_polyline(void);
};

void classEFC23::efc2300_cut_polyline(void)
{
    if (--mTimer == 0) {
        mStatus |= 0x8000;
        mA = 0;
        return;
    }
    sceVu0CopyVector(mPos_old, mPos);
    if (mpWep != 0) {
        if (mpWep->mBe_flag & 0x18) {
            mpWep = 0;
            Vu0AddVector(mOfs, mOfs, mpWep->mpJnt_mat[mJnt_no][3]);
            sceVu0CopyVector(mPos, mOfs);
            return;
        }
        sceVu0ApplyMatrix(mPos, mpWep->mpJnt_mat[mJnt_no], mOfs);
    }
    switch (mRno0) {
    case 0:
        if (vertex_malloc(mVtx_data | 0x1000) == 0) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
        break;
    case 1:
        Vu0AddVector(mPos, mSpd, mPos);
        mSpd[1] += -0.2f;
        if (mTimer < 16) {
            mA = (unsigned char)Vu0FloatToInt((float)mTimer * mAlpha_rate);
        }
        break;
    }
    vertex_move(1);
}

#endif
