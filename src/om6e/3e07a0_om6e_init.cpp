// Recovered from om6e.cpp: om6e_init at 0x3e07a0, 480 bytes.

#ifndef RECOVERED_OM6E_INIT_CPP
#define RECOVERED_OM6E_INIT_CPP

// Recovered from om6e.cpp: om6e_init at 0x3e07a0, 480 bytes.
// Sets up object 6e: swaps its model buffers, places it at its initial
// position (copying the initial position block into its world matrices),
// picks the parent joint by object id, records each joint's offset from the
// parent joint (relative to the parent's position), detaches from the parent
// and starts moving.

#include "include/vu0.h"

class classMODEL_BASE {
public:
    void swap_wb();
};

class classMODEL : public classMODEL_BASE {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x18];
    unsigned short mParts_num;      // +0x68
    unsigned short mJnt_num;        // +0x6a
    unsigned char _pad_6c[8];
    float (*mpJnt_offset)[4];       // +0x74
    unsigned char _pad_78[0x18];
    float (*mpWmat)[4][4];          // +0x90
    unsigned char _pad_94[0xd0];
    float (*mpWnmat)[4];            // +0x164
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x50];
    classMODEL mModel;              // +0x50
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x11];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_1b8[0x1c8];
    sceVu0FVECTOR mInit_pos;        // +0x390
    unsigned char _pad_3a0[0x2f0];
    classOBJ_MODEL *mpParent;       // +0x690
};

void om6e_move(classOM *pOm);

void om6e_init(classOM *pOm)
{
    int count0;
    int jnt_no0;

    if (&pOm->mModel != 0) {
        pOm->mModel.swap_wb();
    }
    sceVu0CopyVector(pOm->mModel.mPos, pOm->mInit_pos);
    sceVu0CopyMatrix((float (*)[4])pOm->mModel.mpWnmat[3], (float (*)[4])pOm->mInit_pos);
    switch (pOm->mId) {
    case 104:
    case 105:
        jnt_no0 = 7;
        break;
    case 121:
    case 107:
    case 109:
    case 111:
    case 113:
    case 101:
    case 103:
    case 99:
        jnt_no0 = 15;
        break;
    case 118:
        jnt_no0 = 10;
        break;
    default:
        jnt_no0 = 11;
        break;
    }
    for (count0 = 1; count0 < pOm->mModel.mJnt_num; count0++) {
        pOm->mModel.mpJnt_offset[count0][0] = pOm->mpParent->mModel.mpWmat[count0 + jnt_no0][3][0] - pOm->mpParent->mModel.mPos[0];
        pOm->mModel.mpJnt_offset[count0][1] = pOm->mpParent->mModel.mpWmat[count0 + jnt_no0][3][1] - pOm->mpParent->mModel.mPos[1];
        pOm->mModel.mpJnt_offset[count0][2] = pOm->mpParent->mModel.mpWmat[count0 + jnt_no0][3][2] - pOm->mpParent->mModel.mPos[2];
        pOm->mModel.mpJnt_offset[count0][3] = 1.0f;
    }
    pOm->mpParent = 0;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    om6e_move(pOm);
}

#endif
