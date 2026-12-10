// Recovered from wep_opt.cpp: Wp0b_param_set at 0x271e90, 484 bytes.
// Wp0b param set (character)

#ifndef RECOVERED_WP0B_PARAM_SET_CPP
#define RECOVERED_WP0B_PARAM_SET_CPP

// Recovered from wep_opt.cpp: Wp0b_param_set (int, classCHARACTER *) at
// 0x271e90, 484 bytes.
// Spawns a thrown weapon 0b for its thrower: object 11, 13 or 253 by the low
// type bits. It starts at the thrower's hand joint (looked up from the
// thrower's kind and type; raised by the thrower's offset from that joint's
// height while condition bit 27 is set), aims at the thrower's target in
// that state (otherwise along its heading), takes the thrower's throw speeds,
// applies one step of motion and starts it in state 11/6 with the type.

#ifndef RECOVERED_WP0B_PARAM_SET_CHAR_CPP
#define RECOVERED_WP0B_PARAM_SET_CHAR_CPP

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
    unsigned char _pad_0[8];
    unsigned char mKind;            // +0x8
    unsigned char mType;            // +0x9
    unsigned char _pad_a[0x16];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2c];
    sceVu0FMATRIX *mpMat;           // +0xe0
    unsigned char _pad_e4[0x420];
    float mThrow_spd;               // +0x504
    float mThrow_spd_y;             // +0x508
    unsigned char _pad_50c[0xc];
    classOBJ_MODEL *mpTarget;       // +0x518
};

class classWEAPON {
public:
    unsigned char _pad_0[24];
    unsigned char mRno0;            // +0x18
    unsigned char mRno1;            // +0x19
    unsigned char mRno2;            // +0x1a
    unsigned char _pad_1b[0x229];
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
extern unsigned char **DAT_00432c40[];

short Dir_get(float x0, float z0, float x1, float z1);
void Pos_set2(float (*pos)[4], int dir, float spd_x, float spd_y, float spd_z);

classWEAPON *Wp0b_param_set(int type, classCHARACTER *pParent)
{
    classWEAPON *pWep;
    int id;
    int jnt_no;

    switch (type & 0xf) {
    case 0:
        id = 11;
        break;
    case 1:
    case 2:
        id = 13;
        break;
    case 3:
        id = 253;
        break;
    }
    if ((pWep = (classWEAPON *)DAT_004e69e0.malloc(4, id, 0, 0)) != 0) {
        pWep->mpParent = pParent;
        pWep->mpOwner = pParent;
        jnt_no = *DAT_00432c40[pParent->mKind][pParent->mType];
        if (pParent->mCondition & 0x8000000) {
            sceVu0CopyVector(pWep->mPos0, pParent->mPos);
            pWep->mPos0[1] += pParent->mpMat[jnt_no][3][1] - pParent->mPos[1];
        } else {
            sceVu0CopyVector(pWep->mPos0, pParent->mpMat[jnt_no][3]);
        }
        pWep->mRot_x = 0;
        if ((pParent->mCondition & 0x8000000) && pParent->mpTarget) {
            pWep->mRot_y = Dir_get(pWep->mPos0[0], pWep->mPos0[2], pParent->mpTarget->mPos[0], pParent->mpTarget->mPos[2]);
        } else {
            pWep->mRot_y = pParent->mDir_y;
        }
        pWep->mRot_z = 0;
        pWep->mSpd_x = pParent->mThrow_spd;
        pWep->mSpd_z = pParent->mThrow_spd_y;
        pWep->mGravity = 0.8f;
        pWep->mSpd_y = 0.0f;
        Pos_set2((float (*)[4])pWep->mPos0, pWep->mRot_y, 0.0f, pWep->mSpd_x, pWep->mSpd_z);
        pWep->m3e0 = 1;
        pWep->mRno0 = 11;
        pWep->mRno1 = 6;
        pWep->mRno2 = type;
    }
    return pWep;
}

#endif

#endif
