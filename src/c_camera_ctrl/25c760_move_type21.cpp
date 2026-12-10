// Recovered from c_camera_ctrl.cpp: move_type21 at 0x25c760, 2188 bytes.

#ifndef RECOVERED_MOVE_TYPE21_CPP
#define RECOVERED_MOVE_TYPE21_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classSND_ATR;

struct CAMERA_WORK {
    sceVu0FVECTOR mPos;             // +0x0
    unsigned char _pad_10[0x10];
    short mDir_x;                   // +0x20
    short mDir_y;                   // +0x22
    unsigned char _pad_24[0x14];
    float mDist;                    // +0x38
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x58];
    sceVu0FVECTOR mPos;             // +0x90
};

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    CAMERA_WORK * mpCam;            // +0x8
    unsigned char _pad_c[0xc0];
    short mDir_x_old;               // +0xcc
    unsigned char _pad_ce[6];
    float mDir_x_ofs;               // +0xd4
    unsigned char _pad_d8[8];
    unsigned int mPad_key_on;       // +0xe0
    unsigned char _pad_e4[0x10];
    short mCam_analog_rx;           // +0xf4
    unsigned char _pad_f6[0x4a];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0xc];
    sceVu0FVECTOR mLook;            // +0x150
    sceVu0FVECTOR mLook_base;       // +0x160
    unsigned char _pad_170[0x13];
    unsigned char mAdmin;           // +0x183

    int move_type21(classPLAYER * pPl);
};

extern unsigned int DAT_004ea16c;
extern float DAT_004232f0[];
extern short DAT_004b0d88[] __attribute__((section(".sdata")));
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));
extern classADJ_SCR_MAN *Adjline;

extern "C" int get_sndatr_id(classSND_ATR *, void *, float *, float);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int move_type06(classCAMERA_CTRL *, float *, unsigned short, unsigned short);
extern "C" int hide_check(classCAMERA_CTRL *, float *, unsigned char, unsigned int);
extern "C" float sqrtf(float);

