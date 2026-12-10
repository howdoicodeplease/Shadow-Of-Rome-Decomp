// Recovered from c_weapon.cpp: jnt_param_set at 0x1a1e90, 556 bytes.
// big10 clean C

#ifndef RECOVERED_JNT_PARAM_SET_CPP
#define RECOVERED_JNT_PARAM_SET_CPP

// classWEAPON::jnt_param_set  0x1a1e90  (556 bytes)
// from c_weapon.cpp.  Sets the weapon joint rotation from its offset table
// for the hold state flag (0/1 equip, 2 put, 3 throw) and rebuilds the
// joint's virtual matrix with the table offset.

#include "include/vu0.h"

struct _JNT_WK {
    unsigned char _pad_0[0xc0];
    short mRot_x;                   // +0xc0
    short mRot_y;                   // +0xc2
    short mRot_z;                   // +0xc4
};

struct WEP_OFFSET_TBL {
    int id;
    float ofs[3];
    short rot[3];
    short pad;
};

class classWEAPON {
public:
    unsigned char _pad_0[0xb0];
    short mDir_x;                   // +0xb0
    unsigned char _pad_b2[0x1e];
    _JNT_WK *mpJnt;                 // +0xd0
    unsigned char _pad_d4[0x414];
    unsigned long mWep_equip_flag;  // +0x4e8
    unsigned long mWep_throw_flag;  // +0x4f0
    unsigned char _pad_4f8[0x18];
    WEP_OFFSET_TBL *mpOfs_tbl;      // +0x510
    void jnt_param_set(int flag);
};

extern unsigned int DAT_004ec270;

void Om_make_virtual_matrix_XYZ(_JNT_WK *jnt, float *out);
void Om_make_virtual_matrix_ZYX(_JNT_WK *jnt, float *out);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classWEAPON::jnt_param_set(int flag)
{
    _JNT_WK *pJnt;
    WEP_OFFSET_TBL *pOfs_tbl;
    sceVu0FVECTOR ofs;

    pJnt = mpJnt;
    switch (flag) {
    case 0:
        pOfs_tbl = &mpOfs_tbl[11];
        if ((mWep_equip_flag & 0x7000) == 0x4000) {
            pJnt->mRot_x = pOfs_tbl->rot[0];
            pJnt->mRot_z = pOfs_tbl->rot[2];
        }
    case 1:
        pOfs_tbl = &mpOfs_tbl[11];
        if (flag == 0)
            pJnt->mRot_y = pOfs_tbl->rot[1];
        if ((mWep_throw_flag & 0x7000) == 0x4000)
            break;
        if ((mWep_equip_flag & 0x7000) == 0x2000) {
            if (mWep_equip_flag & 0x100000)
                pJnt->mRot_x = pOfs_tbl->rot[0] + (RAND_STEP() & 0x1ff) - 256;
            else
                pJnt->mRot_x = pOfs_tbl->rot[0];
        } else {
            pJnt->mRot_x = pOfs_tbl->rot[0];
        }
        pJnt->mRot_z = pOfs_tbl->rot[2];
        break;
    case 2:
        pOfs_tbl = &mpOfs_tbl[11];
        pJnt->mRot_x = pOfs_tbl->rot[0];
        pJnt->mRot_y = pOfs_tbl->rot[1];
        pJnt->mRot_z = pOfs_tbl->rot[2];
        mDir_x = 0;
        break;
    case 3:
        pOfs_tbl = &mpOfs_tbl[10];
        if ((mWep_throw_flag & 0x7000) == 0x2000) {
            pJnt->mRot_x -= pOfs_tbl->rot[0];
            pJnt->mRot_y -= pOfs_tbl->rot[1];
            pJnt->mRot_z = pOfs_tbl->rot[2];
        } else if ((mWep_throw_flag & 0x7000) == 0x3000) {
            pJnt->mRot_y += pOfs_tbl->rot[1];
        } else if ((mWep_throw_flag & 0x7000) == 0x1000) {
            pJnt->mRot_x = pOfs_tbl->rot[0];
            pJnt->mRot_z = pOfs_tbl->rot[2];
        }
        break;
    }
    ofs[0] = pOfs_tbl->ofs[0];
    ofs[1] = pOfs_tbl->ofs[1];
    ofs[2] = pOfs_tbl->ofs[2];
    ofs[3] = 1.0f;
    if ((mWep_throw_flag & 0x7000) == 0x3000)
        Om_make_virtual_matrix_XYZ(pJnt, ofs);
    else
        Om_make_virtual_matrix_ZYX(pJnt, ofs);
}

#endif
