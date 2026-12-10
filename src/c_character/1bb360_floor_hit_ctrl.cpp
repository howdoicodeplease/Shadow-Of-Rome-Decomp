// Recovered from c_character.cpp: floor_hit_ctrl at 0x1bb360, 612 bytes.

#ifndef RECOVERED_FLOOR_HIT_CTRL_CPP
#define RECOVERED_FLOOR_HIT_CTRL_CPP

// Recovered from c_character.cpp: classCHARACTER::floor_hit_ctrl at 0x1bb360, 612 bytes.
// Keeps a character on the floor. On the ground it snaps to the floor when it
// is within 30 units above it (60 while in certain states), and reports a
// fall (returns 1) when the floor drops away further than that, unless the
// character is held. In the air it lands once it reaches the floor while not
// rising. A landing from a normal or short jump can cause fall damage: when
// the character comes down head first (in a basic state) it takes 15 times
// its fall speed and is marked as hit on the head; otherwise a landing faster
// than 35 deals 10 times the fall speed. Landing clears the jump and the fall
// speed. The motion's floor plane is then updated from the floor result.

#include "include/vu0.h"

struct EM_RES_INFO {
    unsigned char _pad_0[0xa];
    unsigned char head_jnt;         // +0xa
    unsigned char foot_jnt;         // +0xb
};

extern EM_RES_INFO ** DAT_00432c40[];

class classMOTION_BASE {
public:
    unsigned char _pad_0[0x20];
    sceVu0FVECTOR mFloor_norm;      // +0x20
    int mFloor_flag;                // +0x30

    void plane_equational_value_get(float x, float y, float z);
};

class classCHARACTER {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[0x16];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x58];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x40];
    sceVu0FMATRIX * mpMtx;          // +0xe0
    unsigned char _pad_e4[0x138];
    classMOTION_BASE * mpMotion;    // +0x21c
    unsigned char _pad_220[0x24];
    float mSpd_y;                   // +0x244
    unsigned char _pad_248[0x200];
    unsigned long mAction;          // +0x448
    unsigned char _pad_450[0x1e];
    unsigned char mCut_result;      // +0x46e
    unsigned char _pad_46f[0x59];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0xc7];
    sceVu0FVECTOR mFloor_norm;      // +0x590
    unsigned char _pad_5a0[0xdc];
    signed char mNo_fall_damage_flag; // +0x67c

    int floor_hit_ctrl(void);
};

int Obstruct_floor_check(classCHARACTER *pChar, float *pHeight, float *floor_norm);
extern "C" void com_damage_life_set(classCHARACTER *, unsigned long, int);

int classCHARACTER::floor_hit_ctrl(void)
{
    int flag;
    int floor_at_no;
    float y0;
    float y1;
    EM_RES_INFO * pInfo;
    int foot;
    float spd;
    int head;

    int jump;

    flag = 0;
    floor_at_no = Obstruct_floor_check(this, &y0, mFloor_norm);
    if (floor_at_no) {
        jump = mJump_flag;
        if (jump == 0) {
            if (mCondition2 & 0x4fe) {
                y1 = 60.0f;
            } else {
                y1 = 30.0f;
            }
            if (mPos[1] - y0 > y1) {
                if (!(mCondition & 0x1000000000UL)) {
                    flag = 1;
                }
            } else {
                mPos[1] = y0;
            }
        } else if (mPos[1] <= y0) {
            spd = mSpd_y;
            if (spd <= 0.0f && (signed char)jump < 2) {
                if (mNo_fall_damage_flag == 0) {
                    pInfo = DAT_00432c40[mRes_group][mRes_id];
                    foot = pInfo->foot_jnt;
                    head = pInfo->head_jnt;
                    if ((mAction & 7) < 4 && mpMtx[foot][3][1] > mpMtx[head][3][1]) {
                        if (spd < 0.0f) {
                            mCut_result = 8;
                            com_damage_life_set(this, 0x1000000, -Vu0FloatToInt(spd) * 15);
                            mCondition2 |= 0x10000;
                        }
                    } else if (spd < -35.0f) {
                        com_damage_life_set(this, 0, -Vu0FloatToInt(spd) * 10);
                        mCondition2 |= 0x10000;
                    }
                }
                mSpd_y = 0.0f;
                mJump_flag = 0;
                mPos[1] = y0;
            }
        }
        }
    if (mpMotion != 0) {
        mpMotion->mFloor_flag = floor_at_no;
        sceVu0CopyVector(mpMotion->mFloor_norm, mFloor_norm);
        mpMotion->plane_equational_value_get(mPos[0], mPos[1], mPos[2]);
    }
    return flag;
}

#endif
