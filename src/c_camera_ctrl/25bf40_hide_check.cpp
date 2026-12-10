// Recovered from c_camera_ctrl.cpp: hide_check at 0x25bf40, 2080 bytes.

// classCAMERA_CTRL::hide_check at 0x25bf40, 2080 bytes.
// Keeps the camera from being hidden behind scenery. For camera types 5 to
// 7 it first eases the camera distance into range and, while the pad's
// camera keys are not held and the camera is close, turns the camera back
// toward its target direction. Then it casts a line from the target out to
// the camera position. If that line hits the scene, the camera is pulled
// in to the hit point, the aux rate eases back to 1, and it returns 1.

#ifndef RECOVERED_HIDE_CHECK_CPP
#define RECOVERED_HIDE_CHECK_CPP

#include "include/vu0.h"

#pragma inline_depth(8)

class classADJ_SCR_MAN;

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
    CAMERA_WORK *mpCam;             // +0x8
    unsigned char _pad_c[4];
    sceVu0FVECTOR mPos;             // +0x10
    unsigned char _pad_20[0xac];
    short mDir_x_old;               // +0xcc
    unsigned char _pad_ce[0xc];
    short mPad_delay_y;             // +0xda
    unsigned char _pad_dc[4];
    unsigned int mPad_key_on;       // +0xe0
    unsigned char _pad_e4[0x5c];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0x2c];
    short mCam_target_dir_y;        // +0x170
    unsigned char _pad_172[0x10];
    unsigned char mStatus_flg;      // +0x182
    int hide_check(float *tgt_pos, unsigned char type, unsigned int flag);
};

extern classADJ_SCR_MAN *DAT_004bd8c0;
extern float DAT_004232f0[];
extern "C" float sqrtf(float);
int Adj_scr_line_check(classADJ_SCR_MAN *pMan, unsigned int flag, float *v0, float *v1, void *cross, void *nrm);

static inline float Sin(short a)
{
    return DAT_004232f0[a & 0xfff];
}

static inline float Cos(short a)
{
    return DAT_004232f0[(a + 0x400) & 0xfff];
}

static inline short dir_chg_get(short diff, short max)
{
    short chg;

    diff &= 0xfff;
    if (diff < 2048) {
        chg = diff / 8;
        if (chg > max) {
            chg = max;
        }
    } else {
        chg = -((4096 - diff) / 8);
        if (chg < -max) {
            chg = -max;
        }
    }
    return chg;
}

static inline short dir_y_chg_get(short diff)
{
    short chg;

    diff &= 0xfff;
    chg = 0;
    if (diff > 200 && diff < 2048) {
        chg = dir_chg_get(diff - 200, 64);
    } else if (diff < 3896 && diff >= 2048) {
        chg = dir_chg_get(diff + 200, 64);
    }
    return chg;
}

static inline void cam_rate_move(classCAMERA_CTRL *pCc, float rate)
{
    if (pCc->mAux_rate < rate) {
        pCc->mAux_rate += 0.3f;
        if (pCc->mAux_rate > rate) {
            pCc->mAux_rate = rate;
        }
    } else {
        pCc->mAux_rate -= 0.3f;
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

int classCAMERA_CTRL::hide_check(float *tgt_pos, unsigned char type, unsigned int flag)
{
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_normal;
    sceVu0FVECTOR pos0;
    int ret;
    float pl_cam_dist;
    unsigned short dir_y_rev;
    unsigned short dir_x_ofs;
    short dir_y_chg;

    ret = 0;
    pl_cam_dist = mpCam->mDist;
    dir_y_rev = (mpCam->mDir_y + 2048) & 0xfff;
    dir_x_ofs = mpCam->mDir_x;
    if (mStatus_flg & 0x20) {
        flag |= 8;
    } else {
        flag &= ~8;
    }
    switch (type) {
    case 6:
        pl_cam_dist = sqrtf((tgt_pos[0] - mPos[0]) * (tgt_pos[0] - mPos[0]) +
                            (tgt_pos[1] - mPos[1]) * (tgt_pos[1] - mPos[1]) +
                            (tgt_pos[2] - mPos[2]) * (tgt_pos[2] - mPos[2]));
        if (pl_cam_dist > 450.0f) {
            pl_cam_dist *= 0.94f;
        } else if (pl_cam_dist < 220.0f) {
            pl_cam_dist *= 1.1f;
        }
        mpCam->mDir_x = mDir_x_old;
        if (!(mPad_key_on & 0xf000) && pl_cam_dist < 180.0f) {
            mpCam->mDir_x = (mpCam->mDir_x - (short)-dir_chg_get(2560 - mpCam->mDir_x, 8)) & 0xfff;
        }
        break;
    case 5:
    case 7:
        pl_cam_dist = sqrtf((tgt_pos[0] - mPos[0]) * (tgt_pos[0] - mPos[0]) +
                            (tgt_pos[1] - mPos[1]) * (tgt_pos[1] - mPos[1]) +
                            (tgt_pos[2] - mPos[2]) * (tgt_pos[2] - mPos[2]));
        if (pl_cam_dist > 450.0f) {
            pl_cam_dist *= 0.98f;
        } else if (pl_cam_dist < 140.0f) {
            pl_cam_dist *= 1.02f;
        }
        if (!(mPad_key_on & 0xf000) && pl_cam_dist < 180.0f) {
            if (type == 5) {
                dir_y_chg = -dir_y_chg_get(mCam_target_dir_y - dir_y_rev);
            } else {
                dir_y_chg = -dir_y_chg_get(mCam_target_dir_y - mpCam->mDir_y);
            }
            mpCam->mDir_y = (mpCam->mDir_y - dir_y_chg) & 0xfff;
            mPad_delay_y -= dir_y_chg;
        }
        break;
    case 4:
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    default:
        goto end;
    }
    pos0[0] = tgt_pos[0] + -1.0f * (10.0f + pl_cam_dist) * Sin(dir_y_rev) * Cos(dir_x_ofs);
    pos0[2] = tgt_pos[2] + -1.0f * (10.0f + pl_cam_dist) * Cos(dir_y_rev) * Cos(dir_x_ofs);
    pos0[1] = tgt_pos[1] + -1.0f * (10.0f + pl_cam_dist) * Sin(dir_x_ofs);
    pos0[3] = 1.0f;
    if (Adj_scr_line_check(DAT_004bd8c0, flag, pos0, tgt_pos, is_pos, is_normal) & 7) {
        cam_rate_move(this, 1.0f);
        ret = 1;
        pl_cam_dist = sqrtf((tgt_pos[0] - is_pos[0]) * (tgt_pos[0] - is_pos[0]) +
                            (tgt_pos[1] - is_pos[1]) * (tgt_pos[1] - is_pos[1]) +
                            (tgt_pos[2] - is_pos[2]) * (tgt_pos[2] - is_pos[2]));
        pl_cam_dist -= 10.0f;
    } else {
        ret = 0;
    }
    mpCam->mDist = pl_cam_dist;
end:
    return ret;
}

#endif
