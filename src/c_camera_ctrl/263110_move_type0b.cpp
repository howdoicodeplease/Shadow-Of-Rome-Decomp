// Recovered from c_camera_ctrl.cpp: move_type0b at 0x263110, 3212 bytes.

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::move_type0b at 0x263110,
// 3212 bytes. A scripted camera for the two-player stage (stage ids 54/55 and
// the default): rno 1 pans between two preset points, rno 2 frames the player
// and the target (or follows a preset offset), rno 3/4 pull back to a fixed
// angle. The camera is then placed mDist behind the look point.

#ifndef RECOVERED_MOVE_TYPE0B_CPP
#define RECOVERED_MOVE_TYPE0B_CPP

#include "include/vu0.h"

struct CAMERA_WORK {
    sceVu0FVECTOR mPos;             // +0x0
    unsigned char _pad_10[0x10];
    short mDir_x;                   // +0x20
    short mDir_y;                   // +0x22
    unsigned char _pad_24[0x14];
    float mDist;                    // +0x38
};

struct CTRL_SUB2 { unsigned char _pad_0[44]; signed char mFlag; };
struct CTRL_SUB1 { unsigned char _pad_0[932]; CTRL_SUB2 * mpSub; };
struct CTRL_SUB0 { unsigned char _pad_0[68]; CTRL_SUB1 * mpSub; };
class classCTRL {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x2
    unsigned char _pad_3[929];
    CTRL_SUB0 * mpSub;              // +0x3a4
};
struct WORK_MAN_LIST {
    WORK_MAN_LIST * mpNext;
    classCTRL * mpWork;
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mPos_old;         // +0xa0
    unsigned char _pad_b0[2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x24c];
    float mHeight;                  // +0x300
    unsigned char _pad_304[0x210];
    classPLAYER * mpTarget;         // +0x514
};

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    CAMERA_WORK * mpCam;            // +0x8
    unsigned char _pad_c[0xb0];
    float mPrj_min;                 // +0xbc
    unsigned char _pad_c0[0x20];
    unsigned int mPad_key_on;       // +0xe0
    unsigned char _pad_e4[0x10];
    short mCam_analog_rx;           // +0xf4
    short mCam_analog_ry;           // +0xf6
    unsigned char _pad_f8[0x48];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0xc];
    sceVu0FVECTOR mLook;            // +0x150
    unsigned char _pad_160[0x10];
    unsigned short mCam_target_dir_y; // +0x170
    unsigned char _pad_172[0xc];
    signed char mCtrl_rno0;         // +0x17e
    signed char mCtrl_rno1;         // +0x17f
    unsigned char _pad_180[4];
    int mFree0;                     // +0x184
    int mFree1;                     // +0x188

    int move_type0b(classPLAYER * pPl);
};

extern unsigned int DAT_004ea16c;
extern unsigned short DAT_004be2e8;
extern WORK_MAN_LIST * DAT_004e6a10;
extern short DAT_004b1cc0 __attribute__((section(".sdata")));
extern float DAT_004b1cc4 __attribute__((section(".sdata")));
extern short DAT_004b0d90[] __attribute__((section(".sdata")));
extern int DAT_004b0d98 __attribute__((section(".sdata")));
extern int DAT_004b0d9c __attribute__((section(".sdata")));
extern int DAT_004b0da0 __attribute__((section(".sdata")));
extern int DAT_004b0da4 __attribute__((section(".sdata")));
extern float DAT_004b0da8 __attribute__((section(".sdata")));
extern float DAT_004b0dac __attribute__((section(".sdata")));
extern int DAT_004b0db0 __attribute__((section(".sdata")));
extern int DAT_004b0db4 __attribute__((section(".sdata")));
extern float DAT_004593a0[];
extern float DAT_004593b0[];
extern float DAT_004593c0[];
extern float DAT_004593d0[];
extern float DAT_004593e0[];
extern float DAT_004232f0[];

extern "C" float FUN_0011f840(float, float);
extern "C" float FUN_0011f6b0(float);
short Calc_homing_dir_y(float *pos0, float *pos1, short dir, short spd);
short Dir_move_rate(short, short, float);
extern "C" float sqrtf(float);
extern "C" int hide_check(classCAMERA_CTRL *, float *, unsigned char, unsigned int);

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

static inline float SinS(short a)
{
    short b = a;
    return DAT_004232f0[b & 0xfff];
}

static inline float CosS(short a)
{
    short b = a;
    return DAT_004232f0[(b + 0x400) & 0xfff];
}

