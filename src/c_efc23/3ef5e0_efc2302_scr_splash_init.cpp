// Recovered from c_efc23.cpp: efc2302_scr_splash_init at 0x3ef5e0, 392 bytes.

// Recovered from c_efc23.cpp: classEFC23::efc2302_scr_splash_init at 0x3ef5e0, 392 bytes.
// Starts a screen splash effect: sets its colour, size (with a random high
// half), animation sequence seq, position and facing from norm, then dims the
// colour by the light cover rate at its position.
//
// The manifest names this function without C++ mangling, and DWARF drops the
// unused `kind` argument that Set_scr_splash passes in t1, so it is written
// here as a C function with an explicit object pointer.

#ifndef RECOVERED_EFC2302_SCR_SPLASH_INIT_CPP
#define RECOVERED_EFC2302_SCR_SPLASH_INIT_CPP

#include "include/vu0.h"

class classLIGHT {
public:
    float get_cover_rate(float *pos);
};

class classEFC23 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char mRno0;            // +0x12
    unsigned char mRno1;            // +0x13
    unsigned char _pad_14[4];
    int *mpSeq_tbl;                 // +0x18
    int *mpSeq;                     // +0x1c
    union {
        unsigned int mRgba;         // +0x20
        unsigned char mCol[4];
    };
    union {
        unsigned int mSize;         // +0x24
        unsigned short mSize_h[2];
    };
    short mSeq_cnt;                 // +0x28
    unsigned char mSeq_num;         // +0x2a
    unsigned char _pad_2b;
    unsigned char mRno2;            // +0x2c
    unsigned char _pad_2d[0x1b];
    unsigned int mDir;              // +0x48
    unsigned short mScale;          // +0x4c
    unsigned char mDraw_type;       // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    unsigned char _pad_70[0x10];
    sceVu0FVECTOR mNorm;            // +0x80
};

extern int DAT_004ec270;
extern classLIGHT DAT_00503b80;

unsigned int Calc_vector_direction(float *v);

extern "C" void efc2302_scr_splash_init(classEFC23 *pEfc, float *Pos, float *norm, unsigned int rgba,
                                        unsigned short radius, unsigned char kind, unsigned char seq)
{
    float rate;

    pEfc->mStatus |= 0x40;
    pEfc->mRgba = rgba;
    pEfc->mRno1 = 0;
    pEfc->mSize = radius | ((DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5) & 0xfff0000);
    pEfc->mRno2 = 0;
    pEfc->mRno0 = 1;
    pEfc->mDraw_type = 2;
    pEfc->mSeq_cnt = 0;
    pEfc->mpSeq = pEfc->mpSeq_tbl + pEfc->mpSeq_tbl[seq + 2];
    pEfc->mSeq_num = ((unsigned char *)pEfc->mpSeq)[2];
    sceVu0CopyVector(pEfc->mPos, Pos);
    sceVu0CopyVector(pEfc->mPos_old, pEfc->mPos);
    sceVu0CopyVector(pEfc->mNorm, norm);
    pEfc->mDir = Calc_vector_direction(norm);
    pEfc->mScale = pEfc->mSize_h[1];
    rate = DAT_00503b80.get_cover_rate(pEfc->mPos);
    pEfc->mCol[0] = (int)(rate * Vu0IntToFloat(pEfc->mCol[0]));
    pEfc->mCol[1] = (int)(rate * Vu0IntToFloat(pEfc->mCol[1]));
    pEfc->mCol[2] = (int)(rate * Vu0IntToFloat(pEfc->mCol[2]));
}

#endif
