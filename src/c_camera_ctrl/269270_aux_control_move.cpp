// Recovered from c_camera_ctrl.cpp: aux_control_move at 0x269270, 256 bytes.

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::aux_control_move at 0x269270, 256 bytes.
// While auxiliary camera control is active, sets its lock flags, target
// position and angles, and moves the blend rate toward `rate` (in [0, 1])
// by at most 1.0, clamped to [0, 1]. Returns 1 if active, else 0.

#ifndef RECOVERED_AUX_CONTROL_MOVE_CPP
#define RECOVERED_AUX_CONTROL_MOVE_CPP

#include "include/vu0.h"

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mAux_pos;     // +0x90
    unsigned char _pad_a0[252 - 0xa0];
    short mAux_dir_x; // +0xfc
    short mAux_dir_y; // +0xfe
    unsigned char _pad_100[0x140 - 0x100];
    float mAux_rate;            // +0x140
    unsigned char _pad_144[0x182 - 0x144];
    unsigned char mStatus_flg; // +0x182

    int aux_control_move(float *pos, short dir_x, short dir_y, float rate, unsigned char flag);
};

int classCAMERA_CTRL::aux_control_move(float *pos, short dir_x, short dir_y, float rate, unsigned char flag)
{
    if (mStatus_flg & 4) {
        if (flag) {
            mStatus_flg |= 0x18;
        } else {
            mStatus_flg &= ~0x18;
        }
        sceVu0CopyVector(mAux_pos, pos);
        mAux_dir_x = dir_x;
        mAux_dir_y = dir_y;
        if (rate >= 0.0f && rate <= 1.0f) {
            if (mAux_rate < rate) {
                mAux_rate += 1.0f;
                if (mAux_rate > rate) {
                    mAux_rate = rate;
                }
            } else {
                mAux_rate -= 1.0f;
                if (mAux_rate < rate) {
                    mAux_rate = rate;
                }
            }
            if (mAux_rate > 1.0f) {
                mAux_rate = 1.0f;
            } else if (mAux_rate < 0.0f) {
                mAux_rate = 0.0f;
            }
        }
        return 1;
    }
    return 0;
}

#endif
