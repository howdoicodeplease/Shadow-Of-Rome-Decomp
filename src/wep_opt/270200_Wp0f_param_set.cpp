// Recovered from wep_opt.cpp: Wp0f_param_set at 0x270200, 412 bytes.
// Wp0f param set

// Recovered from wep_opt.cpp: Wp0f_param_set at 0x270200, 412 bytes.
// Spawns a thrown weapon 0f (object 24, or 15 when the low type bits are
// set) for its thrower. It starts at the thrower's hand (raised by the
// thrower's offset from its hand height while condition bit 27 is set),
// aims at the target when there is one (otherwise along the thrower's
// heading), takes the thrower's throw speeds, applies one step of motion
// with gravity 0.8 and starts it in state 11/6.

#ifndef RECOVERED_WP0F_PARAM_SET_CPP
#define RECOVERED_WP0F_PARAM_SET_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x40];
    sceVu0FMATRIX *mpMat;           // +0xe0
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x450];
    float mThrow_spd;               // +0x504
    float mThrow_spd_y;             // +0x508
    short mThrow_rot_x;             // +0x50c
    unsigned char _pad_50e[0x12];
    classOBJ_MODEL *mpWep_model;    // +0x520
};

class classWEAPON {
public:
    unsigned char _pad_0[24];
    unsigned char mRno0;            // +0x18
    unsigned char mRno1;            // +0x19
    unsigned char _pad_1a[0x22a];
    float mSpd_x;                   // +0x244
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[8];
    float mGravity;                 // +0x254
    float mSpd_y;                   // +0x258
    unsigned char _pad_25c[0x128];
    classCHARACTER *mpOwner;        // +0x384
    classCHARACTER *mpParent;       // +0x388
    unsigned char _pad_38c[0x34];
    sceVu0FVECTOR mPos0;            // +0x3c0
    short mRot_x;                   // +0x3d0
    short mRot_y;                   // +0x3d2
    short mRot_z;                   // +0x3d4
    unsigned char _pad_3d6[10];
    unsigned char m3e0;             // +0x3e0
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind);
};

extern classWORK_MAN DAT_004e69e0;

short Dir_get(float x0, float z0, float x1, float z1);
void Pos_set2(float (*pos)[4], int dir, float spd_x, float spd_y, float spd_z);

classWEAPON *Wp0f_param_set(int type, classCHARACTER *pParent, classOBJ_MODEL *pTarget)
{
    classWEAPON *pWep;
    int id;

    if ((type & 0xf) == 0) id = 24; else id = 15;
    if ((pWep = (classWEAPON *)DAT_004e69e0.malloc(4, id, 0, 0)) != 0) {
        pWep->mpParent = pParent;
        pWep->mpOwner = pParent;
        if (pParent->mCondition & 0x8000000) {
            sceVu0CopyVector(pWep->mPos0, pParent->mPos);
            pWep->mPos0[1] += pParent->mpWep_model->mpMat[5][3][1] - pParent->mPos[1];
        } else {
            sceVu0CopyVector(pWep->mPos0, pParent->mpWep_model->mpMat[5][3]);
        }
        pWep->mRot_x = -pParent->mThrow_rot_x;
        if (pTarget) {
            pWep->mRot_y = Dir_get(pWep->mPos0[0], pWep->mPos0[2], pTarget->mPos[0], pTarget->mPos[2]);
        } else {
            pWep->mRot_y = pParent->mDir_y;
        }
        pWep->mRot_z = 0;
        pWep->mSpd_x = pParent->mThrow_spd;
        pWep->mSpd_z = pParent->mThrow_spd_y;
        pWep->mGravity = 0.8f;
        pWep->mSpd_y = 0.0f;
        Pos_set2((float (*)[4])pWep->mPos0, pWep->mRot_y, 0.0f, pWep->mSpd_x, pWep->mSpd_z);
        pWep->mSpd_x -= pWep->mGravity;
        pWep->mSpd_z -= pWep->mSpd_y;
        if (pWep->mSpd_z < 0.0f) {
            pWep->mSpd_z = 0.0f;
        }
        pWep->m3e0 = 3;
        pWep->mRno0 = 11;
        pWep->mRno1 = 6;
    }
    return pWep;
}

#endif
