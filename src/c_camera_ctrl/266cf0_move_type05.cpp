// Recovered from c_camera_ctrl.cpp: move_type05 at 0x266cf0, 548 bytes.

#ifndef RECOVERED_MOVE_TYPE05_CPP
#define RECOVERED_MOVE_TYPE05_CPP

// Draft for classCAMERA_CTRL::move_type02 at 0x266cf0, 548 bytes.

#include "include/vu0.h"

struct CAMERA_WORK {
    sceVu0FVECTOR mPos;             // +0x0
    unsigned char _pad_10[0x10];
    short mDir_x;                   // +0x20
    short mDir_y;                   // +0x22
};

class classPLAYER;

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    CAMERA_WORK * mpCam;            // +0x8
    unsigned char _pad_c[0xec];
    short mCam_analog_lx;           // +0xf8
    short mCam_analog_ly;           // +0xfa
    unsigned char _pad_fc[0x44];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0xc];
    sceVu0FVECTOR mLook;            // +0x150

    int get_inclusion_cam_pos(float * center_pos);

    int move_type05(classPLAYER * pPl);
};

extern float DAT_004232f0[];

static inline void cam_rate_move(classCAMERA_CTRL * pCc, float rate, float spd)
{
    if (pCc->mAux_rate < rate) {
        pCc->mAux_rate += spd;
        if (pCc->mAux_rate > rate) {
            pCc->mAux_rate = rate;
        }
    } else {
        pCc->mAux_rate -= spd;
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

int classCAMERA_CTRL::move_type05(classPLAYER * pPl)
{
    unsigned short dir_y_rev;
    float dist;

    dir_y_rev = (mpCam->mDir_y + 2048) & 0xfff;
    cam_rate_move(this, 0.9f, 1.0f);
    mpCam->mDir_y = get_inclusion_cam_pos(mLook);
    mLook[1] += 90.0f;
    dist = mLook[3];
    if (dist < 250.0f) {
        dist = 250.0f;
    }
    mpCam->mDir_x = -1024.0f + 1408.0f / (1.0f + dist / 800.0f);
    mpCam->mPos[0] = mLook[0] + -1.0f * dist * Sin(dir_y_rev) * Cos(mpCam->mDir_x);
    mpCam->mPos[2] = mLook[2] + -1.0f * dist * Cos(dir_y_rev) * Cos(mpCam->mDir_x);
    mpCam->mPos[1] = mLook[1] + -1.0f * dist * Sin(mpCam->mDir_x);
    mpCam->mPos[3] = 1.0f;
    return 0;
}

#endif
