// Recovered from c_efc0f.cpp: Efc0f at 0x1d1700, 312 bytes.
// Efc0f; switch form, PRNG2 macro

#ifndef RECOVERED_EFC0F_CPP
#define RECOVERED_EFC0F_CPP

// Recovered from c_efc0f.cpp: Efc0f at 0x1d1700, 312 bytes.
// Move routine of the torch effect. Program type 1 runs the multiplex
// torch; type 0 follows its parent object: the effect position is the
// parent's matrix applied to the offset at +0x90, it dies when the parent
// is gone (m1b == 1), and the radius flickers at random every frame.

#include "include/vu0.h"

class classEFC0F;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x1b];
    unsigned char m1b;               // +0x1b
    unsigned char _pad_1c[0xe0 - 0x1c];
    float (*mpMtx)[4];               // +0xe0
};

class classEFFECT {
public:
    unsigned char _pad_0[3];
    unsigned char mProg_type;        // +0x03
    unsigned char _pad_4[0x10 - 4];
    unsigned short mStatus;          // +0x10
    unsigned char _pad_12[0x24 - 0x12];
    unsigned short mRadius;          // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno0;             // +0x2c
    unsigned char _pad_2d[0x40 - 0x2d];
    classOBJ_MODEL * mpObj;          // +0x40
    unsigned char _pad_44[0x50 - 0x44];
    sceVu0FVECTOR mPos;              // +0x50
    sceVu0FVECTOR mPos_old;          // +0x60
    unsigned char _pad_70[0x90 - 0x70];
    sceVu0FVECTOR mOfs;              // +0x90
    unsigned int mRadius_base;       // +0xa0
};

extern "C" void efc0f01_multipex_toach(classEFC0F *);

// Second pseudo-random seed at 0x4ec278, stepped in place as one
// assignment expression.
#define RAND_STEP2() (*(unsigned int *)0x4ec278 = \
    ((*(unsigned int *)0x4ec278 << 1) + (*(unsigned int *)0x4ec278 >> 31) + 1) ^ 0x873ca9e5u)

void Efc0f(classEFFECT * pEfc)
{
    sceVu0FVECTOR tmp;

    switch (pEfc->mProg_type) {
    case 0:
        sceVu0CopyVector(pEfc->mPos_old, pEfc->mPos);
        switch (pEfc->mRno0) {
        case 0:
            pEfc->mRno0++;
        case 1:
            if (!pEfc->mpObj) {
                break;
            }
            if (pEfc->mpObj->m1b == 1) {
                pEfc->mStatus |= 0x8000;
            } else {
                sceVu0CopyVector(tmp, pEfc->mOfs);
                sceVu0ApplyMatrix(tmp, pEfc->mpObj->mpMtx, tmp);
                sceVu0CopyVector(pEfc->mPos, tmp);
            }
            pEfc->mRadius = ((RAND_STEP2() & 0x1f) + 0x70) * pEfc->mRadius_base >> 7;
            break;
        }
        break;
    case 1:
        efc0f01_multipex_toach((classEFC0F *)pEfc);
        break;
    }
}

#endif
