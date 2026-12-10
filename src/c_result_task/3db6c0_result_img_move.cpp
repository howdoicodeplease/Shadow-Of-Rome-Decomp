// Recovered from c_result_task.cpp: result_img_move at 0x3db6c0, 764 bytes.
// Fable C with vu0.h helper

#ifndef RECOVERED_RESULT_IMG_MOVE_CPP
#define RECOVERED_RESULT_IMG_MOVE_CPP

// classRESULT_TASK::result_img_move at 0x3db6c0: slide the three result
// papers to their targets while they flip and sway.

#include "include/vu0.h"

class classANM_SPR;

class classPAPER {
public:
    int mX;                         // +0x0
    int mY;                         // +0x4
    int mTx;                        // +0x8
    int mTy;                        // +0xc
    int mDx;                        // +0x10
    int mDy;                        // +0x14
    int mOx;                        // +0x18
    int mOy;                        // +0x1c
    float mAng;                     // +0x20
    float mSpd;                     // +0x24
    unsigned short mTimer;          // +0x28
    unsigned char _pad_2a[2];
    unsigned char mRno;             // +0x2c
    unsigned char mImg;             // +0x2d
    unsigned char mDisp_img;        // +0x2e
    unsigned char mSway;            // +0x2f
    unsigned char _pad_30;
    unsigned char mMove;            // +0x31
    unsigned char _pad_32[2];
};

class classRESULT_TASK {
public:
    unsigned char _pad_0[0x10];
    classANM_SPR *mpSpr;            // +0x10
    classPAPER mPaper[3];           // +0x14
    unsigned char _pad_b0[0x12c - 0xb0];
    unsigned char mReverse;         // +0x12c
    void result_img_move(void);
};

extern float DAT_0053e840[4096];

extern "C" int work_move(classANM_SPR *, int);

inline float tbl_sin(float rad)
{
    union { float f; int i; } u;

    u.f = 12582912.0f + 651.8986f * rad;
    return DAT_0053e840[u.i & 0xfff];
}

void classRESULT_TASK::result_img_move(void)
{
    classPAPER *pPaper;
    int i;

    work_move(mpSpr, -1);
    for (i = 0; i < 3; i++) {
        pPaper = &mPaper[i];
        switch (pPaper->mRno) {
        case 0:
            pPaper->mRno++;
            pPaper->mMove = 1;
            pPaper->mDx = (pPaper->mTx - pPaper->mX) / pPaper->mTimer;
            pPaper->mDy = (pPaper->mTy - pPaper->mY) / pPaper->mTimer;
            pPaper->mAng = 0.0f;
            if (mReverse) {
                pPaper->mSpd = -3.1415927f / pPaper->mTimer;
            } else {
                pPaper->mSpd = 3.1415927f / pPaper->mTimer;
            }
        case 1:
            pPaper->mAng += pPaper->mSpd;
            if (pPaper->mAng < -1.5707964f || pPaper->mAng > 1.5707964f) {
                pPaper->mDisp_img = pPaper->mImg;
            }
            if (pPaper->mSway == 1) {
                pPaper->mOx = Vu0FloatToInt(200.0f * tbl_sin(pPaper->mAng) * 65536.0f);
                pPaper->mOy = Vu0FloatToInt(235.0f * tbl_sin(pPaper->mAng) * 65536.0f);
            }
            pPaper->mX += pPaper->mDx;
            pPaper->mY += pPaper->mDy;
            if (--pPaper->mTimer == 0) {
                pPaper->mOx = 0;
                pPaper->mX = pPaper->mTx;
                pPaper->mY = pPaper->mTy;
                pPaper->mMove = 0;
                pPaper->mDisp_img = pPaper->mImg;
                pPaper->mRno++;
            }
            break;
        }
    }
}

#endif
