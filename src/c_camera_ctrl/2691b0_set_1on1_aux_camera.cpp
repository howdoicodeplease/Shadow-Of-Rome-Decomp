// Recovered from c_camera_ctrl.cpp: set_1on1_aux_camera at 0x2691b0, 136 bytes.
// pos0/pos1 copies use sceVu0CopyVector from include/vu0.h

#ifndef RECOVERED_SET_1ON1_AUX_CAMERA_CPP
#define RECOVERED_SET_1ON1_AUX_CAMERA_CPP

#include "include/vu0.h"

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[0xd];
    unsigned char mD;
    unsigned char _pad_e;
    unsigned char mF;
    unsigned char _pad_10[0x80 - 0x10];
    sceVu0FVECTOR m80;
    sceVu0FVECTOR m90;
    unsigned char _pad_a0[0xfc - 0xa0];
    short mFC;
    short mFE;
    unsigned char _pad_100[0x138 - 0x100];
    float m138;
    float m13C;
    unsigned char _pad_140[0x174 - 0x140];
    int m174;
    unsigned char _pad_178[0x182 - 0x178];
    unsigned char m182;
    int set_1on1_aux_camera(float* pos0, float* pos1, float pos_rate, float dis_rate,
                            short dir_x, short dir_y, unsigned char flag);
};

int classCAMERA_CTRL::set_1on1_aux_camera(float* pos0, float* pos1, float pos_rate,
                                           float dis_rate, short dir_x, short dir_y,
                                           unsigned char flag)
{
    int ret = 0;
    if ((m182 & 4) == 0) {
        m174 |= 0x4000;
        mF = 0;
        sceVu0CopyVector(m90, pos0);
        sceVu0CopyVector(m80, pos1);
        m13C = pos_rate;
        m138 = dis_rate;
        mFC = dir_x;
        mFE = dir_y;
        if ((mD & 0x7f) == flag) {
            mD = flag & 0x7f;
        }
        else {
            mD = flag | 0x80;
        }
        ret = 1;
    }
    return ret;
}

#endif
