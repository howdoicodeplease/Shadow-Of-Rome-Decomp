// Recovered from c_camera_ctrl.cpp: aux_control_start at 0x269370, 216 bytes.
// group3 clean C

#ifndef RECOVERED_AUX_CONTROL_START_CPP
#define RECOVERED_AUX_CONTROL_START_CPP

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[0x140];
    float mAux_rate;               // +0x140
    unsigned char _pad_144[0x182 - 0x144];
    unsigned char mStatus_flg;     // +0x182
    int aux_control_start(float rate, unsigned char flag);
};

int classCAMERA_CTRL::aux_control_start(float rate, unsigned char flag)
{
    int ret;

    ret = 0;
    if (mStatus_flg & 4)
        return ret;
    mStatus_flg |= 4;
    if (flag)
        mStatus_flg |= 0x18;
    else
        mStatus_flg &= ~0x18;
    if (mAux_rate < rate) {
        mAux_rate += 1.0f;
        if (mAux_rate > rate)
            mAux_rate = rate;
    } else {
        mAux_rate -= 1.0f;
        if (mAux_rate < rate)
            mAux_rate = rate;
    }
    if (mAux_rate > 1.0f)
        mAux_rate = 1.0f;
    else if (mAux_rate < 0.0f)
        mAux_rate = 0.0f;
    ret = 1;
    return ret;
}

#endif
