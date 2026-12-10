// Recovered from c_emnpc_core.cpp: neck_dir_calc at 0x248ce0, 204 bytes.
// neck joint forward axis to 12-bit direction

#ifndef RECOVERED_NECK_DIR_CALC_CPP
#define RECOVERED_NECK_DIR_CALC_CPP

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::neck_dir_calc at
// 0x248ce0, 204 bytes. Turns the neck joint's forward axis into a
// 12-bit direction. Neck numbers -1 and -2 select the resource's
// default neck joints.

#include "include/vu0.h"

struct EM_RES_INFO {
    unsigned char _pad_0[0xd];
    unsigned char neck_sub;  // +0xd
    unsigned char neck_main; // +0xe
};

extern EM_RES_INFO** DAT_00432c40[];

extern "C" short Dir_get(float, float, float, float);

class classEMNPC_CORE {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group; // +0x8
    unsigned char mRes_id;    // +0x9
    unsigned char _pad_a[0xe0 - 0xa];
    sceVu0FMATRIX* mpMtx;     // +0xe0
    int neck_dir_calc(int neck_no);
};

int classEMNPC_CORE::neck_dir_calc(int neck_no)
{
    sceVu0FVECTOR vec = {0.0f, 0.0f, 1.0f, 0.0f};

    if (neck_no == -1) {
        neck_no = DAT_00432c40[mRes_group][mRes_id]->neck_main;
    }
    if (neck_no == -2) {
        neck_no = DAT_00432c40[mRes_group][mRes_id]->neck_sub;
    }
    sceVu0ApplyMatrix(vec, mpMtx[neck_no], vec);
    return Dir_get(0.0f, 0.0f, vec[0], vec[2]) & 0xfff;
}

#endif
