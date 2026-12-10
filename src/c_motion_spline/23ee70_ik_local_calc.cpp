// Recovered from c_motion_spline.cpp: ik_local_calc at 0x23ee70, 408 bytes.
// IK base matrices into joint buffers, then local IK per chain

#ifndef RECOVERED_IK_LOCAL_CALC_CPP
#define RECOVERED_IK_LOCAL_CALC_CPP

// Recovered from c_motion_spline.cpp: classMOTION_SPLINE::ik_local_calc at
// 0x23ee70, 408 bytes. For every spline work with IK enabled (bit 3),
// stores its base matrix into the joint matrix buffer it renders into and
// solves each active IK chain in local space. Finally the first base matrix
// goes into buffer 0.

#include "include/vu0.h"

struct IK_INFO {
    unsigned char _pad_0[0x70];
};

struct IK_WORK {
    unsigned char _pad_0[0xe0];
    unsigned int attr;  // +0xe0
    unsigned char _pad_e4[0x100 - 0xe4];
};

struct SPLINE_MOTION_WORK {
    unsigned char _pad_0[0x2c0];
    IK_WORK * pIk_work;  // +0x2c0
    unsigned char _pad_2c4[0x2dc - 0x2c4];
    unsigned int attr;   // +0x2dc
    unsigned char _pad_2e0[0x330 - 0x2e0];
};

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[0xc0];
    sceVu0FMATRIX mBase_mat[2];        // +0x0c0
    unsigned char _pad_140[0x1d0 - 0x140];
    SPLINE_MOTION_WORK * mpSmw;        // +0x1d0
    IK_INFO * mpIk_info;               // +0x1d4
    unsigned char _pad_1d8[0x1f4 - 0x1d8];
    unsigned char mSmw_num;            // +0x1f4
    unsigned char mIk_num;             // +0x1f5
    unsigned char mBase_jnt;           // +0x1f6

    void ik_local_calc_sub(IK_INFO * pInfo, IK_WORK * pWork, float (*pLmat_top)[4][4], float * oya_pos);
    void ik_local_calc(float * oya_pos);
};

// The two joint matrix buffers.
extern sceVu0FMATRIX * DAT_004b0d70[2] __attribute__((section(".sdata")));

void classMOTION_SPLINE::ik_local_calc(float * oya_pos)
{
    SPLINE_MOTION_WORK * pSmw;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < mSmw_num; i++) {
        pSmw = &mpSmw[i];
        if (!(pSmw->attr & 8)) {
            continue;
        }
        sceVu0CopyMatrix(DAT_004b0d70[(pSmw->attr & 2) >> 1][mBase_jnt],
                         mBase_mat[pSmw->attr & 1]);
        for (j = 0; j < mIk_num; j++) {
            if (!(pSmw->pIk_work[j].attr & 1)) {
                continue;
            }
            ik_local_calc_sub(&mpIk_info[j], &pSmw->pIk_work[j],
                              DAT_004b0d70[(pSmw->attr & 2) >> 1], oya_pos);
        }
    }
    sceVu0CopyMatrix(DAT_004b0d70[0][mBase_jnt], mBase_mat[0]);
}

#endif
