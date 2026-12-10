// Recovered from c_motion_base.cpp: slope_adjust at 0x23b920, 1364 bytes.

// Recovered from c_motion_base.cpp: classMOTION_BASE::slope_adjust at 0x23b920, 1364 bytes.
// Tilts and lowers a character standing on a slope. With slope work off it
// resets the tilt. Otherwise, unless the character is airborne or on (near)
// flat ground, it probes the floor plane under four points 50 units out
// along the model's axes and takes the largest height gap front/back and
// left/right (capped at 60). From the vertical move it picks a mode (rising,
// level, falling, falling far) and sets the target tilt and hip drop from
// the gaps; a mode change starts an 8-frame blend. The blended hip drop is
// taken off the parent's height.

#ifndef RECOVERED_SLOPE_ADJUST_CPP
#define RECOVERED_SLOPE_ADJUST_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classADJ_SCR_LINE {
public:
    classADJ_SCR_MAN* pManager; void* pParent; float* pPos0; float* pPos1;
    unsigned char pad[160 - 16];
    void init_direct(classADJ_SCR_MAN* pManager, float* pos0, float upper, float lower, void* pParent);
};

class classMODEL {
public:
    unsigned char _pad_0[0x10];
    sceVu0FMATRIX mWorld;           // +0x10
};

struct SLOPE_ADJ_WORK {
    float mRate_z;                  // +0x0
    float mRate_x;                  // +0x4
    float mNow_z;                   // +0x8
    float mNow_x;                   // +0xc
    float mOld_z;                   // +0x10
    float mOld_x;                   // +0x14
    float mKoshi;                   // +0x18
    float mNow_koshi;               // +0x1c
    float mOld_koshi;               // +0x20
    unsigned char mRno;             // +0x24
    signed char mBlend_max;         // +0x25
    signed char mBlend;             // +0x26
};

class classMOTION_BASE {
public:
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR mMove;            // +0x10
    float mPlane[4];                // +0x20
    int mFloor;                     // +0x30
    unsigned int mFlag;             // +0x34
    unsigned char _pad_38[0x18];
    classMODEL *mpModel;            // +0x50
    unsigned char _pad_54[4];
    SLOPE_ADJ_WORK *mpSlope;        // +0x58

