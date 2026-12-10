// Recovered from c_camera_ctrl.cpp: move_type14 at 0x262d70, 920 bytes.

#ifndef RECOVERED_MOVE_TYPE14_CPP
#define RECOVERED_MOVE_TYPE14_CPP

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::move_type14 at 0x262d70,
// 920 bytes. A free-look camera that faces the target direction: the right
// stick input is smoothed into two offsets, the camera yaw turns toward the
// target direction minus the horizontal offset and its pitch toward the
// pitch offset, and the camera is placed mAux_dis behind the look point.

#include "include/vu0.h"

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
    unsigned char _pad_c[0x84];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x54];
    short mCam_analog_rx;           // +0xf4
    short mCam_analog_ry;           // +0xf6
    unsigned char _pad_f8[4];
    short mAux_dir_x;               // +0xfc
    unsigned char _pad_fe[0x1e];
    float mAux_dis;                 // +0x11c
    unsigned char _pad_120[0x20];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0xc];
    sceVu0FVECTOR mLook;            // +0x150
    unsigned char _pad_160[0x10];
    short mCam_target_dir_y;        // +0x170
    unsigned char _pad_172[0xc];
    signed char mCtrl_rno0;         // +0x17e

    int move_type14(void);
};

extern unsigned int DAT_004ea16c;
extern short DAT_004b1cc8 __attribute__((section(".sdata")));
extern short DAT_004b1ccc __attribute__((section(".sdata")));
extern float DAT_004232f0[];

extern "C" short Dir_move_rate(short, short, float);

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

static inline float Sin(short a)
{
    return DAT_004232f0[a & 0xfff];
}

static inline float Cos(short a)
{
    return DAT_004232f0[(a + 0x400) & 0xfff];
}

int classCAMERA_CTRL::move_type14(void)
{
    short ang;
    int ret = 0;

    ang = (mpCam->mDir_y + 0x800) & 0xfff;
    if (mCtrl_rno0 == 0) {
        mCtrl_rno0 = 1;
        DAT_004b1cc8 = 0;
        DAT_004b1ccc = 0;
    }
    DAT_004b1cc8 += (short)((mCam_analog_rx - DAT_004b1cc8) / 16);
    DAT_004b1ccc += (short)((mCam_analog_ry - DAT_004b1ccc) / 16);
    DAT_004ea16c &= ~0x100000;
    cam_rate_move(this, 1.0f);
    ang = Dir_move_rate(ang, mCam_target_dir_y - DAT_004b1cc8 * 8, mAux_rate);
    {
        short d = mAux_dir_x + (DAT_004b1ccc * -640) / 128;
        mpCam->mDir_x = Dir_move_rate(mpCam->mDir_x, d, mAux_rate);
    }
    sceVu0CopyVector(mLook, mPos);
    mpCam->mDist = mAux_dis;
    mpCam->mDir_y = (ang + 0x800) & 0xfff;
    mpCam->mPos[0] = mLook[0] + -1.0f * mpCam->mDist * Sin(ang) * Cos(mpCam->mDir_x);
    mpCam->mPos[2] = mLook[2] + -1.0f * mpCam->mDist * Cos(ang) * Cos(mpCam->mDir_x);
    mpCam->mPos[1] = mLook[1] + -1.0f * mpCam->mDist * Sin(mpCam->mDir_x);
    mpCam->mPos[3] = 1.0f;
    return ret;
}

#endif
