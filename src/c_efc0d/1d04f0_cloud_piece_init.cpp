// Recovered from c_efc0d.cpp: cloud_piece_init at 0x1d04f0, 716 bytes.
// cloud_piece_init

#ifndef RECOVERED_CLOUD_PIECE_INIT_CPP
#define RECOVERED_CLOUD_PIECE_INIT_CPP

// Recovered from efc0d.cpp: classEFC0D::cloud_piece_init at 0x1d04f0,
// 716 bytes. Sets up one cloud piece: status, colour and entry type, a
// random pattern from the set data's pattern range, a random heading
// spread around the effect's direction, a start position offset along that
// heading (and by the set data's x/z offset), and the drift vector turned
// by the effect's direction.

#include "include/vu0.h"

struct EFC0D_DATA {
    unsigned char pat_base;        // +0x00
    unsigned char pat_num;         // +0x01
    unsigned char _pad_2[8];
    unsigned short ofs_y;          // +0x0a
    unsigned short ofs_z;          // +0x0c
    unsigned char _pad_e[6];
    unsigned short pos_x;          // +0x14
    unsigned short pos_z;          // +0x16
    float spd;                     // +0x18
    unsigned int rgba;             // +0x1c
};

class classEFC0D {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char mAlpha_type;     // +0x12
    unsigned char mClut_no;        // +0x13
    unsigned char _pad_14[4];
    unsigned int * mpPat_top;      // +0x18
    unsigned char * mpPat;         // +0x1c
    unsigned int mRgba;            // +0x20
    short mPat_timer;              // +0x24
    unsigned char _pad_26[4];
    unsigned char mPat_wait;       // +0x2a
    unsigned char _pad_2b;
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x48 - 0x2d];
    short mDir_x;                  // +0x48
    short mDir_y;                  // +0x4a
    unsigned char _pad_4c[2];
    unsigned char mEntry_type;     // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x70 - 0x60];
    sceVu0FVECTOR mSpd;            // +0x70
    unsigned char _pad_80[0x90 - 0x80];
    EFC0D_DATA * mpData;           // +0x90
    unsigned char _pad_94[0x9a - 0x94];
    short mTimer;                  // +0x9a
    unsigned short mAngle;         // +0x9c
    void cloud_piece_init(void);
};

extern "C" void RotVectorY(float *, float *, short);

// Pseudo-random seeds: the shared one and the one of the area effects.
extern unsigned int DAT_004ec270;
extern unsigned int DAT_004ec278;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define RAND_STEP_AREA() (DAT_004ec278 = \
    ((DAT_004ec278 << 1) + (DAT_004ec278 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR_V ((float *)0x70000000)

void classEFC0D::cloud_piece_init(void)
{
    mStatus |= 0x47;
    mRgba = mpData->rgba;
    mClut_no = 0;
    mPat_timer = 0;
    mRno0 = 0;
    mAlpha_type = 1;
    mEntry_type = 6;
    mpPat = (unsigned char *)(mpPat_top + mpPat_top[mpData->pat_base + RAND_STEP() % mpData->pat_num + 2]);
    mPat_wait = mpPat[2];
    mAngle = (mDir_y + 0x600 + (RAND_STEP_AREA() & 0x3ff)) & 0xfff;
    Vu0SetVectorXYZ1(SPR_V, 0.0f, (float)(unsigned int)mpData->ofs_y, (float)(unsigned int)mpData->ofs_z);
    SPR_V[3] = 0.0f;
    RotVectorY(mPos, SPR_V, mAngle);
    Vu0SetVectorXYZ1(SPR_V, (float)(unsigned int)mpData->pos_x, 0.0f, (float)(unsigned int)mpData->pos_z);
    Vu0AddVector(mPos, mPos, SPR_V);
    Vu0SetVectorXYZ1(SPR_V, 0.0f, 0.0f, mpData->spd);
    SPR_V[3] = 0.0f;
    RotVectorY(mSpd, SPR_V, mDir_y);
    mTimer = 0;
}

#endif
