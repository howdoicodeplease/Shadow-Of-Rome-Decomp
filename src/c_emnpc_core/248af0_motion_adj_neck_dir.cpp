// Recovered from c_emnpc_core.cpp: motion_adj_neck_dir at 0x248af0, 496 bytes.
// motion_adj_neck_dir

#ifndef RECOVERED_MOTION_ADJ_NECK_DIR_CPP
#define RECOVERED_MOTION_ADJ_NECK_DIR_CPP

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::motion_adj_neck_dir
// at 0x248af0, 496 bytes. Turns an enemy or NPC's motion so that its body
// faces where its neck points. The neck's direction comes, by the adjust
// mode, from the forward axis of a joint's matrix (the given joint, or the
// resource's head or neck joint for -1 and -2; mode 3 always the neck
// joint), or from the character's own direction turned half round. The
// motion's null direction is set to it and the motion is turned by the
// difference from the character's direction.

#include "include/vu0.h"

class classMOTION_SPLINE;

extern "C" short Dir_get(float, float, float, float);

struct EMNPC_RES_INFO {
    unsigned char _pad_0[0xd];
    unsigned char mNeck_jnt;       // +0x0d
    unsigned char mHead_jnt;       // +0x0e
};

extern EMNPC_RES_INFO ** DAT_00432c40[];

class classEMNPC_CORE {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;      // +0x08
    unsigned char mRes_id;         // +0x09
    unsigned char _pad_a[0xb0 - 0xa];
    short mDir_x;                  // +0xb0
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];          // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x750 - 0x220];
    short mNeck_adj_flag;          // +0x750
    void motion_adj_neck_dir(int neck_no);

    // The direction of a joint's forward axis; -1 is the resource's head
    // joint and -2 its neck joint.
    int jnt_dir(int jnt_no)
    {
        sceVu0FVECTOR vec = {0.0f, 0.0f, 1.0f, 0.0f};

        if (jnt_no == -1) {
            jnt_no = DAT_00432c40[mRes_group][mRes_id]->mHead_jnt;
        }
        if (jnt_no == -2) {
            jnt_no = DAT_00432c40[mRes_group][mRes_id]->mNeck_jnt;
        }
        sceVu0ApplyMatrix(vec, mpMtx[jnt_no], vec);
        return Dir_get(0.0f, 0.0f, vec[0], vec[2]) & 0xfff;
    }
};

extern "C" int Dir_diff_get(int, int);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);

void classEMNPC_CORE::motion_adj_neck_dir(int neck_no)
{
    int neck_dir;
    int dir_diff;

    switch (mNeck_adj_flag) {
    case 0:
        return;
    case 1:
        neck_dir = jnt_dir(neck_no);
        break;
    case 2:
        neck_dir = mDir_y + 2048;
        break;
    case 3:
        neck_dir = jnt_dir(-2);
        break;
    }
    neck_dir &= 0xfff;
    dir_diff = Dir_diff_get(mDir_y, neck_dir);
    null_dir_y_hosei(mpMotion_spline, neck_dir);
    move_sub_rotate_y(mpMotion_spline, dir_diff, 0);
}

#endif
