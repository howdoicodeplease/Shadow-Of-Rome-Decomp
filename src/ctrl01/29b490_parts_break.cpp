// Recovered from ctrl01.cpp: parts_break at 0x29b490, 300 bytes.
// small thread: parts_break

#ifndef RECOVERED_PARTS_BREAK_CPP
#define RECOVERED_PARTS_BREAK_CPP

// parts_break  0x29b490  (300 bytes)  from ctrl01.cpp
// Break the chariot apart: joints 11..19 get their world matrices and
// fly off forward under physics; the model then stops drawing whole.

#include "include/vu0.h"

class classPHYSICS {
public:
    void physics_jnt_enable(unsigned int jnt_no, float *speed, float rot_speed);
};

struct JNT_WK {
    sceVu0FMATRIX mLocal;            // +0x00
    unsigned char _pad_40[0xd0 - 0x40];
    float (*pParent_mtx)[4];         // +0xd0
    unsigned char _pad_d4[0xe0 - 0xd4];
};

class classOM {
public:
    unsigned char _pad_0[0x50];
    unsigned int mFlag;              // +0x50
    unsigned char _pad_54[0xd0 - 0x54];
    JNT_WK *pJnt;                    // +0xd0
    unsigned char _pad_d4[0xe0 - 0xd4];
    sceVu0FMATRIX *pMtx;             // +0xe0
    unsigned char _pad_e4[0x234 - 0xe4];
    classPHYSICS *pPhysics;          // +0x234
    unsigned char _pad_238[0x248 - 0x238];
    int m248;                        // +0x248
    unsigned char _pad_24c[0x28c - 0x24c];
    unsigned int m28c;               // +0x28c
};

class CTRL01_FREE {
public:
    unsigned char _pad_0[0x10];
    classOM *pOm;                    // +0x10
    unsigned char _pad_14[0x34 - 0x14];
    int life_r;                      // +0x34
    int life_l;                      // +0x38
};

class classCTRL {
public:
    unsigned char _pad_0[0xb2];
    short mRot_y;                    // +0xb2
    unsigned char _pad_b4[0x248 - 0xb4];
    float mSpeed;                    // +0x248
    unsigned char _pad_24c[0x3a4 - 0x24c];
    CTRL01_FREE *mpFree;             // +0x3a4
};

void RotVectorY(float *, float *, short);

void parts_break(classCTRL *pCtrl)
{
    CTRL01_FREE *pCf;
    int i;
    sceVu0FVECTOR speed;

    pCf = pCtrl->mpFree;
    for (i = 11; i < 20; i++) {
        sceVu0MulMatrix(pCf->pOm->pMtx[i], pCf->pOm->pJnt[i].pParent_mtx, pCf->pOm->pJnt[i].mLocal);
        speed[0] = 0.0f;
        speed[1] = 0.0f;
        speed[2] = pCtrl->mSpeed * 0.1f;
        speed[3] = 1.0f;
        RotVectorY(speed, speed, pCtrl->mRot_y);
        pCf->pOm->pPhysics->physics_jnt_enable(i, speed, 0.8f);
    }
    pCf->pOm->mFlag |= 0x20;
    pCf->pOm->m28c |= 1;
    pCf->pOm->m248 = 0;
    pCf->life_l = 0;
    pCf->life_r = 0;
}

#endif
