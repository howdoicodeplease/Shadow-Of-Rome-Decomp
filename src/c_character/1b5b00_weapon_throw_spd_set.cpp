// Recovered from c_character.cpp: weapon_throw_spd_set at 0x1b5b00, 956 bytes.
// group2: weapon_throw_spd_set (object overload)

#ifndef RECOVERED_WEAPON_THROW_SPD_SET_CPP
#define RECOVERED_WEAPON_THROW_SPD_SET_CPP

// Recovered from c_character.cpp: classCHARACTER::weapon_throw_spd_set at 0x1b5b00, 956 bytes.
// Throw speed for a weapon aimed at an object. The weapon kind picks the
// forward speed and gravity (arrows only while the arrow flag is set;
// returns -1 for weapons that cannot be thrown). When the target is a
// character the aim point is raised to its chest (or neck for the second
// kind); the launch height comes from the height difference, lowered along
// the thrower's pitch for the hand weapons. The speed is then solved by the
// float overload.

#ifndef RECOVERED_WEAPON_THROW_SPD_SET_OBJ_CPP
#define RECOVERED_WEAPON_THROW_SPD_SET_OBJ_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);

struct EM_RES_INFO {
    unsigned char _pad_0[0xa];
    unsigned char neck_jnt;         // +0xa
    unsigned char chest_jnt;        // +0xb
};

extern EM_RES_INFO ** DAT_00432c40[];
extern float DAT_004232f0[];

class classOBJ_MODEL {
public:
    unsigned char mFlag;            // +0x0
    unsigned char mType;            // +0x1
    unsigned char _pad_2[6];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[0x94 - 0xa];
    float mPos_y;                   // +0x94
    unsigned char _pad_98[0xe0 - 0x98];
    sceVu0FMATRIX * mpMtx;          // +0xe0
};

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x4e8 - 0xa0];
    unsigned long mCondition;       // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x4cc - 0xa0];
    signed char mArrow_flag;        // +0x4cc
    unsigned char _pad_4cd[0x50c - 0x4cd];
    short mAng_x;                   // +0x50c
    int weapon_throw_spd_set(classOBJ_MODEL * pObj, float rate, float grav_y, float grav_z, float * pSpd_y, float * pSpd_z, float throw_y, float target_y);
    int weapon_throw_spd_set(classOBJ_MODEL * pObj, classWEAPON * pWep, float * pSpd_y, float * pSpd_z);
};

static inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }

int classCHARACTER::weapon_throw_spd_set(classOBJ_MODEL * pObj, classWEAPON * pWep, float * pSpd_y, float * pSpd_z)
{
    float rate;
    float grav_y;
    float grav_z;
    float throw_y;
    float target_y;

    target_y = 0.0f;
    if (pWep->mCondition & 0x200000000000) {
        if (mArrow_flag > 0) {
            rate = 40.0f;
            grav_y = 0.8f;
            grav_z = 0.0f;
            if (pObj && pObj->mType < 4) {
                target_y = 2.0f * (pObj->mpMtx[DAT_00432c40[pObj->mRes_group][pObj->mRes_id]->chest_jnt][3][1] - pObj->mPos_y) / 3.0f;
            }
            throw_y = pWep->mPos[1] - mPos[1];
        } else {
            return -1;
        }
    } else if (pWep->mCondition & 0x400000000000) {
        rate = 24.0f;
        grav_y = 0.8f;
        grav_z = 0.0f;
        if (pObj && pObj->mType < 4) {
            target_y = 0.8f * (pObj->mpMtx[DAT_00432c40[pObj->mRes_group][pObj->mRes_id]->neck_jnt][3][1] - pObj->mPos_y);
        }
        throw_y = 60.0f + (pWep->mPos[1] - mPos[1]);
    } else if (!(pWep->mCondition & 0x8000)) {
        return -1;
    } else {
        switch (pWep->mCondition & 0xc00) {
        case 0:
            rate = 36.0f;
            grav_y = 0.8f;
            grav_z = 0.4f;
            if (pObj && pObj->mType < 4) {
                target_y = pObj->mpMtx[DAT_00432c40[pObj->mRes_group][pObj->mRes_id]->chest_jnt][3][1] - pObj->mPos_y;
            }
            break;
        case 0x400:
            rate = 24.0f;
            grav_y = 0.8f;
            grav_z = 0.0f;
            if (pObj && pObj->mType < 4) {
                target_y = pObj->mpMtx[DAT_00432c40[pObj->mRes_group][pObj->mRes_id]->chest_jnt][3][1] - pObj->mPos_y;
            }
            break;
        case 0x800:
            rate = 18.0f;
            grav_y = 0.8f;
            grav_z = 0.0f;
            if (pObj && pObj->mType < 4) {
                target_y = pObj->mpMtx[DAT_00432c40[pObj->mRes_group][pObj->mRes_id]->chest_jnt][3][1] - pObj->mPos_y;
            }
            break;
        default:
            return -1;
        }
        {
            throw_y = (pWep->mPos[1] - mPos[1]) - sqrtf((mPos[0] - pWep->mPos[0]) * (mPos[0] - pWep->mPos[0]) + (mPos[2] - pWep->mPos[2]) * (mPos[2] - pWep->mPos[2])) * SIN(-mAng_x);
        }
        if (throw_y < 0.0f) {
            throw_y = 0.0f;
        }
    }
    return weapon_throw_spd_set(pObj, rate, grav_y, grav_z, pSpd_y, pSpd_z, throw_y, target_y);
}

#endif

#endif