    void slope_adjust(unsigned int slope_calc_flag, float floor_height, float * oya_pos, float * oya_old);
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern "C" void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
extern "C" float Vu0_vector_length(float *);

void classMOTION_BASE::slope_adjust(unsigned int slope_calc_flag, float floor_height, float * oya_pos, float * oya_old)
{
    classADJ_SCR_LINE floor_at;
    classMODEL * pModel = mpModel;
    SLOPE_ADJ_WORK * pSlp = mpSlope;
    sceVu0FVECTOR check_pos;
    sceVu0FVECTOR four_way[4] = {
        { 0.0f, 0.0f, 50.0f, 1.0f },
        { 0.0f, 0.0f, -50.0f, 1.0f },
        { 50.0f, 0.0f, 0.0f, 1.0f },
        { -50.0f, 0.0f, 0.0f, 1.0f },
    };
    float floor_y;
    float sub_y;
    float z_axis_height;
    float x_axis_height;
    float rate;
    float move_distance;
    float koshi_down_height;
    int i;
    unsigned char rno_old;
    unsigned char calc_off_flg;

    if (pSlp == 0) {
        return;
    }
    if (!slope_calc_flag) {
        pSlp->mNow_z = 1.0f;
        pSlp->mNow_x = 1.0f;
        pSlp->mNow_koshi = 0.0f;
        mFlag &= ~0x200;
        return;
    }
    calc_off_flg = 0;
    if (mFlag & 0x40) {
        calc_off_flg = 1;
    } else if (mFloor == 0) {
        calc_off_flg = 1;
    } else {
        if (mPlane[1] < 1.00061f && !(mPlane[1] <= -1.00061f)) {
            calc_off_flg = 1;
        }
        if (mPlane[1] == 0.0f) {
            calc_off_flg = 1;
        }
    }
    if (calc_off_flg) {
        pSlp->mRate_z = 1.0f;
        pSlp->mRate_x = 1.0f;
        pSlp->mKoshi = 0.0f;
        if (pSlp->mRno != 4) {
            pSlp->mOld_koshi = pSlp->mNow_koshi;
            pSlp->mOld_z = pSlp->mNow_z;
            pSlp->mOld_x = pSlp->mNow_x;
            pSlp->mBlend_max = 8;
            pSlp->mBlend = 8;
        }
        pSlp->mRno = 4;
    } else {
        x_axis_height = z_axis_height = 0.0f;
        if (!(mFlag & 0x80)) {
            floor_at.init_direct(&DAT_004c8a60, check_pos, 60.0f, -60.0f, 0);
        }
            for (i = 0; i < 4; i++) {
                sceVu0ApplyMatrix(check_pos, pModel->mWorld, four_way[i]);
                floor_y = mPlane[1] * (-mPlane[0] * check_pos[0] - mPlane[2] * check_pos[2] - mPlane[3]);
                sub_y = floor_height - floor_y;
                if (sub_y < 0.0f) {
                    sub_y = -sub_y;
                }
                if (i < 2) {
                    if (z_axis_height < sub_y) {
                        z_axis_height = sub_y;
                    }
                } else {
                    if (x_axis_height < sub_y) {
                        x_axis_height = sub_y;
                    }
                }
            }
        if (!(z_axis_height <= 60.0f)) {
            z_axis_height = 60.0f;
        }
        if (!(x_axis_height <= 60.0f)) {
            x_axis_height = 60.0f;
        }
        rno_old = pSlp->mRno;
        pSlp->mRno = 0;
        sub_y = oya_pos[1] - (oya_old[1] + pSlp->mNow_koshi);
        move_distance = Vu0_vector_length(mMove);
        if (!(sub_y <= 0.1f)) {
            pSlp->mRno = 1;
        } else if (sub_y < -0.1f) {
            if (!(move_distance <= 2.0f)) {
                pSlp->mRno = 3;
            } else {
                pSlp->mRno = 2;
            }
        }
        if (pSlp->mRno != rno_old) {
            pSlp->mOld_koshi = pSlp->mNow_koshi;
            pSlp->mOld_z = pSlp->mNow_z;
            pSlp->mOld_x = pSlp->mNow_x;
            pSlp->mBlend_max = 8;
            pSlp->mBlend = 8;
        }
        if (pSlp->mRno == 3) {
            rate = 0.6f * (x_axis_height / 60.0f);
            pSlp->mRate_z = 1.0f - rate;
            rate = 0.6f * (z_axis_height / 60.0f);
            pSlp->mRate_x = 1.0f - rate;
            if (x_axis_height < z_axis_height) {
                koshi_down_height = z_axis_height;
            } else {
                koshi_down_height = x_axis_height;
            }
            koshi_down_height = koshi_down_height * 0.09f;
        } else {
            rate = 0.7f * (x_axis_height / 60.0f);
            pSlp->mRate_z = 1.0f - rate;
            rate = 0.7f * (z_axis_height / 60.0f);
            pSlp->mRate_x = 1.0f - rate;
            if (x_axis_height < z_axis_height) {
                koshi_down_height = z_axis_height;
            } else {
                koshi_down_height = x_axis_height;
            }
            koshi_down_height = koshi_down_height * 0.22f;
        }
        pSlp->mKoshi = koshi_down_height;
    }
    if (pSlp->mBlend) {
        pSlp->mBlend--;
        rate = (float)pSlp->mBlend / (float)pSlp->mBlend_max;
        pSlp->mNow_koshi = pSlp->mOld_koshi * rate + pSlp->mKoshi * (1.0f - rate);
        pSlp->mNow_z = pSlp->mOld_z * rate + pSlp->mRate_z * (1.0f - rate);
        pSlp->mNow_x = pSlp->mOld_x * rate + pSlp->mRate_x * (1.0f - rate);
    } else {
        pSlp->mNow_z = pSlp->mRate_z;
        pSlp->mNow_x = pSlp->mRate_x;
        pSlp->mNow_koshi = pSlp->mKoshi;
    }
    oya_pos[1] -= pSlp->mNow_koshi;
    if (!calc_off_flg) {
        mFlag |= 0x200;
    }
}

#endif
