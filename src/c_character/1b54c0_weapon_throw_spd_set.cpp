// Recovered from c_character.cpp: weapon_throw_spd_set at 0x1b54c0, 1600 bytes.

// weapon_throw_spd_set at 0x1b54c0, 1600 bytes.

#ifndef RECOVERED_WEAPON_THROW_SPD_SET_CPP
#define RECOVERED_WEAPON_THROW_SPD_SET_CPP

#include "include/vu0.h"

#pragma inline_depth(8)

class classWORK_CORE;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x2e2];
    short mLife;                    // +0x382
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned long mCondition2;      // +0x28
    unsigned char _pad_30[0x60];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x418];
    signed char mJump_flag;         // +0x4cc
    unsigned char _pad_4cd[0x3f];
    short mAng_x;                   // +0x50c

    int weapon_throw_spd_set(classOBJ_MODEL * pObj, float rate, float grav_y, float grav_z, float * pSpd_y, float * pSpd_z, float throw_y, float target_y);
};

extern "C" float Vu0_distance(float *, float *);
extern "C" float atan2f(float, float);
extern "C" float sinf(float);
extern "C" float sqrtf(float);
extern "C" void Vu0_make_matrix_XY(float (*)[4], short, short);
extern "C" int Obstruct_check_near(classWORK_CORE *, float *, float *, unsigned int, float *);

#define PI 3.1415927f
#define SPD_ERR (-3.4028235e38f)

static inline float dist_max(float dist)
{
    if (dist < 100.0f) {
        dist = 100.0f;
    }
    return dist;
}

static inline float throw_spd_calc(float spd_z, float grav_y, float grav_z, float dist, float dy)
{
    float w;

    if (grav_z < 0.1f) {
        return spd_z * dy / dist + dist * grav_y / (2.0f * spd_z);
    }
    w = spd_z * spd_z - 2.0f * grav_z * dist;
    if (w < 0.0f) {
        return SPD_ERR;
    }
    w = (spd_z - sqrtf(w)) / grav_z;
    return dy / w + grav_y * w / 2.0f;
}

int classCHARACTER::weapon_throw_spd_set(classOBJ_MODEL * pObj, float rate, float grav_y, float grav_z, float * pSpd_y, float * pSpd_z, float throw_y, float target_y)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    short dir0;
    int flag;
    float spd_y;
    float spd_z;
    sceVu0FVECTOR length;

    sceVu0CopyVector(pos0, mPos);
    pos0[1] += throw_y;
    if (pObj && pObj->mLife >= 0) {
        sceVu0CopyVector(pos1, pObj->mPos);
        pos1[1] += target_y;
        spd_z = pos1[1] - pos0[1];
        pos0[1] = 0.0f;
        pos1[1] = 0.0f;
        spd_y = throw_spd_calc(rate, grav_y, grav_z, dist_max(Vu0_distance(pos0, pos1)), spd_z);
        if (SPD_ERR != spd_y) {
            dir0 = (short)(2048.0f * atan2f(spd_y, rate) / PI) & 0xfff;
        } else {
            dir0 = 1024;
        }
        if (((dir0 + 448) & 0xfff) > 1024) {
            if (dir0 > 2048) {
                dir0 = 3648;
            } else {
                dir0 = 576;
            }
            spd_y = rate * sinf(PI * dir0 / 2048.0f);
            flag = -1;
        } else {
            flag = 0;
        }
    } else {
        if (mCondition2 & 0x8000000) {
            sceVu0FVECTOR pos2 = {0.0f, 0.0f, 5000.0f, 1.0f};
            sceVu0FMATRIX mat;

            Vu0_make_matrix_XY(mat, -mAng_x, mAng_y);
            sceVu0ApplyMatrix(pos1, mat, pos2);
            sceVu0AddVector(pos1, pos0, pos1);
            if (!Obstruct_check_near((classWORK_CORE *)this, pos1, pos0, 7, length)) {
                sceVu0CopyVector(length, pos1);
            }
            spd_z = length[1] - pos0[1];
            length[1] = 0.0f;
            pos0[1] = 0.0f;
            spd_y = throw_spd_calc(rate, grav_y, grav_z, dist_max(Vu0_distance(pos0, length)), spd_z);
            if (SPD_ERR != spd_y) {
                dir0 = (short)(2048.0f * atan2f(spd_y, rate) / PI) & 0xfff;
            } else {
                dir0 = 576;
            }
        } else {
            spd_y = throw_spd_calc(rate, grav_y, grav_z, 500.0f, 0.0f);
            if (SPD_ERR != spd_y) {
                dir0 = (short)(2048.0f * atan2f(spd_y, rate) / PI) & 0xfff;
                if (dir0 > 576) {
                    dir0 = 576;
                }
            } else {
                dir0 = 576;
            }
        }
        spd_y = rate * sinf(PI * dir0 / 2048.0f);
        flag = -1;
    }
    if ((mCondition & 0x888000000) || mJump_flag) {
        if (pSpd_y) {
            *pSpd_y = spd_y;
        }
        if (pSpd_z) {
            *pSpd_z = rate;
        }
    }
    return flag;
}

#endif
