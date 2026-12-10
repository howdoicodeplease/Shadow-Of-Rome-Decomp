// Recovered from c_efc0e.cpp: efc0e00_move at 0x1d0f00, 540 bytes.

#ifndef RECOVERED_EFC0E00_MOVE_CPP
#define RECOVERED_EFC0E00_MOVE_CPP

// Recovered from c_efc0e.cpp: classEFC0E::efc0e00_move at 0x1d0f00, 540 bytes.
// Weapon fire spark: follows the weapon it is attached to, transforming its
// offset by the weapon's matrix (relative to the holder's joint for weapon
// type 6). It ends when the weapon is gone (flag bit 34) or no longer burning;
// otherwise it emits one rising particle per frame at its position.

#include "include/vu0.h"

union DWORD {
    unsigned long d;
    unsigned int w[2];
    unsigned char b[8];
};

struct WEP_HOLDER {
    unsigned char _pad_0[0x34];
    float mPos[3];                  // +0x34
};

class classWEAPON {
public:
    unsigned char _pad_0[0x1b];
    unsigned char mFire;            // +0x1b
    unsigned char _pad_1c[0x14];
    unsigned long mCondition;       // +0x30
    unsigned char _pad_38[0xa8];
    sceVu0FMATRIX *mpMat;           // +0xe0
    unsigned char _pad_e4[0x2b5];
    signed char mType;              // +0x399
    unsigned char _pad_39a[0x176];
    WEP_HOLDER *mpHolder;           // +0x510
};

class classEFC0E {
public:
    unsigned char _pad_0[16];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x32];
    classWEAPON *mpWep;             // +0x44
    unsigned char _pad_48[8];
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    unsigned char _pad_70[0x20];
    sceVu0FVECTOR mOfs;             // +0x90
    void efc0e00_move(void);
};

extern int DAT_004ec270;
extern "C" void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
void Set_particle(unsigned long Data0, unsigned long Data1, unsigned long Data2, float Speed, float Range, float * Pos, float * Add);

#define SPR ((float *)0x70000000)
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void classEFC0E::efc0e00_move(void)
{
    DWORD data0;
    DWORD data1;
    int flag;
    sceVu0FVECTOR add;

    flag = 0;
    sceVu0CopyVector(mPos_old, mPos);
    if (mpWep != 0) {
        if (!(mpWep->mCondition & 0x400000000UL)) {
            if (mpWep->mType == 6) {
                SPR[0] = mOfs[0] - mpWep->mpHolder->mPos[0];
                SPR[1] = mOfs[1] - mpWep->mpHolder->mPos[1];
                SPR[2] = mOfs[2] - mpWep->mpHolder->mPos[2];
                SPR[3] = 1.0f;
                sceVu0ApplyMatrix(SPR, *mpWep->mpMat, SPR);
            } else {
                sceVu0CopyVector(SPR, mOfs);
                sceVu0ApplyMatrix(SPR, *mpWep->mpMat, SPR);
            }
        } else {
            mpWep = 0;
            flag = 1;
        }
    }
    sceVu0CopyVector(mPos, SPR);
    if (!flag) {
        if (mpWep->mFire == 1)
            flag = 1;
    }
    if (flag) {
        mStatus |= 0x8000;
        return;
    }
    data0.w[0] = 3072;
    data1.b[0] = (RAND_STEP() & 2) + 2;
    data0.w[1] = 0x7f18407f;
    data1.b[1] = 0;
    data1.b[2] = 1;
    data1.b[3] = 6;
    data1.w[1] = 0x0fff07ff;
    add[3] = 0.0f;
    add[2] = 0.0f;
    add[1] = 0.2f;
    add[0] = 0.0f;
    Set_particle(data0.d, data1.d, 0, 0.4f, 0.0f, mPos, add);
}

#endif
