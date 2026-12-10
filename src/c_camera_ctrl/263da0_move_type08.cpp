// Recovered from c_camera_ctrl.cpp: move_type08 at 0x263da0, 3636 bytes.

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::move_type08 at 0x263da0,
// 3636 bytes. A two-point camera: the look point is placed between pos0 and
// pos1, the distance is scaled from their separation, and with flag bit 4 the
// camera probes both sides (and a top-down angle) with Adj_scr_line_check to
// pick the side with the clearest view.

#ifndef RECOVERED_MOVE_TYPE08_CPP
#define RECOVERED_MOVE_TYPE08_CPP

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

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    CAMERA_WORK * mpCam;            // +0x8
    unsigned char _pad_c[0x134];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0xc];
    sceVu0FVECTOR mLook;            // +0x150
    unsigned char _pad_160[0x18];
    short mCtrl_timer0;             // +0x178
    unsigned char _pad_17a[2];
    unsigned char mCtrl_cnt0;       // +0x17c
    unsigned char _pad_17d[1];
    signed char mCtrl_rno0;         // +0x17e

    int move_type08(float * pos0, float * pos1, float pos_rate, float dis_rate, short dir_x, short dir_y, unsigned char flag);
};

extern float DAT_004232f0[];
extern float DAT_004c8b7c;
extern classADJ_SCR_MAN * DAT_004bd8c0;
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));

extern "C" float sqrtf(float);
extern "C" float FUN_0011f140(float);
extern "C" float FUN_0011f798(float);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int get_sndatr_id(classSND_ATR *, void *, float *, float);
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

static inline void cam_pos_get(float * out, classCAMERA_CTRL * pCc, short ang)
{
    out[0] = pCc->mLook[0] + -1.0f * pCc->mpCam->mDist * Sin(ang) * Cos(pCc->mpCam->mDir_x);
    out[2] = pCc->mLook[2] + -1.0f * pCc->mpCam->mDist * Cos(ang) * Cos(pCc->mpCam->mDir_x);
    out[1] = pCc->mLook[1] + -1.0f * pCc->mpCam->mDist * Sin(pCc->mpCam->mDir_x);
    out[3] = 1.0f;
}