static inline void RotY(float * out, float * in, short ang)
{
    float s = SinS(ang);
    float c = CosS(ang);
    float x = in[0];
    out[0] = x * c + in[2] * s;
    out[1] = in[1];
    out[2] = in[2] * c - x * s;
}

int classCAMERA_CTRL::move_type0b(classPLAYER * pPl)
{
    unsigned short pl_dir_y = mCam_target_dir_y;
    short dir_d;
    int hit_result;
    WORK_MAN_LIST * pList;
    classCTRL * pCtrl;
    float time_div;
    float dist;
    float rate;
    unsigned short dir_vs;
    sceVu0FVECTOR ofs;

    DAT_004ea16c &= ~0x100000;
    if (mCtrl_rno0 != 0) {
        if (mFree1) {
            cam_rate_move(this, 1.0f);
            mFree1 = 0;
        } else {
            cam_rate_move(this, 0.25f);
        }
    }
    for (pList = DAT_004e6a10; pList; pList = pList->mpNext) {
        if (pList->mpWork->mType == 2) {
            pCtrl = pList->mpWork;
            break;
        }
    }
    switch (mCtrl_rno0) {
    case 0:
        DAT_004b1cc0 = 0;
        mFree0 = 2;
        mFree1 = 0;
        mCtrl_rno0 = 1;
        mCtrl_rno1 = 0;
        DAT_004b1cc4 = 0.0f;
    case 1: {
        if (DAT_004be2e8 == 54) {
            DAT_004593d0[0] = 99130.0f;
            DAT_004593d0[1] = 200.0f;
            DAT_004b0d98 = 488;
            DAT_004b0d9c = -1016;
            DAT_004b0da0 = 20;
            DAT_004b0da4 = -1472;
            DAT_004593e0[2] = 101240.0f;
            DAT_004593e0[1] = 250.0f;
            time_div = 6.5f;
            DAT_004593d0[2] = 101240.0f;
        } else if (DAT_004be2e8 == 55) {
            DAT_004593d0[0] = -8540.0f;
            DAT_004593d0[1] = 400.0f;
            DAT_004593e0[0] = -8560.0f;
            DAT_004593d0[2] = 30.0f;
            DAT_004593e0[1] = 210.0f;
            DAT_004593e0[2] = 50.0f;
            DAT_004b0d98 = 464;
            DAT_004b0d9c = -1276;
            DAT_004b0da0 = 152;
            DAT_004b0da4 = -1308;
            time_div = 5.8f;
        } else {
            DAT_004593d0[0] = 99170.0f;
            DAT_004593d0[1] = 220.0f;
            DAT_004593d0[2] = 101970.0f;
            DAT_004593e0[0] = 98720.0f;
            DAT_004593e0[1] = 205.0f;
            DAT_004593e0[2] = 101980.0f;
            DAT_004b0d98 = -56;
            DAT_004b0d9c = -1748;
            DAT_004b0da0 = 196;
            DAT_004b0da4 = -1324;
            time_div = 8.0f;
        }
        DAT_004b1cc4 += 1.0f / (60.0f * time_div);
        mpCam->mDist = 300.0f;
        mpCam->mDir_x = DAT_004b0d98 + DAT_004b1cc4 * (DAT_004b0da0 - DAT_004b0d98);
        DAT_004b1cc0 = DAT_004b0d9c + DAT_004b1cc4 * (DAT_004b0da4 - DAT_004b0d9c);
        ofs[0] = DAT_004593d0[0] + DAT_004b1cc4 * (DAT_004593e0[0] - DAT_004593d0[0]);
        ofs[1] = DAT_004593d0[1] + DAT_004b1cc4 * (DAT_004593e0[1] - DAT_004593d0[1]);
        ofs[2] = DAT_004593d0[2] + DAT_004b1cc4 * (DAT_004593e0[2] - DAT_004593d0[2]);
        sceVu0CopyVector(mLook, ofs);
        break;
    }
    case 2:
        mCtrl_rno1 = 1;
        if (pCtrl->mpSub->mpSub->mpSub->mFlag) {
            dist = sqrtf((pPl->mpTarget->mPos[0] - pPl->mPos[0]) * (pPl->mpTarget->mPos[0] - pPl->mPos[0])
                       + (pPl->mpTarget->mPos[1] - pPl->mPos[1]) * (pPl->mpTarget->mPos[1] - pPl->mPos[1])
                       + (pPl->mpTarget->mPos[2] - pPl->mPos[2]) * (pPl->mpTarget->mPos[2] - pPl->mPos[2]));
            if (dist < 300.0f) {
                dist = 300.0f;
            }
            mpCam->mDir_x = -896.0f + 1408.0f / (1.0f + dist / 800.0f);
        } else {
            mpCam->mDir_x = DAT_004b0d90[mFree0];
        }
        if (DAT_004be2e8 != 55 && (mPad_key_on & 0xf000)) {
            dir_d = (short)((short)(int)(FUN_0011f840(-mCam_analog_rx, -mCam_analog_ry) * 651.8986206054688f) & 0xfff);
        } else {
            dir_d = 0;
        }
        if (pCtrl->mpSub->mpSub->mpSub->mFlag) {
            sceVu0FVECTOR pos0;
            sceVu0FVECTOR pos1;
            sceVu0SubVector(pos0, pPl->mPos, pPl->mPos_old);
            sceVu0SubVector(pos1, pPl->mpTarget->mPos, pPl->mpTarget->mPos_old);
            sceVu0ScaleVector(pos0, pos0, 2.0f);
            sceVu0ScaleVector(pos1, pos1, 2.0f);
            sceVu0AddVector(pos0, pos0, pPl->mPos);
            sceVu0AddVector(pos1, pos1, pPl->mpTarget->mPos);
            dir_vs = Calc_homing_dir_y(pos0, pos1, pl_dir_y, 2048);
            if (dir_vs < 2048) {
                rate = 1.0f - (1.0f + FUN_0011f6b0(3.1415927f * dir_d / 2048.0f)) / 2.0f;
            } else {
                rate = (1.0f + FUN_0011f6b0(3.1415927f * dir_d / 2048.0f)) / 2.0f;
            }
            sceVu0SubVector(mLook, pos1, pos0);
            sceVu0ScaleVector(mLook, mLook, rate);
            sceVu0AddVector(mLook, mLook, pos0);
            mpCam->mDist = sqrtf((pos1[0] - pos0[0]) * (pos1[0] - pos0[0]) + (pos1[2] - pos0[2]) * (pos1[2] - pos0[2]));
            mLook[1] += 0.6f * pPl->mHeight;
            mPrj_min = 300.0f;
        } else {
            sceVu0FVECTOR ofs = {0.0f, 0.0f, 540.0f, 1.0f};
            ofs[2] = DAT_004593c0[mFree0];
            RotY(ofs, ofs, pPl->mDir_y);
            Vu0AddVector(ofs, ofs, pPl->mPos);
            sceVu0CopyVector(mLook, ofs);
            mLook[1] += DAT_004593b0[mFree0];
            mpCam->mDist = DAT_004593a0[mFree0];
            mLook[1] += 0.5f * pPl->mHeight;
            mPrj_min = 351.0f;
        }
        DAT_004b1cc0 = Dir_move_rate(DAT_004b1cc0, pl_dir_y + dir_d, mAux_rate);
        break;
    case 3:
        mpCam->mDist = 380.0f;
        mCtrl_rno0++;
        break;
    case 4: {
        int dir_y;
        int dir_y_w = pPl->mDir_y + 2048;
        if (mCtrl_rno1) {
            dir_y = dir_y_w - DAT_004b0db4;
        } else {
            dir_y = dir_y_w + DAT_004b0db4;
        }
        if (mpCam->mDist > 240.0f) {
            mpCam->mDist -= 0.7f;
        }
        mpCam->mDir_x = (short)DAT_004b0db0;
        DAT_004b1cc0 = dir_y;
        ofs[0] = 0.0f;
        ofs[1] = 0.0f;
        ofs[2] = DAT_004b0dac;
        ofs[3] = 0.0f;
        RotY(ofs, ofs, pPl->mDir_y);
        Vu0AddVector(mLook, ofs, pPl->mPos);
        mLook[1] += DAT_004b0da8;
        break;
    }
    }
    mpCam->mDir_y = (DAT_004b1cc0 + 2048) & 0xfff;
    hit_result = hide_check(this, mLook, 4, 263);
    mpCam->mPos[0] = mLook[0] + -1.0f * mpCam->mDist * Sin(DAT_004b1cc0) * Cos(mpCam->mDir_x);
    mpCam->mPos[2] = mLook[2] + -1.0f * mpCam->mDist * Cos(DAT_004b1cc0) * Cos(mpCam->mDir_x);
    mpCam->mPos[1] = mLook[1] + -1.0f * mpCam->mDist * Sin(mpCam->mDir_x);
    mpCam->mPos[3] = 1.0f;
    return hit_result;
}

#endif
