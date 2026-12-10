// Recovered from c_camera_ctrl.cpp: move_type20 at 0x25cff0, 912 bytes.

#ifndef RECOVERED_MOVE_TYPE20_CPP
#define RECOVERED_MOVE_TYPE20_CPP

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::move_type20 at 0x25cff0,
// 912 bytes. A camera that orbits the player 68 units out from a point 160
// above the player's feet. It starts behind the player; the shoulder buttons
// turn it (direction flipped by the camera-reverse option), the right stick
// tilts it within 384 of level, and the camera is placed at the orbit point.

#include "include/vu0.h"

struct CAMERA_WORK {
    sceVu0FVECTOR mPos;             // +0x0
    unsigned char _pad_10[0x10];
    short mDir_x;                   // +0x20
    short mDir_y;                   // +0x22
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
};

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    CAMERA_WORK * mpCam;            // +0x8
    unsigned char _pad_c[0x84];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x40];
    unsigned int mPad_key_on;       // +0xe0
    unsigned char _pad_e4[0x12];
    short mCam_analog_ry;           // +0xf6
    unsigned char _pad_f8[4];
    short mAux_dir_x;               // +0xfc
    short mAux_dir_y;               // +0xfe
    unsigned char _pad_100[0x1c];
    float mAux_dis;                 // +0x11c
    unsigned char _pad_120[0x20];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0x3a];
    signed char mCtrl_rno0;         // +0x17e

    int move_type20(classPLAYER * pPl);
};

extern unsigned int DAT_004ea16c;
extern unsigned char DAT_0055140d;
extern float DAT_004232f0[];

static inline void cam_rate_move(classCAMERA_CTRL * pCc, float rate)
{
    if (pCc->mAux_rate < rate) {
        pCc->mAux_rate += 1.0f;
        if (pCc->mAux_rate > rate) {
            pCc->mAux_rate = rate;
        }
    } else {
        pCc->mAux_rate -= 1.0f;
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

static inline float SinF(int a)
{
    return DAT_004232f0[a & 0xfff];
}

static inline float CosF(int a)
{
    return DAT_004232f0[(a + 0x400) & 0xfff];
}

int classCAMERA_CTRL::move_type20(classPLAYER * pPl)
{
    short spd;

    DAT_004ea16c &= ~0x100000;
    cam_rate_move(this, 1.0f);
    switch (mCtrl_rno0) {
    case 0:
        mCtrl_rno0++;
        mpCam->mDir_x = 0;
        mAux_dir_x = 0;
        mAux_dir_y = (pPl->mDir_y + 0x800) & 0xfff;
    case 1:
        sceVu0CopyVector(mPos, pPl->mPos);
        mPos[1] += 160.0f;
        mAux_dir_x = 0;
        cam_rate_move(this, 0.3f);
        spd = (DAT_0055140d & 1) ? -16 : 16;
        if (mPad_key_on & 0x4000) {
            mAux_dir_y += spd;
        } else if (mPad_key_on & 0x8000) {
            mAux_dir_y -= spd;
        }
        mAux_dis = 0.0f;
        mPos[0] += 68.0f * SinF(mAux_dir_y) * CosF(mAux_dir_x);
        mPos[2] += 68.0f * CosF(mAux_dir_y) * CosF(mAux_dir_x);
        mPos[1] += 68.0f * SinF(mAux_dir_x);
        mPos[3] = 1.0f;
        mpCam->mDir_x -= (short)(mCam_analog_ry / 8);
        if (mpCam->mDir_x < mAux_dir_x - 384) {
            mpCam->mDir_x = mAux_dir_x - 384;
        } else if (mpCam->mDir_x > mAux_dir_x + 384) {
            mpCam->mDir_x = mAux_dir_x + 384;
        }
        mpCam->mDir_y = mAux_dir_y;
        mpCam->mPos[0] = mPos[0];
        mpCam->mPos[2] = mPos[2];
        mpCam->mPos[1] = mPos[1];
        break;
    }
    return 0;
}

#endif