static inline void cam_rate_move(classCAMERA_CTRL * pCc, float rate)
{
    if (pCc->mAux_rate < rate) {
        pCc->mAux_rate += 0.5f;
        if (pCc->mAux_rate > rate) {
            pCc->mAux_rate = rate;
        }
    } else {
        pCc->mAux_rate -= 0.5f;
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

static inline int dir_x_base(classCAMERA_CTRL * pCc)
{
    return pCc->mAdmin == 1 ? -50 : -140;
}

static inline float dist_base(classCAMERA_CTRL * pCc)
{
    return pCc->mAdmin == 1 ? 450.0f : 400.0f;
}

static inline float dist_up(classCAMERA_CTRL * pCc)
{
    return pCc->mAdmin == 1 ? -440.0f : -440.0f;
}

static inline float dist_down(classCAMERA_CTRL * pCc)
{
    return pCc->mAdmin == 1 ? -240.0f : -240.0f;
}

static inline short spd_limit(short spd)
{
    short ret = spd;

    if (spd > 16) {
        ret = 16;
    } else if (spd < -16) {
        ret = -16;
    } else {
        if (spd < 0) {
            spd = -spd;
        }
        if (spd < 2) {
            ret = 0;
        }
    }
    return ret;
}

static inline float cam_dist_get(classCAMERA_CTRL * pCc, short dir_x, float base, float up, float down, float now)
{
    float dist;

    dir_x &= 0xfff;
    if (dir_x > 2047) {
        dir_x -= 4096;
    }
    if (dir_x > dir_x_base(pCc)) {
        if (dir_x > dir_x_base(pCc) + 340) {
            dir_x = dir_x_base(pCc) + 340;
        }
        dist = base + up * (float)(dir_x_base(pCc) - dir_x) / (float)(dir_x_base(pCc) - 340);
    } else {
        if (dir_x < dir_x_base(pCc) - 640) {
            dir_x = dir_x_base(pCc) - 640;
        }
        dist = base + down * (float)(dir_x_base(pCc) - dir_x) / (float)(dir_x_base(pCc) + 640);
    }
    return dist - now;
}

static inline void cam_pos_set(float *dst, float *src, int dy, short dx, float dist)
{
    dst[0] = src[0] + -1.0f * dist * Sin(dy) * Cos(dx);
    dst[2] = src[2] + -1.0f * dist * Cos(dy) * Cos(dx);
    dst[1] = src[1] + -1.0f * dist * Sin(dx);
    dst[3] = 1.0f;
}

int classCAMERA_CTRL::move_type21(classPLAYER * pPl)
{
    short pl_dir_y;
    unsigned short dir_y_rev;
    int hit_result;
    short dir_x;
    unsigned char sndatr[16];
    float dist_chg_delay;
    float dist_tmp;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR hit_pos;
    sceVu0FVECTOR hit_nor;

    dir_y_rev = (mpCam->mDir_y + 0x800) & 0xfff;
    DAT_004ea16c &= ~0x100000;
    cam_rate_move(this, 1.0f);
    if (mPad_key_on & 0xc000) {
        dir_y_rev -= mCam_analog_rx / DAT_004b0d88[mAdmin];
    }
    dir_x = (short)dir_x_base(this) - mDir_x_old;
    if (dir_x < -2048) {
        dir_x += 4096;
    }
    if (dir_x > 16) {
        dir_x = 16;
    } else if (dir_x < -16) {
        dir_x = -16;
    } else if ((dir_x < 0 ? -dir_x : dir_x) < 2) {
        dir_x = 0;
    }
    mpCam->mDir_x += dir_x;
    get_sndatr_id(&DAT_004b1f54, sndatr, pPl->mPos, 1.0f);
    if (sndatr[0] == 6) {
        if (mpCam->mDir_x > -32) {
            mpCam->mDir_x = -32;
        }
    }
    dist_chg_delay = 0.01f;
    dir_x = (short)((float)mpCam->mDir_x - mDir_x_ofs);
    mpCam->mDist += dist_chg_delay * (cam_dist_get(this, dir_x, dist_base(this), dist_up(this), dist_down(this), mpCam->mDist));
    sceVu0CopyVector(mLook, pPl->mPos);
    mLook[0] = mLook_base[0];
    mLook[1] = pPl->mPos[1] + 50.0f;
    mLook[2] = mLook_base[2];
    dist_tmp = 160.0f;
    hit_result = 0;
    cam_pos_set(pos, mLook, dir_y_rev, 0, dist_tmp);
    if (Adj_scr_line_check(Adjline, 263, pos, mLook, hit_pos, hit_nor)) {
        dist_tmp = sqrtf((mLook[0] - hit_pos[0]) * (mLook[0] - hit_pos[0]) + (mLook[1] - hit_pos[1]) * (mLook[1] - hit_pos[1]) + (mLook[2] - hit_pos[2]) * (mLook[2] - hit_pos[2]));
    }
    if (!(mPad_key_on & 0x1000) && dist_tmp < 160.0f) {
        mLook[1] += 0.2f * (160.0f - dist_tmp);
        mpCam->mDir_y = (dir_y_rev + 0x800) & 0xfff;
        return move_type06(this, mLook, 0xfea0, dir_y_rev);
    }
    mpCam->mDir_y = (dir_y_rev + 0x800) & 0xfff;
    if (pPl->mCondition & 0x40000000) {
        hit_result = hide_check(this, mLook, 5, 263);
    } else if (pPl->mCondition2 & 8) {
        hit_result = hide_check(this, mLook, 4, 263);
    } else {
        hit_result = hide_check(this, mLook, 4, 263);
    }
    mpCam->mPos[0] = mLook[0] + -1.0f * mpCam->mDist * Sin(dir_y_rev) * Cos(mpCam->mDir_x);
    mpCam->mPos[2] = mLook[2] + -1.0f * mpCam->mDist * Cos(dir_y_rev) * Cos(mpCam->mDir_x);
    mpCam->mPos[1] = mLook[1] + -1.0f * mpCam->mDist * Sin(mpCam->mDir_x);
    mpCam->mPos[3] = 1.0f;
    return hit_result;
}

#endif
