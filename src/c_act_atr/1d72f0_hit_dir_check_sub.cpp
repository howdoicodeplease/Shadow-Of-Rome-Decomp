// Recovered from c_act_atr.cpp: hit_dir_check_sub at 0x1d72f0, 416 bytes.
// classACT_ATR::hit_dir_check_sub

#ifndef RECOVERED_HIT_DIR_CHECK_SUB_CPP
#define RECOVERED_HIT_DIR_CHECK_SUB_CPP

// classACT_ATR::hit_dir_check_sub  0x1d72f0  (416 bytes)
// Returns 1.0f when the attack direction is outside the guard arc (front,
// and when flag is set also the back arc), else 0.0f.

#include "include/vu0.h"

struct ACT_ATR_OWNER {
    unsigned char _pad_0[0xb2];
    short mDir_y;                   // +0xb2
};

struct ACT_ATR_PARAM {
    unsigned char _pad_0[6];
    short mDir_ofs;                 // +0x6
    short mDir_range;               // +0x8
    unsigned char _pad_a[0x10 - 0xa];
    ACT_ATR_OWNER *mpOwner;         // +0x10
    unsigned char _pad_14[0x30 - 0x14];
    float mPos_x;                   // +0x30
    float mPos_y;                   // +0x34
    float mPos_z;                   // +0x38
    unsigned short mDir;            // +0x3c
};

class classACT_ATR {
public:
    float hit_dir_check_sub(ACT_ATR_PARAM *pParam, float *pos, short dir_y, int flag);
};

int Dir_ck(short dir, short tdir, short range);
int Dir_get(float x0, float z0, float x1, float z1);

float classACT_ATR::hit_dir_check_sub(ACT_ATR_PARAM *pParam, float *pos, short dir_y, int flag)
{
    int dir;
    int dir2;

    dir = pParam->mDir & 0xfff;
    if (pParam->mpOwner)
        dir += pParam->mpOwner->mDir_y;
    dir += pParam->mDir_ofs;
    dir2 = dir_y & 0xfff;
    if (!(short)Dir_ck(dir2, dir, pParam->mDir_range >> 1)) {
        if (!flag)
            return 1.0f;
        if (!(short)Dir_ck(dir2, Dir_get(pos[0], pos[2], pParam->mPos_x, pParam->mPos_z), 1024))
            return 1.0f;
    }
    if (flag) {
        if (!(short)Dir_ck(dir2, dir + 2048, pParam->mDir_range >> 1)) {
            if (!(short)Dir_ck(dir2, Dir_get(pos[0], pos[2], pParam->mPos_x, pParam->mPos_z), 1024))
                return 1.0f;
        }
    }
    return 0.0f;
}

#endif
