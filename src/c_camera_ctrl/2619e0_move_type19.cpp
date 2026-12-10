// Recovered from c_camera_ctrl.cpp: move_type19 at 0x2619e0, 964 bytes.
// Fable clean C

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::move_type19 at 0x2619e0, 964 bytes.

#ifndef RECOVERED_MOVE_TYPE19_CPP
#define RECOVERED_MOVE_TYPE19_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);

struct CAMERA_WORK {
    sceVu0FVECTOR mPos;             // +0x0
    unsigned char _pad_10[0x10];
    short mDir_x;                   // +0x20
    short mDir_y;                   // +0x22
    unsigned char _pad_24[0x14];
    float mDist;                    // +0x38
};

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    CAMERA_WORK * mpCam;            // +0x8
    unsigned char _pad_c[0xce - 0xc];
    short mDir_y_old;               // +0xce
    unsigned char _pad_d0[0xda - 0xd0];
    short mPad_delay_y;             // +0xda
    short mPad_delay_timer;         // +0xdc
    unsigned char _pad_de[0x140 - 0xde];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0x150 - 0x144];
    sceVu0FVECTOR mLook;            // +0x150
    int move_type19(float * cam_pos, float * tgt_pos);
};

extern float DAT_004232f0[];

extern "C" short Calc_homing_dir_y2(float, float, float, float, short, short);
extern "C" float FUN_0011f840(float, float);

static inline void cam_rate_move(classCAMERA_CTRL * pCc, float rate, float step)
{
    if (pCc->mAux_rate < rate) {
        pCc->mAux_rate += step;
        if (pCc->mAux_rate > rate) {
            pCc->mAux_rate = rate;
        }
    } else {
        pCc->mAux_rate -= step;
        if (pCc->mAux_rate < rate) {
            pCc->mAux_rate = rate;
        }
    }
    if (pCc->mAux_rate > 1.0f) {
        pCc->mAux_rate = 1.0f;
    } else if (pCc->mAux_rate < 0.0f) {
        pCc->mAux_rate = 0.0f;
    }
}

static inline float Sin(short a)
{
    return DAT_004232f0[a & 0xfff];
}

static inline float Cos(short a)
{
    return DAT_004232f0[(a + 0x400) & 0xfff];
}

int classCAMERA_CTRL::move_type19(float * cam_pos, float * tgt_pos)
{
    int hit_result = 0;
    short dir_y_rev;
    float height;
    float dist;

    cam_rate_move(this, 0.2f, 0.2f);
    dir_y_rev = mpCam->mDir_y + 2048;
    dir_y_rev += Calc_homing_dir_y2(tgt_pos[0], tgt_pos[2], cam_pos[0], cam_pos[2], dir_y_rev, 2048);
    height = (120.0f + cam_pos[1]) - (160.0f + tgt_pos[1]);
    dist = sqrtf((cam_pos[2] - tgt_pos[2]) * (cam_pos[2] - tgt_pos[2]) + (cam_pos[0] - tgt_pos[0]) * (cam_pos[0] - tgt_pos[0]));
    mpCam->mDir_x = (int)(651.8986f * FUN_0011f840(height, dist));
    sceVu0CopyVector(mLook, cam_pos);
    mpCam->mDist = 120.0f + sqrtf((tgt_pos[0] - cam_pos[0]) * (tgt_pos[0] - cam_pos[0]) + (tgt_pos[2] - cam_pos[2]) * (tgt_pos[2] - cam_pos[2]));
    mpCam->mDir_y = (dir_y_rev + 0x800) & 0xfff;
    mpCam->mPos[0] = mLook[0] + -1.0f * mpCam->mDist * Sin(dir_y_rev) * Cos(mpCam->mDir_x);
    mpCam->mPos[2] = mLook[2] + -1.0f * mpCam->mDist * Cos(dir_y_rev) * Cos(mpCam->mDir_x);
    mpCam->mPos[1] = mLook[1] + -1.0f * mpCam->mDist * Sin(mpCam->mDir_x);
    mpCam->mPos[3] = 1.0f;
    if (mPad_delay_timer < 180) {
        mPad_delay_y += (short)(mpCam->mDir_y - mDir_y_old);
    }
    return hit_result;
}

#endif
