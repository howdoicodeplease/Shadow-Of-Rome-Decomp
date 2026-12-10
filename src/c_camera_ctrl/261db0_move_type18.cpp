// Recovered from c_camera_ctrl.cpp: move_type18 at 0x261db0, 616 bytes.

#ifndef RECOVERED_MOVE_TYPE18_CPP
#define RECOVERED_MOVE_TYPE18_CPP

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::move_type18 at 0x261db0, 616 bytes.
// Camera type 18: a free-look camera at a fixed point. It clears flag
// 0x100000 in the camera flag word and moves the auxiliary blend rate toward
// 0.3. On the first frame it resets the look angles. Each frame it places
// the camera 100 units above pos and turns the look angles by a quarter of
// the right stick (ignoring a dead zone of 48), keeping each within +-256;
// the view faces opposite to dir_y plus the yaw offset. Always returns 0.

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
    unsigned char _pad_c[0xe8];
    short mCam_analog_rx;           // +0xf4
    short mCam_analog_ry;           // +0xf6
    unsigned char _pad_f8[4];
    short mAux_dir_x;               // +0xfc
    short mAux_dir_y;               // +0xfe
    unsigned char _pad_100[0x40];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0x3a];
    signed char mCtrl_rno0;         // +0x17e

    int move_type18(float * pos, short dir_y);
};

extern unsigned int DAT_004ea16c;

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

int classCAMERA_CTRL::move_type18(float * pos, short dir_y)
{
    short analog;

    DAT_004ea16c &= ~0x100000;
    cam_rate_move(this, 0.3f);
    switch (mCtrl_rno0) {
    case 0:
        mCtrl_rno0++;
        mAux_dir_x = 0;
        mAux_dir_y = 0;
    case 1:
        sceVu0CopyVector(mpCam->mPos, pos);
        mpCam->mPos[1] += 100.0f;
        analog = mCam_analog_ry;
        if ((analog < 0 ? -analog : analog) > 48) {
            mAux_dir_x -= (short)(analog / 4);
            if (mAux_dir_x > 256) {
                mAux_dir_x = 256;
            } else if (mAux_dir_x < -256) {
                mAux_dir_x = -256;
            }
        }
        analog = mCam_analog_rx;
        if ((analog < 0 ? -analog : analog) > 48) {
            mAux_dir_y -= (short)(analog / 4);
            if (mAux_dir_y > 256) {
                mAux_dir_y = 256;
            } else if (mAux_dir_y < -256) {
                mAux_dir_y = -256;
            }
        }
        mpCam->mDir_x = mAux_dir_x;
        mpCam->mDir_y = (dir_y + 2048 + mAux_dir_y) & 0xfff;
        break;
    }
    return 0;
}

#endif
