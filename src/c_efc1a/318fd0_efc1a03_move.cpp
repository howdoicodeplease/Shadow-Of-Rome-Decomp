// Recovered from c_efc1a.cpp: efc1a03_move at 0x318fd0, 252 bytes.
// effect id computed before the position pointer

#ifndef RECOVERED_EFC1A03_MOVE_CPP
#define RECOVERED_EFC1A03_MOVE_CPP

#include "include/vu0.h"

class classEFFECT;

class classOBJ_MODEL {
public:
    unsigned char mFlag; // +0x0
    unsigned char _pad_1[31];
    unsigned long long mStatus; // +0x20
    unsigned char _pad_28[104];
    sceVu0FVECTOR mPos; // +0x90
};

class classEFC1A {
public:
    unsigned char _pad_0[16];
    unsigned short mFlag; // +0x10
    unsigned char _pad_12[18];
    unsigned short mId; // +0x24
    unsigned char _pad_26[6];
    unsigned char mR; // +0x2c
    unsigned char _pad_2d[19];
    classOBJ_MODEL * mpObj; // +0x40
    unsigned char _pad_44[12];
    sceVu0FVECTOR mPos; // +0x50
    unsigned char _pad_60[48];
    unsigned char mEnd; // +0x90
    unsigned char _pad_91[1];
    unsigned char mTimer; // +0x92
    void efc1a03_move(void);
};

classEFFECT * Set_all_tbl_efc_pos(unsigned short id, unsigned int attr, float * pos);

void classEFC1A::efc1a03_move(void)
{
    float * pFrnd;

    if (mEnd == 0) {
        if ((mpObj->mFlag & 0x18) || (mpObj->mStatus & ((unsigned long)0x200 << 32)) == 0) {
            mFlag |= 0x8000;
            return;
        }
    }
    sceVu0CopyVector(mPos, mpObj->mPos);
    switch (mR) {
    case 0:
        mTimer = 1;
        mR = 1;
    case 1:
        if (mEnd) {
            mFlag |= 0x8000;
            break;
        }
        if (--mTimer == 0) {
            mTimer = 30;
            unsigned short id = mId + 13;
            pFrnd = mpObj->mPos;
            Set_all_tbl_efc_pos(id, 1024, pFrnd);
        }
        break;
    }
}

#endif
