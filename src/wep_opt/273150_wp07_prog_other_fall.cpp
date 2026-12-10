// Recovered from wep_opt.cpp: wp07_prog_other_fall at 0x273150, 848 bytes.
// wp07 other fall

// Recovered from wep_opt.cpp: wp07_prog_other_fall at 0x273150, 848 bytes.
// Weapon 07 falling on its own: follows its root joint and measures how far
// it moved this frame. Step 0 sets up hit work 0 as a falling-object hit
// (radius 400, facing its heading). Step 1 takes durability from qualifying
// hits on works 0 and 1 and from direct damage, sprays a maul effect and
// sound (or a lighter effect and sound below a hit power of 1e8) where its
// physics body was hit, and keeps hit work 0 armed only while it is still
// moving more than 5 units a frame. It marks itself moving or resting.

#ifndef RECOVERED_WP07_PROG_OTHER_FALL_CPP
#define RECOVERED_WP07_PROG_OTHER_FALL_CPP

#include "include/vu0.h"

class classEFFECT;

class classWORK_CORE {
public:
    unsigned char _pad_0[1];
    unsigned char mKind;            // +0x1
};

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x5f];
    void *mpOwner;                  // +0x60
    short mDir;                     // +0x64
    unsigned char _pad_66[2];
    short mDamage;                  // +0x68
    unsigned char _pad_6a[2];
    short mPower;                   // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned long mHit_attr;        // +0x78
    unsigned char mHit_type;        // +0x80
    unsigned char _pad_81[7];
    classWORK_CORE *mpHit_work;     // +0x88
    unsigned char _pad_8c[0x24];
    unsigned long mAttr2;           // +0xb0
};

class classHIT {
public:
    unsigned char _pad_0[1];
    HIT_WORK *get_hit_work_adr(int id);
};

class classHIT_MAN {
public:
    unsigned char _pad_0[2];
    int hit_entry(classHIT *pHit);
};

class classPHYSICS {
public:
    unsigned char _pad_0[1];
    unsigned char get_hit_pos(unsigned int jnt_no, float *hit_pos);
    float get_hit_power(unsigned int jnt_no);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;            // +0x15
    unsigned char _pad_16[0xa];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mOld_pos;         // +0xa0
    unsigned char _pad_b0[2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2c];
    sceVu0FMATRIX *mpMat;           // +0xe0
    unsigned char _pad_e4[0x150];
    classPHYSICS *mpPhysics;        // +0x234
    unsigned char _pad_238[0x14a];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x5d];
    unsigned char m3e1;             // +0x3e1
    unsigned char _pad_3e2[0xce];
    classHIT mHit;                  // +0x4b0

    int life_set(int mode, int dmg);
    int damage_check(unsigned int id, int flag);
};

extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));

float Vu0_distance(float *v0, float *v1);
unsigned int Set_maul_efc(float *pos);
classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);
void se_call(unsigned int id, unsigned int work, float *pos, unsigned int flag, signed char vol, unsigned char pan);

void wp07_prog_other_fall(classWEAPON *pWep)
{
    HIT_WORK *pHit_wk;
    sceVu0FVECTOR hit_pos;
    float dist;
    unsigned long attr;
    int damage;

    sceVu0CopyVector(pWep->mPos, pWep->mpMat[0][3]);
    dist = Vu0_distance(pWep->mPos, pWep->mOld_pos);
    switch (pWep->mRno1) {
    case 0:
        pWep->mHit.get_hit_work_adr(0)->mFlag = 0;
        pWep->mHit.get_hit_work_adr(0)->mpOwner = pWep;
        pWep->mHit.get_hit_work_adr(0)->mDamage = 0;
        pWep->mHit.get_hit_work_adr(0)->mPower = 400;
        pWep->mHit.get_hit_work_adr(0)->mHit_type = 8;
        pWep->mHit.get_hit_work_adr(0)->mDir = pWep->mDir_y;
        pWep->mHit.get_hit_work_adr(0)->mAttr = ((unsigned long)896 << 32) | 0x1000020;
        pWep->mHit.get_hit_work_adr(0)->mAttr2 = (unsigned long)16 << 32;
        pWep->mRno1++;
        break;
    case 1:
        pHit_wk = pWep->mHit.get_hit_work_adr(0);
        if (pHit_wk != 0 && pHit_wk->mFlag) {
            attr = pHit_wk->mHit_attr;
            if ((attr & ((unsigned long)0x80000000 << 32)) && (attr & ((unsigned long)0xf00000 << 32)) &&
                pHit_wk->mpHit_work->mKind) {
                pWep->life_set(1, 0);
            }
        }
        damage = pWep->damage_check(1, 1);
        if (damage) {
            pWep->life_set(0, -damage);
        }
        pHit_wk = pWep->mHit.get_hit_work_adr(1);
        if (pHit_wk != 0 && pHit_wk->mFlag) {
            attr = pHit_wk->mHit_attr;
            if ((attr & ((unsigned long)0x80000000 << 32)) && (attr & ((unsigned long)0xf00000 << 32)) &&
                pHit_wk->mpHit_work->mKind) {
                pWep->life_set(1, 0);
            }
        }
        if (pWep->mpPhysics->get_hit_pos(0, hit_pos)) {
            if (!(pWep->mpPhysics->get_hit_power(0) <= 1e8f)) {
                Set_maul_efc(hit_pos);
                se_call(0x7080600, (unsigned int)pWep, hit_pos, 0, 0, 0);
            } else {
                Set_all_tbl_efc_pos(8, 0x8000, hit_pos);
                se_call(0x6080600, (unsigned int)pWep, hit_pos, 0, 0, 0);
            }
        }
        pWep->mHit.get_hit_work_adr(0)->mFlag = 0;
        if (pWep->mLife > 0) {
            if (!(dist <= 5.0f)) {
                pWep->mHit.get_hit_work_adr(0)->mFlag = 1;
            }
            DAT_004b1c08.hit_entry(&pWep->mHit);
            pWep->m3e1 = 0;
        }
        break;
    }
    if (!(dist <= 5.0f)) {
        pWep->mCondition |= 2;
    } else {
        pWep->mCondition |= 1;
    }
}

#endif
