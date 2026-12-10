// Recovered from c_character.cpp: com_adj_offset_set at 0x1bafd0, 444 bytes.

// Recovered from c_character.cpp: classCHARACTER::com_adj_offset_set at 0x1bafd0, 444 bytes.
// Sets the offset of the character's adjust body and screen-adjust cylinder
// for the ground. The offset points back along the movement direction since
// last frame (relative to the facing), at the distance moved, capped at half
// the cylinder radius. Guarding or airborne characters get no turn; mode 2
// gets no offset.

#ifndef RECOVERED_COM_ADJ_OFFSET_SET_CPP
#define RECOVERED_COM_ADJ_OFFSET_SET_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);
extern "C" float sinf(float x);
extern "C" float cosf(float x);

class classADJ_OBJ {
public:
    void offset_set(float x, float y, float z, int no);
};

class classADJ_SCR {
public:
    float rad_get(int no);
    void offset_set(float x, float y, float z, int no);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mOld_pos;         // +0xa0
    unsigned char _pad_b0[2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x1cc];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0x12f];
    classADJ_SCR mCyl;              // +0x3b0
    unsigned char _pad_3b1[0x97];
    unsigned long mAdj_mode;        // +0x448
    unsigned char _pad_450[0x78];
    signed char mJump_flag;         // +0x4c8
    signed char mGuard_flag;        // +0x4c9

    void com_adj_offset_set(void);
};

short Dir_get(float Pos_x, float Pos_z, float Tgt_x, float Tgt_z);

void classCHARACTER::com_adj_offset_set(void)
{
    float dist0;
    float dist1;
    float dir_y;
    float offset_x;
    float offset_z;

    if (mJump_flag == 1) {
        return;
    }
    switch (mAdj_mode & 7) {
    case 0:
    case 1:
    case 3:
        dist0 = mCyl.rad_get(0) / 2.0f;
        break;
    case 2:
        dist0 = 0.0f;
        break;
    default:
        dist0 = 0.0f;
        break;
    }
    if (mGuard_flag) {
        dir_y = 0.0f;
        dist1 = dist0;
    } else {
        dist1 = sqrtf((mOld_pos[0] - mPos[0]) * (mOld_pos[0] - mPos[0])
                      + (mOld_pos[2] - mPos[2]) * (mOld_pos[2] - mPos[2]));
        if (!(dist1 <= dist0)) {
            dist1 = dist0;
        }
        dir_y = 3.1415927f * (float)(mDir_y - Dir_get(mOld_pos[0], mOld_pos[2], mPos[0], mPos[2])) / 2048.0f;
    }
    offset_x = dist1 * -sinf(dir_y);
    offset_z = dist1 * cosf(dir_y);
    mAdj.offset_set(offset_x, 0.0f, offset_z, 0);
    mCyl.offset_set(offset_x, 0.0f, offset_z, 0);
}

#endif
