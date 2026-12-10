// Recovered from c_model_base.cpp: jnt_parent_reset at 0x221d10, 248 bytes.
// OpenCode recovery, verified and registered by group 1

// Recovered from c_model_base.cpp: jnt_parent_reset at 0x221d10, 248 bytes.
// Rebinds one joint to its parent and resets its angle/position/offset fields.
// Verified byte-exact (0 words, 248/248 bytes) 2026-12-05. Not registered.
// Build: --defsym sceVu0UnitMatrix=0x103328.

#ifndef RECOVERED_JNT_PARENT_RESET_CPP
#define RECOVERED_JNT_PARENT_RESET_CPP

#include "include/vu0.h"

struct _JNT_WK {
    float mat[3][4];               // +0x00
    sceVu0FVECTOR pos;             // +0x30
    sceVu0FMATRIX ofs;             // +0x40
    sceVu0FMATRIX m80;             // +0x80
    short ang[4];                  // +0xc0
    unsigned char _pad_c8[8];
    float (*pParent)[4];           // +0xd0
    unsigned char _pad_d4[1];
    unsigned char mParent_jnt_no;  // +0xd5
    unsigned char _pad_d6[0xe0 - 0xd6];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x40];
    float mPos_x;                  // +0x40
    float mPos_y;
    float mPos_z;
    unsigned char _pad_4c[0x74 - 0x4c];
    float (*mpJnt_offset)[4];      // +0x74
    unsigned char _pad_78[0x80 - 0x78];
    _JNT_WK *mpJnt;                // +0x80
    unsigned char _pad_84[0x90 - 0x84];
    float (*mpWmat)[4][4];         // +0x90
    unsigned char _pad_94[0x164 - 0x94];
    float (*mpWnmat)[4][4];        // +0x164
    void jnt_parent_reset(unsigned char child_jnt_no, unsigned char flag);
};

void classMODEL_BASE::jnt_parent_reset(unsigned char child_jnt_no,
                                       unsigned char flag)
{
    _JNT_WK * pJnt;
    float (*pOfs)[4];

    pJnt = &mpJnt[child_jnt_no];
    pOfs = &mpJnt_offset[child_jnt_no];

    if (pJnt->mParent_jnt_no == 0xff)
        pJnt->pParent = (float (*)[4])((char *)this + 0x10);
    else
        pJnt->pParent = mpWmat[pJnt->mParent_jnt_no];

    if (!(flag & 1)) {
        pJnt->ang[0] = 0;
        pJnt->ang[1] = 0;
        pJnt->ang[2] = 0;
        sceVu0UnitMatrix(pJnt->mat);
    }
    if (!(flag & 2)) {
        pJnt->pos[0] = pOfs[0][0];
        pJnt->pos[1] = pOfs[0][1];
        pJnt->pos[2] = pOfs[0][2];
    }
    mPos_x = mpWnmat[0][3][0];
    mPos_y = mpWnmat[0][3][1];
    mPos_z = mpWnmat[0][3][2];
}

#endif
