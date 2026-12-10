#ifndef RECOVERED_C_MOTION_SPLINE_FRAME_ADD_GET_CPP
#define RECOVERED_C_MOTION_SPLINE_FRAME_ADD_GET_CPP

struct SPLINE_MOTION_WORK {
    unsigned char _pad0[0x2dc];
    unsigned int Attr;
    unsigned char _pad1[0x18];
    int Frame_add;
    unsigned char _pad2[0x10];
    unsigned int Sequence;
    unsigned int Sequence_old;
    unsigned char _pad3[0x1c];
};

class classMOTION_SPLINE {
public:
    int frame_add_get(unsigned int work_attr);
    unsigned char _pad0[0x1d0];
    SPLINE_MOTION_WORK* mpSpline_motion_work;
    unsigned char _pad1[0x24];
    signed char mMotion_work_no_tbl[4];
};

int classMOTION_SPLINE::frame_add_get(unsigned int work_attr)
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
        return p->Frame_add;
    }
    return 0;
}

#endif
