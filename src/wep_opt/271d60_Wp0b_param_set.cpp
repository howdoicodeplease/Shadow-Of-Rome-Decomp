// Recovered from wep_opt.cpp: Wp0b_param_set at 0x271d60, 304 bytes.
// speed from the sine table

#ifndef RECOVERED_WP0B_PARAM_SET_CPP
#define RECOVERED_WP0B_PARAM_SET_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classWEAPON {
public:
    unsigned char _pad_0[24];
    unsigned char mRno0; // +0x18
    unsigned char mRno1; // +0x19
    unsigned char mRno2; // +0x1a
    unsigned char _pad_1b[553];
    float mSpd_x; // +0x244
    float mSpd_z; // +0x248
    unsigned char _pad_24c[8];
    float mGravity; // +0x254
    float mSpd_y; // +0x258
    unsigned char _pad_25c[356];
    sceVu0FVECTOR mPos0; // +0x3c0
    short mRot_x; // +0x3d0
    short mRot_y; // +0x3d2
    short mRot_z; // +0x3d4
    unsigned char _pad_3d6[10];
    unsigned char m3e0; // +0x3e0
};

class classWORK_MAN {
public:
    classOBJ_MODEL * malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind);
};

extern classWORK_MAN DAT_004e69e0;
extern float DAT_004232f0[];

classWEAPON * Wp0b_param_set(int type, float * pos, short dir_x, short dir_y, float spd)
{
    classWEAPON * pWep;
    int id;

    if ((type & 0xf) == 0) id = 11; else id = 13;
    pWep = (classWEAPON *)DAT_004e69e0.malloc(4, id, 0, 0);
    if (pWep) {
        sceVu0CopyVector(pWep->mPos0, pos);
        pWep->mRot_x = 0;
        pWep->mRot_y = dir_y;
        pWep->mRot_z = 0;
        pWep->mSpd_x = spd * DAT_004232f0[dir_x & 0xfff];
        pWep->mSpd_z = spd * DAT_004232f0[(dir_x + 0x400) & 0xfff];
        pWep->mGravity = 0.8f;
        pWep->mSpd_y = 0.0f;
        pWep->m3e0 = 1;
        pWep->mRno0 = 11;
        pWep->mRno1 = 6;
        pWep->mRno2 = type | 0x10;
    }
    return pWep;
}

#endif
