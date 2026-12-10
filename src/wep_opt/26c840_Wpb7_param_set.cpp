// Recovered from wep_opt.cpp: Wpb7_param_set at 0x26c840, 436 bytes.
// Wpb7 param set

// Recovered from wep_opt.cpp: Wpb7_param_set at 0x26c840, 436 bytes.
// Throws weapon b7: spawns a flying copy of the held weapon pWep0 (same
// type) at the thrower's hand joint (raised by the thrower's offset from that
// joint's height while condition bit 27 is set), pitched by the thrower's
// throw angle and aimed at its target in that state (otherwise along its
// heading), with the throw speeds, gravity 0.8 and drag 0.4. The held weapon
// loses one durability point and switches to mode 13 when it runs out.

#ifndef RECOVERED_WPB7_PARAM_SET_CPP
#define RECOVERED_WPB7_PARAM_SET_CPP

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
    short mThrow_rot_x;             // +0x50c
    unsigned char _pad_50e[0xa];
    classOBJ_MODEL *mpTarget;       // +0x518
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x2
    unsigned char _pad_3[21];
    unsigned char mRno0;            // +0x18
    unsigned char mRno1;            // +0x19
    unsigned char mRno2;            // +0x1a
    unsigned char _pad_1b[0x229];
    float mSpd_x;                   // +0x244
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[8];
    float mGravity;                 // +0x254
    float mSpd_y;                   // +0x258
    unsigned char _pad_25c[0x124];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    classCHARACTER *mpOwner;        // +0x384
    classCHARACTER *mpParent;       // +0x388
    unsigned char _pad_38c[0x34];
    sceVu0FVECTOR mPos0;            // +0x3c0
    short mRot_x;                   // +0x3d0
    short mRot_y;                   // +0x3d2
    short mRot_z;                   // +0x3d4
    unsigned char _pad_3d6[10];
    unsigned char m3e0;             // +0x3e0

    int life_set(int mode, int dmg);
    void status_set(int mode);
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind);
};

extern classWORK_MAN DAT_004e69e0;
extern unsigned char **DAT_00432c40[];

short Dir_get(float x0, float z0, float x1, float z1);

classWEAPON *Wpb7_param_set(classCHARACTER *pParent, classWEAPON *pWep0)
{
    classWEAPON *pWep1;
    int jnt_no;

    if ((pWep1 = (classWEAPON *)DAT_004e69e0.malloc(4, pWep0->mType, 0, 0)) != 0) {
        pWep1->mpOwner = pParent;
        jnt_no = *DAT_00432c40[pParent->mKind][pParent->mType];
        if (pParent->mCondition & 0x8000000) {
            sceVu0CopyVector(pWep1->mPos0, pParent->mPos);
            pWep1->mPos0[1] += pParent->mpMat[jnt_no][3][1] - pParent->mPos[1];
        } else {
            sceVu0CopyVector(pWep1->mPos0, pParent->mpMat[jnt_no][3]);
        }
        pWep1->mRot_x = -pParent->mThrow_rot_x;
        if ((pParent->mCondition & 0x8000000) && pParent->mpTarget) {
            pWep1->mRot_y = Dir_get(pWep1->mPos0[0], pWep1->mPos0[2], pParent->mpTarget->mPos[0], pParent->mpTarget->mPos[2]);
        } else {
            pWep1->mRot_y = pParent->mDir_y;
        }
        pWep1->mRot_z = 0;
        pWep1->mSpd_x = pParent->mThrow_spd;
        pWep1->mSpd_z = pParent->mThrow_spd_y;
        pWep1->mGravity = 0.8f;
        pWep1->mSpd_y = 0.4f;
        pWep1->m3e0 = 3;
        pWep1->mRno0 = 11;
        pWep1->mRno1 = 6;
        pWep0->life_set(0, -1);
        if (pWep0->mLife == 0) {
            pWep0->status_set(13);
        }
    }
    return pWep1;
}

#endif
