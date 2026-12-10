// Recovered from c_camera_ctrl.cpp: move_type1e at 0x25e600, 4716 bytes.

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::move_type1e at 0x25e600,
// 4716 bytes. A variant of move_type1d: the base pitch is lowered by the
// distance to the lock-on target, and the pitch-dependent distance has a third
// set of values for one player state.

#ifndef RECOVERED_MOVE_TYPE1E_CPP
#define RECOVERED_MOVE_TYPE1E_CPP

#include "include/vu0.h"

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
    void * mpLockon;                // +0x6d8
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

    int move_type1e(classPLAYER * pPl);
};

extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00551411;
extern float DAT_004232f0[];

extern "C" float sqrtf(float);
extern "C" int hide_check(classCAMERA_CTRL *, float *, unsigned char, unsigned int);

#define DIR_X_BASE (mAdmin == 1 ? -50 : -140)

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

static inline short dir_lim(short d)
{
    if (d > 16) {
        return 16;
    } else if (d < -16) {
        return -16;
    } else if ((d < 0 ? -d : d) < 2) {
        return 0;
    }
    return d;
}

int classCAMERA_CTRL::move_type1e(classPLAYER * pPl)
{
    short pl_dir_y = mCam_target_dir_y;
    unsigned short dir_y_rev = (mpCam->mDir_y + 2048) & 0xfff;
    int hit_result;
    short dir_x;
    short dir_chg;
    float dist;
    float dist_tmp;
    float dist_chg_delay;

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
    } else if ((pPl->mCondition & 0x44000000) && mPad_anarog_lock > ((DAT_00551411 & 1) ? 0 : 80)) {
        cam_rate_move(this, 1.0f, 0.1f);
        if (pPl->mpLockon) {
            dir_chg = (short)(pl_dir_y - dir_y_rev) & 0xfff;
            dir_y_rev += (dir_chg < 2048) ? (short)(dir_chg / 4) : (short)-((4096 - dir_chg) / 4);
        } else if (!(mPl_camera_ctrl_flag & 2)) {
            dir_chg = (short)(pl_dir_y - dir_y_rev) & 0xfff;
            dir_y_rev += (dir_chg < 2048) ? (short)(dir_chg / 4) : (short)-((4096 - dir_chg) / 4);
        }
    } else {
        cam_rate_move(this, 1.0f, 0.2f);
        if ((mPl_camera_ctrl_flag & 1) && (DAT_00551411 & 1)) {
            dir_y_rev += (pPl->mCondition & 2) ? (short)(4.0f * Sin(pl_dir_y + 2048 - mpCam->mDir_y))
                                               : (short)(15.0f * Sin(pl_dir_y + 2048 - mpCam->mDir_y));
        }
        if (mPad_key_on & 0xc000) {
            dir_y_rev -= mCam_analog_rx >> 2;
        }
    }
    dir_x = -320;
    if (pPl->mpLockon) {
        dist = sqrtf((pPl->mPos[0] - ((classPLAYER *)pPl->mpLockon)->mPos[0]) * (pPl->mPos[0] - ((classPLAYER *)pPl->mpLockon)->mPos[0])
                   + (pPl->mPos[2] - ((classPLAYER *)pPl->mpLockon)->mPos[2]) * (pPl->mPos[2] - ((classPLAYER *)pPl->mpLockon)->mPos[2]));
        if (dist < 200.0f) {
            dist_tmp = 15.0f * sqrtf(200.0f);
        } else if (dist > 500.0f) {
            dist_tmp = 15.0f * sqrtf(500.0f);
        } else {
            dist_tmp = 15.0f * sqrtf(dist);
        }
        dir_x += (short)((short)dist_tmp - 320);
    }
    if ((mPad_key_on & 0x3000) && !(pPl->mCondition & 0x44000000) && !(pPl->mCondition2 & 0x400000018)) {
        if (mPad_key_on & 0x1000) {
            dir_x += (short)(-mCam_analog_ry * 340 / 128);
        } else {
            dir_x += (short)(mCam_analog_ry * -640 / 128);
        }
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
    if (mPad_key_on & 0x3000) {
        dist_chg_delay = 0.05f;
    } else {
        dist_chg_delay = 0.01f;
    }
    dir_x = mpCam->mDir_x - mDir_x_ofs;
    if (pPl->mCondition & 0x4000000) {
        float dist_base = (mAdmin == 1) ? 450.0f : 400.0f;
        float dist_up = (mAdmin == 1) ? -440.0f : -440.0f;
        float dist_dn = (mAdmin == 1) ? -240.0f : -240.0f;
        float dist = mpCam->mDist;
        float target;
        dir_x = (short)(dir_x & 0xfff);
        if (dir_x > 2047) {
            dir_x -= 4096;
        }
        if (dir_x > DIR_X_BASE) {
            if (dir_x > DIR_X_BASE + 340) {
                dir_x = DIR_X_BASE + 340;
            }
            target = dist_base + dist_up * (DIR_X_BASE - dir_x) / (DIR_X_BASE - 340);
        } else {
            if (dir_x < DIR_X_BASE - 640) {
                dir_x = DIR_X_BASE - 640;
            }
            target = dist_base + dist_dn * (DIR_X_BASE - dir_x) / (DIR_X_BASE + 640);
        }
        dist_chg_delay *= target - dist;
        mpCam->mDist += dist_chg_delay;
    } else if (pPl->mCondition & 0x80) {
        float dist_base = (mAdmin == 1) ? 300.0f : 300.0f;
        float dist_up = (mAdmin == 1) ? -440.0f : -440.0f;
        float dist_dn = (mAdmin == 1) ? -240.0f : -240.0f;
        float dist = mpCam->mDist;
        float target;
        dir_x = (short)(dir_x & 0xfff);
        if (dir_x > 2047) {
            dir_x -= 4096;
        }
        if (dir_x > DIR_X_BASE) {
            if (dir_x > DIR_X_BASE + 340) {
                dir_x = DIR_X_BASE + 340;
            }
            target = dist_base + dist_up * (DIR_X_BASE - dir_x) / (DIR_X_BASE - 340);
        } else {
            if (dir_x < DIR_X_BASE - 640) {
                dir_x = DIR_X_BASE - 640;
            }
            target = dist_base + dist_dn * (DIR_X_BASE - dir_x) / (DIR_X_BASE + 640);
        }
        dist_chg_delay *= target - dist;
        mpCam->mDist += dist_chg_delay;
    } else {
        float dist_base = (mAdmin == 1) ? 540.0f : 560.0f;
        float dist_up = (mAdmin == 1) ? -440.0f : -440.0f;
        float dist_dn = (mAdmin == 1) ? -240.0f : -240.0f;
        float dist = mpCam->mDist;
        float target;
        dir_x = (short)(dir_x & 0xfff);
        if (dir_x > 2047) {
            dir_x -= 4096;
        }
        if (dir_x > DIR_X_BASE) {
            if (dir_x > DIR_X_BASE + 340) {
                dir_x = DIR_X_BASE + 340;
            }
            target = dist_base + dist_up * (DIR_X_BASE - dir_x) / (DIR_X_BASE - 340);
        } else {
            if (dir_x < DIR_X_BASE - 640) {
                dir_x = DIR_X_BASE - 640;
            }
            target = dist_base + dist_dn * (DIR_X_BASE - dir_x) / (DIR_X_BASE + 640);
        }
        dist_chg_delay *= target - dist;
        mpCam->mDist += dist_chg_delay;
    }
    sceVu0CopyVector(mLook, pPl->mPos);
    mHeight -= 0.05f * (mHeight - mC4);
    mLook[1] += mHeight;
    mpCam->mDir_y = (short)((dir_y_rev + 2048) & 0xfff);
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
