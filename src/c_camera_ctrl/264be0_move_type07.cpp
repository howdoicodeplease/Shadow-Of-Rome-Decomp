// Recovered from c_camera_ctrl.cpp: move_type07 at 0x264be0, 7188 bytes.

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::move_type07 at 0x264be0,
// 7188 bytes. The standard follow camera: turns towards the player's facing
// (with a dead zone while locked on), tilts with the lock-on target height and
// the floor slope, scales the distance with the pitch, and falls back to
// move_type06 when a wall is close behind the look point.

#ifndef RECOVERED_MOVE_TYPE07_CPP
#define RECOVERED_MOVE_TYPE07_CPP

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
    unsigned char _pad_a0[0x638];
    classPLAYER * mpLockon;         // +0x6d8
};

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    CAMERA_WORK * mpCam;            // +0x8
    unsigned char _pad_c[2];
    unsigned char mPad_anarog_lock; // +0xe
    unsigned char _pad_f[0xb5];
    float mC4;                      // +0xc4
    unsigned char _pad_c8[4];
    short mDir_x_old;               // +0xcc
    unsigned char _pad_ce[6];
    float mDir_x_ofs;               // +0xd4
    unsigned char _pad_d8[8];
    unsigned int mPad_key_on;       // +0xe0
    unsigned int mPad_key_trg;      // +0xe4
    short mCenter_cam_timer;        // +0xe8
    short mCenter_cam_dir_y;        // +0xea
    unsigned char _pad_ec[8];
    short mCam_analog_rx;           // +0xf4
    short mCam_analog_ry;           // +0xf6
    unsigned char _pad_f8[0x3c];
    float mHeight;                  // +0x134
    unsigned char _pad_138[8];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0xc];
    sceVu0FVECTOR mLook;            // +0x150
    unsigned char _pad_160[0x10];
    short mCam_target_dir_y;        // +0x170
    unsigned char _pad_172[2];
    unsigned int mPl_camera_ctrl_flag; // +0x174
    unsigned char _pad_178[0xb];
    unsigned char mAdmin;           // +0x183

    int move_type07(classPLAYER * pPl);
};

extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00551411;
extern unsigned short DAT_004be2e8;
extern float DAT_004232f0[];
extern float DAT_00459380[];
extern float DAT_00459370[];
extern short DAT_004b0d88[] __attribute__((section(".sdata")));
extern short DAT_004b1cbc __attribute__((section(".sdata")));
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN *Adjline;

extern "C" float sqrtf(float);
extern "C" float FUN_0011f840(float, float);
extern "C" float FUN_0011f828(float);
extern "C" float FUN_0011f410(float);
extern "C" int Dir_diff_get(int, int);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);
extern "C" int get_sndatr_id(classSND_ATR *, void *, float *, float);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int move_type06(classCAMERA_CTRL *, float *, unsigned short, unsigned short);
extern "C" int hide_check(classCAMERA_CTRL *, float *, unsigned char, unsigned int);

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

static inline int dir_x_base(classCAMERA_CTRL * pCc)
{
    return pCc->mAdmin == 1 ? -50 : -140;
}

