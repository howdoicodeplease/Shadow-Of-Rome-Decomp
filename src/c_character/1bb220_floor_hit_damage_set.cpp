// Recovered from c_character.cpp: floor_hit_damage_set at 0x1bb220, 312 bytes.
// small thread: floor_hit_damage_set (uses vu0.h Vu0FloatToInt)

#ifndef RECOVERED_FLOOR_HIT_DAMAGE_SET_CPP
#define RECOVERED_FLOOR_HIT_DAMAGE_SET_CPP

// classCHARACTER::floor_hit_damage_set  0x1bb220  (312 bytes)  from c_character.cpp
// Fall damage on landing: coming down head first (basic action) deals 15x
// the fall speed and marks the cut result; any other landing faster than
// 35 deals 10x.  Both mark the character as hit (mCondition2 bit 16).

#include "include/vu0.h"

struct EM_RES_INFO {
    unsigned char _pad_0[0xa];
    unsigned char head_jnt;         // +0xa
    unsigned char foot_jnt;         // +0xb
};

extern EM_RES_INFO **DAT_00432c40[];

class classCHARACTER {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[0x30 - 0xa];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0xe0 - 0x38];
    sceVu0FMATRIX *mpMtx;           // +0xe0
    unsigned char _pad_e4[0x448 - 0xe4];
    unsigned long mAction;          // +0x448
    unsigned char _pad_450[0x46e - 0x450];
    unsigned char mCut_result;      // +0x46e
    unsigned char _pad_46f[0x67c - 0x46f];
    signed char mNo_fall_damage_flag; // +0x67c

    void floor_hit_damage_set(float spd_y);
    void com_damage_life_set(unsigned long attr, int damage);
};

void classCHARACTER::floor_hit_damage_set(float spd_y)
{
    int jnt_no0;
    int jnt_no1;

    if (mNo_fall_damage_flag == 0) {
        jnt_no0 = DAT_00432c40[mRes_group][mRes_id]->foot_jnt;
        jnt_no1 = DAT_00432c40[mRes_group][mRes_id]->head_jnt;
        if ((mAction & 7) < 4 && mpMtx[jnt_no0][3][1] > mpMtx[jnt_no1][3][1]) {
            if (spd_y < 0.0f) {
                mCut_result = 8;
                com_damage_life_set(0x1000000, -Vu0FloatToInt(spd_y) * 15);
                mCondition2 |= 0x10000;
            }
        } else if (spd_y < -35.0f) {
            com_damage_life_set(0, -Vu0FloatToInt(spd_y) * 10);
            mCondition2 |= 0x10000;
        }
    }
}

#endif
