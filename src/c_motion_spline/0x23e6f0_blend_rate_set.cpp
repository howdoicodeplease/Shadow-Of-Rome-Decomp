struct SPLINE_MOTION_WORK {
    unsigned char _pad0[0x2dc];
    unsigned int Attr;
    unsigned char _pad1[0x18];
    int Frame_add;
    unsigned char _pad2a[0x8];
    unsigned int Blend_flag;
    float Blend_rate;
    unsigned int Sequence;
    unsigned int Sequence_old;
    unsigned char _pad3[0x1c];
};

class classMOTION_SPLINE {
public:
    void blend_rate_set(float rate, unsigned int work_attr);
    unsigned char _pad0[0x1d0];
    SPLINE_MOTION_WORK* mpSpline_motion_work;
    unsigned char _pad1[0x24];
    signed char mMotion_work_no_tbl[4];
};

void classMOTION_SPLINE::blend_rate_set(float rate, unsigned int work_attr)
{
    int idx = mMotion_work_no_tbl[work_attr & 3];
    SPLINE_MOTION_WORK* p;
    if (idx < 0) {
        p = 0;
    }
    else {
        p = &mpSpline_motion_work[idx];
    }
    if (p != 0) {
        p->Blend_flag = 0x3f800000;
        p->Blend_rate = rate;
    }
    return;
}