static inline short dir_chg_lim(short e, short lim)
{
    short r;
    if (e < 2048) {
        r = e / 8;
        if (r > lim) {
            r = lim;
        }
    } else {
        r = -((4096 - e) / 8);
        if (r < -lim) {
            r = -lim;
        }
    }
    return r;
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

int classCAMERA_CTRL::move_type07(classPLAYER * pPl)
{
    short pl_dir_y = mCam_target_dir_y;
    unsigned short dir_y_rev = (mpCam->mDir_y + 2048) & 0xfff;
    int hit_result;
    short dir_x;
    float dist_tmp0;
    int dird0;
    short dir_chg;
    short lock_dirx;
    sceVu0FVECTOR gndPos;
    sceVu0FVECTOR gndNorm;
    sceVu0FVECTOR posTmp;
    short c_ang;
    short n_ang;
    short d_dir_y;
    unsigned char sndatr[16];
    float dist_chg_delay;
    float dist_tmp;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR hit_pos;
    sceVu0FVECTOR hit_nor;

    DAT_004ea16c &= ~0x100000;
    if (mCenter_cam_timer == 0 && (mPad_key_trg & 0x80)) {
        mCenter_cam_timer = 40;
        mCenter_cam_dir_y = mCam_target_dir_y;
    } else if (mCenter_cam_timer > 0) {
        mCenter_cam_timer--;
    }
    if (mCenter_cam_timer > 0) {
        cam_rate_move(this, 1.0f, 0.2f);
        if (!(mPl_camera_ctrl_flag & 2)) {
            dir_chg = (short)(mCenter_cam_dir_y - dir_y_rev) & 0xfff;
            dir_y_rev += (dir_chg < 2048) ? (short)(dir_chg / 8) : (short)-((4096 - dir_chg) / 8);
        }
    } else if (pPl->mCondition & 0x44000000) {
        cam_rate_move(this, 1.0f, 0.2f);
        if (pPl->mpLockon) {
            dist_tmp0 = sqrtf((pPl->mpLockon->mPos[0] - pPl->mPos[0]) * (pPl->mpLockon->mPos[0] - pPl->mPos[0])
                            + (pPl->mpLockon->mPos[1] - pPl->mPos[1]) * (pPl->mpLockon->mPos[1] - pPl->mPos[1])
                            + (pPl->mpLockon->mPos[2] - pPl->mPos[2]) * (pPl->mpLockon->mPos[2] - pPl->mPos[2]));
            if (mPad_anarog_lock > ((DAT_00551411 & 1) ? 0 : 80)) {
                if (pPl->mCondition & 0x4000000) {
                    if (DAT_00551411 & 4) {
                        short lim = 415 - mPad_anarog_lock;
                        short d = (short)(pl_dir_y - dir_y_rev) & 0xfff;
                        short chg = 0;
                        if (lim < d && d < 2048) {
                            chg = dir_chg_lim((short)(d - lim) & 0xfff, 128);
                        } else if (d < 4096 - lim && !(d < 2048)) {
                            chg = dir_chg_lim((short)(d + lim) & 0xfff, 128);
                        }
                        dir_y_rev += (short)(int)chg;
                    } else {
                        short lim = 255 - mPad_anarog_lock;
                        short d = (short)(pl_dir_y - dir_y_rev) & 0xfff;
                        short chg = 0;
                        if (lim < d && d < 2048) {
                            chg = dir_chg_lim((short)(d - lim) & 0xfff, 128);
                        } else if (d < 4096 - lim && !(d < 2048)) {
                            chg = dir_chg_lim((short)(d + lim) & 0xfff, 128);
                        }
                        dir_y_rev += (short)(int)chg;
                    }
                }
            } else {
                dird0 = 2.0f + 0.1f * dist_tmp0;
                if (dird0 > 128) {
                    dird0 = 128;
                }
                {
                    short lim = 415 - mPad_anarog_lock;
                    short d = (short)(pl_dir_y - dir_y_rev) & 0xfff;
                    short chg = 0;
                    if (lim < d && d < 2048) {
                        chg = dir_chg_lim((short)(d - lim) & 0xfff, dird0);
                    } else if (d < 4096 - lim && !(d < 2048)) {
                        chg = dir_chg_lim((short)(d + lim) & 0xfff, dird0);
                    }
                    dir_y_rev += (short)(int)chg;
                }
                if (mPad_key_on & 0xc000) {
                    dir_y_rev -= mCam_analog_rx / DAT_004b0d88[mAdmin];
                }
            }
        } else {
            if ((mPl_camera_ctrl_flag & 1) && (DAT_00551411 & 1)) {
                dir_y_rev += (pPl->mCondition & 2) ? (short)(DAT_00459380[mAdmin] * Sin(pl_dir_y + 2048 - mpCam->mDir_y))
                                                   : (short)(DAT_00459370[mAdmin] * Sin(pl_dir_y + 2048 - mpCam->mDir_y));
            }
            if (!(mPl_camera_ctrl_flag & 2)) {
                dir_chg = (short)(pl_dir_y - dir_y_rev) & 0xfff;
                dir_y_rev += (dir_chg < 2048) ? (short)(dir_chg / 4) : (short)-((4096 - dir_chg) / 4);
            }
        }
    } else {
        if (pPl->mCondition2 & 0x1e) {
            cam_rate_move(this, 0.3f, 0.3f);
        } else {
            cam_rate_move(this, 0.7f, 0.3f);
        }
        if ((mPl_camera_ctrl_flag & 1) && (DAT_00551411 & 1)) {
            dir_y_rev += (pPl->mCondition & 2) ? (short)(DAT_00459380[mAdmin] * Sin(pl_dir_y + 2048 - mpCam->mDir_y))
                                               : (short)(DAT_00459370[mAdmin] * Sin(pl_dir_y + 2048 - mpCam->mDir_y));
        }
        if (mPad_key_on & 0xc000) {
            dir_y_rev -= mCam_analog_rx / DAT_004b0d88[mAdmin];
        }
    }
    dir_x = dir_x_base(this);
    if (pPl->mpLockon) {
        lock_dirx = (short)(651.8986f * FUN_0011f840(pPl->mpLockon->mPos[1] - pPl->mPos[1],
            sqrtf((pPl->mPos[0] - pPl->mpLockon->mPos[0]) * (pPl->mPos[0] - pPl->mpLockon->mPos[0])
                + (pPl->mPos[2] - pPl->mpLockon->mPos[2]) * (pPl->mPos[2] - pPl->mpLockon->mPos[2]))));
        if (lock_dirx > 80) {
            lock_dirx -= 80;
        } else if (lock_dirx < -80) {
            lock_dirx += 80;
        } else {
            lock_dirx = 0;
        }
        if (lock_dirx > 576) {
            lock_dirx = 576;
        } else if (lock_dirx < -576) {
            lock_dirx = -576;
        }
        dir_x += lock_dirx;
    }
    if (DAT_004be2e8 != 81 && (mPad_key_on & 0x3000) && !(pPl->mCondition & 0x44000000) && !(pPl->mCondition2 & 0x400000018)) {
        if (mPad_key_on & 0x1000) {
            dir_x += (short)(-mCam_analog_ry * 340 / 128);
        } else {
            dir_x += (short)(mCam_analog_ry * -640 / 128);
        }
    }
    mDir_x_ofs = dir_x_base(this);
    sceVu0CopyVector(posTmp, pPl->mPos);
    posTmp[1] += 20.0f;
    if (Adj_scr_floor_height_check(&DAT_004c8a60, posTmp, gndPos, gndNorm)) {
        sceVu0Normalize(gndNorm, gndNorm);
        if (!((gndNorm[0] < 0.0f ? -gndNorm[0] : gndNorm[0]) <= 0.0001f) || !((gndNorm[2] < 0.0f ? -gndNorm[2] : gndNorm[2]) <= 0.0001f)) {
            c_ang = Dir_diff_get((short)(651.8986f * FUN_0011f840(gndNorm[0], gndNorm[2])), dir_y_rev);
            n_ang = (short)(651.8986f * FUN_0011f828(gndNorm[1]));
            c_ang = (short)(0.6f * (n_ang * FUN_0011f410(3.1415927f * c_ang / 2048.0f)));
            if (c_ang < -256) {
                c_ang = -256;
            } else if (c_ang > 256) {
                c_ang = 256;
            }
        } else {
            c_ang = 0;
        }
        DAT_004b1cbc = DAT_004b1cbc + 0.05f * (c_ang - DAT_004b1cbc);
        dir_x -= DAT_004b1cbc;
    }
    dir_x = dir_x - mDir_x_old;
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
    if (mPad_key_on & 0x3000) {
        dist_chg_delay = 0.05f;
    } else {
        dist_chg_delay = 0.01f;
    }
    dir_x = (short)((float)mpCam->mDir_x - mDir_x_ofs);
    if (pPl->mCondition & 0x4000000) {
        mpCam->mDist += dist_chg_delay * (cam_dist_get(this, dir_x, mAdmin == 1 ? 450.0f : 400.0f,
            mAdmin == 1 ? -440.0f : -440.0f, mAdmin == 1 ? -240.0f : -240.0f, mpCam->mDist));
    } else {
        mpCam->mDist += dist_chg_delay * (cam_dist_get(this, dir_x, mAdmin == 1 ? 540.0f : 560.0f,
            mAdmin == 1 ? -440.0f : -440.0f, mAdmin == 1 ? -240.0f : -240.0f, mpCam->mDist));
    }
    sceVu0CopyVector(mLook, pPl->mPos);
    mHeight -= 0.05f * (mHeight - mC4);
    mLook[1] += mHeight;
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
