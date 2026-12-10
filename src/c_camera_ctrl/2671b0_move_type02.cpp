// Recovered from c_camera_ctrl.cpp: move_type02 at 0x2671b0, 648 bytes.

#ifndef RECOVERED_MOVE_TYPE02_CPP
#define RECOVERED_MOVE_TYPE02_CPP

// Draft for classCAMERA_CTRL::move_type02 at 0x2671b0, 648 bytes.

#include "include/vu0.h"

struct CAMERA_WORK {
    sceVu0FVECTOR mPos;             // +0x0
    unsigned char _pad_10[0x10];
    short mDir_x;                   // +0x20
    short mDir_y;                   // +0x22
};

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    CAMERA_WORK * mpCam;            // +0x8
    unsigned char _pad_c[0xec];
    short mCam_analog_lx;           // +0xf8
    short mCam_analog_ly;           // +0xfa
    unsigned char _pad_fc[0x44];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0x3a];
    signed char mCtrl_rno0;         // +0x17e

    int move_type02(float * pos, short dir_x, short dir_y, float dist);
};

extern unsigned int DAT_004ea16c;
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

int classCAMERA_CTRL::move_type02(float * pos, short dir_x, short dir_y, float dist)
{
    short dir;

    DAT_004ea16c &= ~0x100000;
    cam_rate_move(this, 0.0f, 1.0f);
    switch (mCtrl_rno0) {
    case 0:
        mCtrl_rno0++;
        mpCam->mDir_x = dir_x;
        mpCam->mDir_y = dir_y;
    case 1:
        mpCam->mDir_x -= (short)(mCam_analog_ly / 8);
        if (mpCam->mDir_x < dir_x - 320) {
            mpCam->mDir_x = dir_x - 320;
        } else if (mpCam->mDir_x > dir_x + 384) {
            mpCam->mDir_x = dir_x + 384;
        }
        mpCam->mDir_y -= (short)(mCam_analog_lx / 8);
        if (mpCam->mDir_y < dir_y - 384) {
            mpCam->mDir_y = dir_y - 384;
        } else if (mpCam->mDir_y > dir_y + 384) {
            mpCam->mDir_y = dir_y + 384;
        }
        dir = (mpCam->mDir_y - 2048) & 0xfff;
        mpCam->mPos[0] -= ((mpCam->mPos[0] - pos[0]) + dist * Sin(dir)) / 4.0f;
        mpCam->mPos[2] -= ((mpCam->mPos[2] - pos[2]) + dist * Cos(dir)) / 4.0f;
        mpCam->mPos[1] -= ((mpCam->mPos[1] - pos[1]) + dist * Sin(mpCam->mDir_x)) / 4.0f;
        break;
    }
    return 0;
}

#endif