int classCAMERA_CTRL::move_type08(float * pos0, float * pos1, float pos_rate, float dis_rate, short dir_x, short dir_y, unsigned char flag)
{
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_normal;
    int ret0;
    int ret1;
    int hit_result;
    unsigned short dir_y_rev;
    unsigned char sndatr[16];
    sceVu0FVECTOR cpos0;
    sceVu0FVECTOR cpos1;
    float dist2_0;
    float dist2_1;

    if (flag & 0x80) {
        mCtrl_rno0 = 0;
        flag &= 0x7f;
    }
    if (flag & 2) {
        cam_rate_move(this, 0.1f, 0.05f);
    } else {
        cam_rate_move(this, 1.0f, 1.0f);
    }
    switch (mCtrl_rno0) {
    case 0:
        mCtrl_rno0 = 1;
        mCtrl_timer0 = 0;
        mCtrl_cnt0 = 0;
    case 1:
        sceVu0SubVector(mLook, pos0, pos1);
        sceVu0ScaleVectorXYZ(mLook, mLook, pos_rate);
        sceVu0AddVector(mLook, pos1, mLook);
        pos_rate = sqrtf((pos0[0] - pos1[0]) * (pos0[0] - pos1[0])
                       + (pos0[1] - pos1[1]) * (pos0[1] - pos1[1])
                       + (pos0[2] - pos1[2]) * (pos0[2] - pos1[2]));
        mLook[3] = dis_rate * (pos_rate / FUN_0011f798(FUN_0011f140(224.0f / DAT_004c8b7c) / 2.0f)) / 2.5f;
        mpCam->mDir_y = (Dir_get(pos1[0], pos1[2], pos0[0], pos0[2]) + 1024) & 0xfff;
        dir_y_rev = (mpCam->mDir_y + dir_y + 2048) & 0xfff;
        if (Adj_scr_line_check(DAT_004bd8c0, 263, mLook, pos0, is_pos, is_normal) & 7) {
            sceVu0CopyVector(mLook, is_pos);
        }
        mpCam->mDist = mLook[3];
        if (flag & 0x10) {
            if (mpCam->mDist > 500.0f) {
                mpCam->mDist = 500.0f;
            }
        }
        if (mpCam->mDist < 150.0f) {
            mpCam->mDist = 150.0f;
        }
        mpCam->mDir_x = dir_x;
        if (flag & 8) {
            mpCam->mDir_x += -896.0f + 1408.0f / (1.0f + mpCam->mDist / 800.0f);
        }
        if (flag & 0x20) {
            get_sndatr_id(&DAT_004b1f54, sndatr, mLook, 1.0f);
            if (sndatr[0] == 6) {
                if (mpCam->mDir_x > -32) {
                    mpCam->mDir_x = -32;
                }
            }
        }
        mLook[1] += 90.0f;
        mCtrl_rno0 = 2;
        if (flag & 4) {
            if (mCtrl_timer0 > 0) {
                switch (mCtrl_cnt0) {
                case 0:
                    break;
                case 1:
                    dir_y_rev = (dir_y_rev + 2048) & 0xfff;
                    break;
                case 2:
                    mpCam->mDir_x = 1024;
                    break;
                }
                cam_pos_get(cpos0, this, dir_y_rev & 0xfff);
                ret0 = Adj_scr_line_check(DAT_004bd8c0, 263, cpos0, mLook, is_pos, is_normal);
                if (ret0 & 7) {
                    sceVu0CopyVector(cpos0, is_pos);
                    dist2_0 = (mLook[0] - cpos0[0]) * (mLook[0] - cpos0[0])
                            + (mLook[1] - cpos0[1]) * (mLook[1] - cpos0[1])
                            + (mLook[2] - cpos0[2]) * (mLook[2] - cpos0[2]);
                    mpCam->mDist = sqrtf(dist2_0);
                }
            } else {
                mCtrl_cnt0 = 0;
                mCtrl_timer0 = 60;
                cam_pos_get(cpos0, this, dir_y_rev & 0xfff);
                ret0 = Adj_scr_line_check(DAT_004bd8c0, 263, cpos0, mLook, is_pos, is_normal);
                if (ret0 & 7) {
                    sceVu0CopyVector(cpos0, is_pos);
                    dist2_0 = (mLook[0] - cpos0[0]) * (mLook[0] - cpos0[0])
                            + (mLook[1] - cpos0[1]) * (mLook[1] - cpos0[1])
                            + (mLook[2] - cpos0[2]) * (mLook[2] - cpos0[2]);
                    cam_pos_get(cpos1, this, (dir_y_rev + 2048) & 0xfff);
                    ret1 = Adj_scr_line_check(DAT_004bd8c0, 263, cpos1, mLook, is_pos, is_normal);
                    if (ret1 & 7) {
                        sceVu0CopyVector(cpos1, is_pos);
                        dist2_1 = (mLook[0] - cpos1[0]) * (mLook[0] - cpos1[0])
                                + (mLook[1] - cpos1[1]) * (mLook[1] - cpos1[1])
                                + (mLook[2] - cpos1[2]) * (mLook[2] - cpos1[2]);
                        if (dist2_0 < 22500.0f && dist2_1 < 22500.0f) {
                            if (dist2_0 < dist2_1) {
                                dist2_0 = dist2_1;
                            }
                            mCtrl_cnt0 = 2;
                            mpCam->mDir_x = -1024;
                            cam_pos_get(cpos1, this, dir_y_rev & 0xfff);
                            if (Adj_scr_line_check(DAT_004bd8c0, 263, cpos1, mLook, is_pos, is_normal) & 7) {
                                sceVu0CopyVector(cpos1, is_pos);
                                dist2_1 = (mLook[0] - cpos1[0]) * (mLook[0] - cpos1[0])
                                        + (mLook[1] - cpos1[1]) * (mLook[1] - cpos1[1])
                                        + (mLook[2] - cpos1[2]) * (mLook[2] - cpos1[2]);
                            } else {
                                dist2_1 = mpCam->mDist * mpCam->mDist;
                            }
                        }
                        if (dist2_0 < dist2_1) {
                            mCtrl_cnt0 = 1;
                            mpCam->mDist = sqrtf(dist2_1);
                            dir_y_rev = (dir_y_rev + 2048) & 0xfff;
                        } else {
                            mCtrl_cnt0 = 0;
                            mpCam->mDist = sqrtf(dist2_0);
                        }
                    } else {
                        mCtrl_cnt0 = 1;
                        dir_y_rev = (dir_y_rev + 2048) & 0xfff;
                        dist2_1 = (mLook[0] - cpos1[0]) * (mLook[0] - cpos1[0])
                                + (mLook[1] - cpos1[1]) * (mLook[1] - cpos1[1])
                                + (mLook[2] - cpos1[2]) * (mLook[2] - cpos1[2]);
                        mpCam->mDist = sqrtf(dist2_1);
                    }
                }
            }
        }
        mpCam->mDir_y = (dir_y_rev + 2048) & 0xfff;
        hit_result = hide_check(this, mLook, 4, 263);
    case 2:
        if (flag & 1) {
            mCtrl_rno0 = 1;
        }
        break;
    }
    mpCam->mPos[0] = mLook[0] + -1.0f * mpCam->mDist * Sin((mpCam->mDir_y + 2048) & 0xfff) * Cos(mpCam->mDir_x);
    mpCam->mPos[2] = mLook[2] + -1.0f * mpCam->mDist * Cos((mpCam->mDir_y + 2048) & 0xfff) * Cos(mpCam->mDir_x);
    mpCam->mPos[1] = mLook[1] + -1.0f * mpCam->mDist * Sin(mpCam->mDir_x);
    mpCam->mPos[3] = 1.0f;
    if (mCtrl_timer0 > 0) {
        mCtrl_timer0--;
    }
    return hit_result;
}

#endif
