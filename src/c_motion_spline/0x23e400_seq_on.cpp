struct SPLINE_MOTION_WORK {
    unsigned char _pad0[0x2dc];
    unsigned int Attr;
    unsigned char _pad1a[0x5];
    unsigned char Motion_no;
    unsigned char _pad1b[0xa];
    unsigned int Frame_no;
    unsigned int Frame_no_max;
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
    unsigned int seq_on(unsigned int attr, unsigned int work_attr);
    unsigned char _pad0[0x1d0];
    SPLINE_MOTION_WORK* mpSpline_motion_work;
    unsigned char _pad1[0x24];
    signed char mMotion_work_no_tbl[4];
};

unsigned int classMOTION_SPLINE::seq_on(unsigned int attr, unsigned int work_attr)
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
        p->Sequence = p->Sequence | attr;
        return p->Sequence;
    }
    return 0;
}
