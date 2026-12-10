// Recovered from c_weapon.cpp: hold_pos_set at 0x1a2db0, 560 bytes.
// classWEAPON::hold_pos_set; RAND_STEP + 3x-eval ABS

#ifndef RECOVERED_HOLD_POS_SET_CPP
#define RECOVERED_HOLD_POS_SET_CPP

#include "include/vu0.h"

class classMODEL_BASE {
public:
    unsigned char _pad[4];
};

struct WEP_OFFSET_TBL {
    unsigned char _pad_0[4];
    float mPos_x;   // +0x4
    float mPos_y;   // +0x8
    float mPos_z;   // +0xc
    short mRot_x;   // +0x10
    short mRot_y;   // +0x12
    short mRot_z;   // +0x14
};

class classCHARACTER {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char _pad_2[46];
    unsigned long mFlag;            // +0x30
    unsigned char _pad_38[24];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_54[94];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[6];
    unsigned short mBa;             // +0xba
    unsigned char _pad_bc[1449];
    signed char m665;               // +0x665
};

class classWEAPON {
public:
    unsigned char _pad_0[80];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_54[94];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[400];
    float mSpd_y; // +0x244
    float mSpd_z; // +0x248
    unsigned char _pad_24c[312];
    classCHARACTER *mpParent;       // +0x384
    unsigned char _pad_388[12];
    signed char mParent_jnt_no; // +0x394
    unsigned char _pad_395[7];
    float mOfs_x;                   // +0x39c
    float mOfs_y;                   // +0x3a0
    float mOfs_z;                   // +0x3a4
    short mJnt_rot_x; // +0x3a8
    short mJnt_rot_y; // +0x3aa
    short mJnt_rot_z; // +0x3ac
    unsigned char _pad_3ae[354];
    char *mpWep_data;               // +0x510
    int hold_pos_set(int jnt_no);
};

extern int DAT_004ec270;

extern "C" int Dir_diff_get(int, int);
extern "C" void jnt_parent_set_dir(classMODEL_BASE *, unsigned char, classMODEL_BASE *, signed char, float, float, float, short, short, short);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)
#define ABS(x) ((x) < 0 ? -(x) : (x))

int classWEAPON::hold_pos_set(int jnt_no)
{
    WEP_OFFSET_TBL *pOfs_tbl;

    pOfs_tbl = (WEP_OFFSET_TBL *)(mpWep_data + 288);
    mSpd_y = 0.0f;
    mSpd_z = 0.0f;
    if (mpParent->mRno1 >= 0 && mpParent->mRno1 < 4) {
        if (mpParent->mBa > 8) {
            mParent_jnt_no = 8;
        } else {
            mParent_jnt_no = 0;
        }
        mOfs_x = pOfs_tbl->mPos_x;
        mOfs_y = pOfs_tbl->mPos_y;
        mOfs_z = pOfs_tbl->mPos_z;
        mJnt_rot_x = (pOfs_tbl->mRot_x + ((RAND_STEP() & 0x1ff) - 256)) & 0xfff;
        mJnt_rot_z = pOfs_tbl->mRot_z;
        if (((mpParent->mFlag & 8) && mpParent->m665 != 0) ||
            (!(mpParent->mFlag & 8) && ABS(Dir_diff_get(mDir_y, mpParent->mDir_y)) <= 1024)) {
            mJnt_rot_y = (pOfs_tbl->mRot_y + ((RAND_STEP() & 0x1ff) - 256)) & 0xfff;
        } else {
            mJnt_rot_y = (pOfs_tbl->mRot_y + ((RAND_STEP() & 0x1ff) - 2304)) & 0xfff;
        }
        mDir_y = 0;
        jnt_parent_set_dir(&mModel, jnt_no, &mpParent->mModel, mParent_jnt_no, mOfs_x, mOfs_y, mOfs_z,
                           mJnt_rot_x, mJnt_rot_y, mJnt_rot_z);
        return 1;
    }
    return 0;
}

#endif
