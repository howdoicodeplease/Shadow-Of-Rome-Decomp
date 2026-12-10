// Recovered from c_efc03.cpp: efc_set_particle_init at 0x178950, 328 bytes.

// Recovered from c_efc03.cpp: classEFC_SET_PARTICLE::efc_set_particle_init at 0x178950, 328 bytes.
// Initialises a particle emitter from its set data: links the data, starts
// the colour animation, sets the draw flag and emission rate, copies the
// offset, and builds the emission direction by rotating +Z by the data's
// X/Y angles (working in scratchpad memory).

#ifndef RECOVERED_EFC_SET_PARTICLE_INIT_CPP
#define RECOVERED_EFC_SET_PARTICLE_INIT_CPP

#include "include/vu0.h"

struct EFC_SET_DATA_PARTICLE {
    unsigned char _pad_0[6];
    unsigned char mColor_no;    // +0x6
    unsigned char _pad_7[7];
    unsigned char mAdd_flag;    // +0xe
    unsigned char _pad_f;
    sceVu0FVECTOR mOfs;         // +0x10
    unsigned char _pad_20[0x19];
    unsigned char mRate_shift;  // +0x39
    unsigned char _pad_3a[0x54 - 0x3a];
    unsigned short mAng_x;      // +0x54
    unsigned short mAng_y;      // +0x56
};

class classEFC_SET_PARTICLE {
public:
    unsigned char _pad_0[0x10];
    unsigned short mFlag;               // +0x10
    unsigned char mColor_no;            // +0x12
    unsigned char _pad_13[0x50 - 0x13];
    sceVu0FVECTOR mOfs;                 // +0x50
    unsigned char _pad_60[0x20];
    sceVu0FVECTOR mDir;                 // +0x80
    EFC_SET_DATA_PARTICLE *mpData;      // +0x90
    unsigned char _pad_94[0xc];
    short mRate;                        // +0xa0
    unsigned char _pad_a2[0xa];
    short mCnt1;                        // +0xac
    short mCnt0;                        // +0xae

    void get_color_animation(void);
    void efc_set_particle_init(EFC_SET_DATA_PARTICLE *pData);
};

struct SPR_WORK {
    sceVu0FVECTOR mVec;                 // 0x70000000
    unsigned char _pad_10[0x1f0];
    sceVu0FMATRIX mMat;                 // 0x70000200
    unsigned char _pad_240[0x40];
    short mAng[4];                      // 0x70000280
};

#define SPR ((SPR_WORK *)0x70000000)

void Vu0_make_matrix_YXZ(float (*)[4], short *);

void classEFC_SET_PARTICLE::efc_set_particle_init(EFC_SET_DATA_PARTICLE *pData)
{
    unsigned short ang;
    unsigned short a;

    mpData = pData;
    mColor_no = pData->mColor_no;
    get_color_animation();
    if (pData->mAdd_flag) {
        mFlag |= 0x400;
    }
    mRate = 32 << pData->mRate_shift;
    mCnt0 = 0;
    mCnt1 = 0;
    sceVu0CopyVector(mOfs, pData->mOfs);
    ang = pData->mAng_x;
    if ((ang & 0xf000) == 0) {
        a = ang & 0xfff;
    } else {
        a = ang & 0xfff;
    }
    SPR->mAng[0] = a;
    ang = pData->mAng_y;
    if ((ang & 0xf000) == 0) {
        a = ang & 0xfff;
    } else {
        a = ang & 0xfff;
    }
    SPR->mAng[1] = a;
    SPR->mAng[2] = 0;
    Vu0_make_matrix_YXZ(SPR->mMat, SPR->mAng);
    Vu0SetVectorXYZ1(SPR->mVec, 0.0f, 0.0f, 1.0f);
    SPR->mVec[3] = 0.0f;
    sceVu0ApplyMatrix(mDir, SPR->mMat, SPR->mVec);
}

#endif
