// Recovered from c_motion_quaternion.cpp: hokan at 0x23d840, 288 bytes.

#ifndef RECOVERED_HOKAN_CPP
#define RECOVERED_HOKAN_CPP

// Recovered from c_motion_quaternion.cpp: classMOTION_QUATERNION::hokan at 0x23d840, 288 bytes.
// Motion blending: while blending is on and frames remain, each joint not
// marked fixed is interpolated from its previous matrix toward the new one
// by the remaining-frame ratio, then the frame count drops by one.

#ifndef RECOVERED_HOKAN_23D840_CPP
#define RECOVERED_HOKAN_23D840_CPP

#include "include/vu0.h"

struct _JNT_WK {
    sceVu0FMATRIX mMat;         // +0x0
    unsigned char _pad_40[0x40];
    sceVu0FMATRIX mMat_old;     // +0x80
    unsigned char _pad_c0[0x16];
    unsigned short mFlag;       // +0xd6
    unsigned char _pad_d8[8];
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;    // +0x6a
    unsigned char _pad_6c[0x14];
    _JNT_WK *mpJnt;             // +0x80
};

class classMOTION_BASE {
public:
    unsigned char _pad_0[0x50];
    classMODEL *mpModel;        // +0x50
    unsigned char _pad_54[0x90 - 0x54];
    float mHokan_frame_max;     // +0x90
    float mHokan_frame;         // +0x94
    unsigned int mAttribute;    // +0x98

    void hokan_matrix(float (*pM0)[4][4], float (*pM1)[4][4], float (*pM2)[4][4], float rate,
                      unsigned int main_axis_no, unsigned int calc_axis_no);
};

class classMOTION_QUATERNION : public classMOTION_BASE {
public:
    void hokan(void);
};

void classMOTION_QUATERNION::hokan(void)
{
    classMODEL *pModel = mpModel;
    _JNT_WK *pJnt;
    sceVu0FMATRIX mat;
    float rate;
    unsigned int ctr;

    if ((mAttribute & 8) && mHokan_frame != 0.0f) {
        rate = mHokan_frame / mHokan_frame_max;
        for (ctr = 0; ctr < pModel->mJnt_num; ctr++) {
            pJnt = &pModel->mpJnt[ctr];
            if (!(pJnt->mFlag & 1)) {
                hokan_matrix(&mat, &pJnt->mMat_old, &pJnt->mMat, rate, 0, 1);
                Vu0CopyMatrixSrcRW(pJnt->mMat, mat);
            }
        }
        mHokan_frame -= 1.0f;
    }
}

#endif

#endif
