// Recovered from c_camera_ctrl.cpp: move_type03 at 0x266f20, 652 bytes.

#ifndef RECOVERED_MOVE_TYPE03_CPP
#define RECOVERED_MOVE_TYPE03_CPP

// Draft for classCAMERA_CTRL::move_type03 at 0x266f20, 652 bytes.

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
    unsigned char _pad_144[0x34];
    short mTimer;                   // +0x178
    unsigned char _pad_17a[4];
    signed char mCtrl_rno0;         // +0x17e
    unsigned char _pad_17f[3];
    unsigned char mFlag;            // +0x182

    int move_type03(float * pos, short dir_x, short dir_y, float dist);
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

int classCAMERA_CTRL::move_type03(float * pos, short dir_x, short dir_y, float dist)
{
    unsigned short dir;
    short e;
    short r;

    dir = (mpCam->mDir_y + 2048) & 0xfff;
    cam_rate_move(this, 0.3f, 1.0f);
    DAT_004ea16c &= ~0x100000;
    switch (mCtrl_rno0) {
    case 0:
        mCtrl_rno0 = 1;
        mTimer = 20;
        mFlag |= 1;
    case 1:
        if (mTimer > 0) {
            mTimer--;
        } else {
            mCtrl_rno0 = 2;
            mFlag &= ~1;
        }
        break;
    case 2:
        break;
    }
    e = (short)(dir + dir_y) & 0xfff;
    if (e < 2048) {
        r = e / 4;
    } else {
        r = -((4096 - e) / 4);
    }
    dir -= r;
    if (dir_x > 2047) {
        dir_x -= 4096;
    }
    mpCam->mPos[0] = pos[0] + dist * Sin(dir);
    mpCam->mPos[2] = pos[2] + dist * Cos(dir);
    mpCam->mPos[1] = pos[1] + dist * Sin(mpCam->mDir_x);
    mpCam->mDir_x -= (short)(mpCam->mDir_x - dir_x);
    mpCam->mDir_y = (dir + 2048) & 0xfff;
    return 0;
}

#endif
