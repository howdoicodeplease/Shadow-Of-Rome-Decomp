// Recovered from c_motion_spline.cpp: frame_no_org_set at 0x23e020, 208 bytes.
// frame_no_org_set matched (group2)

#ifndef RECOVERED_FRAME_NO_ORG_SET_CPP
#define RECOVERED_FRAME_NO_ORG_SET_CPP

// classMOTION_SPLINE::frame_no_org_set at 0x23e020 (c_motion_spline.cpp).

struct SPLINE_MOTION_WORK {
    unsigned char _pad_0[0x2d0];
    unsigned int m2d0;             // +0x2d0
    unsigned char _pad_2d4[0x2dc - 0x2d4];
    unsigned int Attr;             // +0x2dc
    unsigned int m2e0;             // +0x2e0
    unsigned char _pad_2e4;
    unsigned char Motion_no;       // +0x2e5
    unsigned char _pad_2e6[0x2f0 - 0x2e6];
    unsigned int Frame_no;         // +0x2f0
    unsigned int Frame_no_max;     // +0x2f4
    unsigned char _pad_2f8[0x300 - 0x2f8];
    unsigned int Frame_no_int;     // +0x300
    float m304;                    // +0x304
    float m308;                    // +0x308
    unsigned int Sequence;         // +0x30c
    unsigned int Sequence_old;     // +0x310
    unsigned char _pad_314[0x330 - 0x314];
};

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[0x8c];
    unsigned int m8c;              // +0x8c
    float m90;                     // +0x90
    float m94;                     // +0x94
    unsigned int m98;              // +0x98
    unsigned int m9c;              // +0x9c
    unsigned int ma0;              // +0xa0
    unsigned char _pad_a4[4];
    unsigned int ma8;              // +0xa8
    unsigned int mac;              // +0xac
    unsigned short mb0;            // +0xb0
    unsigned char mb2;             // +0xb2
    unsigned char mb3;             // +0xb3
    unsigned char _pad_b4[0x1d0 - 0xb4];
    SPLINE_MOTION_WORK * mpSpline_motion_work; // +0x1d0
    unsigned char _pad_1d4[0x1f8 - 0x1d4];
    signed char mMotion_work_no_tbl[4];        // +0x1f8
    unsigned int frame_no_org_set(unsigned int frame_no, unsigned int work_attr);
};

static inline SPLINE_MOTION_WORK * work_get(classMOTION_SPLINE * pMs, unsigned int work_attr)
{
    int idx = pMs->mMotion_work_no_tbl[work_attr & 3];
    if (idx < 0) {
        return 0;
    }
    return &pMs->mpSpline_motion_work[idx];
}

unsigned int classMOTION_SPLINE::frame_no_org_set(unsigned int frame_no, unsigned int work_attr)
{
    SPLINE_MOTION_WORK * pWork;

    pWork = work_get(this, work_attr);
    if (!pWork) {
        return 0;
    }
    pWork->Frame_no = frame_no;
    pWork->Frame_no_int = frame_no >> 8;
    pWork->Sequence = pWork->Sequence_old;
    pWork->Sequence_old = 0;
    ma8 = pWork->m2e0;
    mb3 = mb2;
    mb2 = pWork->Motion_no;
    mac = pWork->Frame_no >> 8;
    mb0 = pWork->Frame_no_max >> 8;
    m9c = pWork->Sequence;
    ma0 = pWork->Sequence_old;
    m8c = pWork->m2d0;
    m94 = pWork->m308;
    m90 = pWork->m304;
    m98 = pWork->Attr;
    return 1;
}

#endif
