// Recovered from c_character.cpp: weapon_throw_spd_set at 0x1b5150, 868 bytes.

// Recovered from c_character.cpp: classCHARACTER::weapon_throw_spd_set at 0x1b5150, 868 bytes.
// Throw speed for a weapon aimed at pos. The weapon kind picks the forward
// speed and gravity (arrows only while the arrow flag is set; returns -1
// for weapons that cannot be thrown). The Y speed comes from the height
// difference over the XZ distance (at least 100), solving for the flight
// time when the weapon also slows down. When there is no solution or the
// launch angle is outside about -40 to 50 degrees, the angle is clamped
// and the function returns -1. The weapon takes the thrower's facing.

#ifndef RECOVERED_WEAPON_THROW_SPD_SET_CPP
#define RECOVERED_WEAPON_THROW_SPD_SET_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);
extern "C" float atan2f(float, float);
extern "C" float sinf(float);

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x434];
    unsigned long mCondition;       // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[0xb2];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x418];
    signed char mArrow_flag;        // +0x4cc
    int weapon_throw_spd_set(float * pos, classWEAPON * pWep, float * pSpd_y, float * pSpd_z);
};

extern "C" float Vu0_distance(float *, float *);

int classCHARACTER::weapon_throw_spd_set(float * pos, classWEAPON * pWep, float * pSpd_y, float * pSpd_z)
{
    float rate;
    float grav_y;
    float grav_z;
    float spd_y;
    short dir0;
    int flag;
    float dist;
    float dd;
    float t;

    if (pWep->mCondition & 0x200000000000) {
        if (mArrow_flag > 0) {
            rate = 40.0f;
            grav_y = 0.8f;
            grav_z = 0.0f;
        } else {
            return -1;
        }
    } else if (pWep->mCondition & 0x400000000000) {
        rate = 24.0f;
        grav_y = 0.8f;
        grav_z = 0.0f;
    } else if (!(pWep->mCondition & 0x8000)) {
        return -1;
    } else {
        switch (pWep->mCondition & 0xc00) {
        case 0:
            rate = 36.0f;
            grav_y = 0.8f;
            grav_z = 0.4f;
            break;
        case 0x400:
            rate = 24.0f;
            grav_z = 0.0f;
            grav_y = 0.8f;
            break;
        case 0x800:
            rate = 18.0f;
            grav_z = 0.0f;
            grav_y = 0.8f;
            break;
        default:
            return -1;
        }
    }
    spd_y = pos[1] - pWep->mPos[1];
    pWep->mPos[1] = 0.0f;
    pos[1] = 0.0f;
    dist = Vu0_distance(pWep->mPos, pos);
    if (dist < 100.0f) {
        dist = 100.0f;
    }
    if (grav_z < 0.1f) {
        spd_y = rate * spd_y / dist + dist * grav_y / (2.0f * rate);
    } else {
        dd = rate * rate - 2.0f * grav_z * dist;
        if (dd < 0.0f) {
            spd_y = -3.4028235e38f;
        } else {
            t = (rate - sqrtf(dd)) / grav_z;
            spd_y = spd_y / t + grav_y * t / 2.0f;
        }
    }
    if (spd_y != -3.4028235e38f) {
        dir0 = (short)(2048.0f * atan2f(spd_y, rate) / 3.1415927f) & 0xfff;
    } else {
        dir0 = 1024;
    }
    if (((dir0 + 448) & 0xfff) > 1024) {
        if (dir0 > 2048) {
            dir0 = 3648;
        } else {
            dir0 = 576;
        }
        spd_y = rate * sinf(3.1415927f * dir0 / 2048.0f);
        flag = -1;
    } else {
        flag = 0;
    }
    pWep->mAng_y = mAng_y;
    if (pSpd_y) {
        *pSpd_y = spd_y;
    }
    if (pSpd_z) {
        *pSpd_z = rate;
    }
    return flag;
}

#endif
