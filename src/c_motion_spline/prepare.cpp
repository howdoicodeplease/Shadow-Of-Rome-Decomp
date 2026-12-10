#ifndef RECOVERED_C_MOTION_SPLINE_PREPARE_CPP
#define RECOVERED_C_MOTION_SPLINE_PREPARE_CPP

// Recovered from c_motion_spline.cpp: classMOTION_SPLINE::prepare at 0x242860,
// 156 bytes.  For every spline motion work (mMotion_work_num at +0x1f4), clears
// bit 3 of Attr (+0x2dc), then clears bit 0 of Attr (+0xe0) in each of its
// mIk_num (+0x1f5) 256-byte IK_WORK records.  Finally clears bit 2 of
// classMOTION_BASE::mCommon_attr (+0x34).
//
// There is no outer `if (mMotion_work_num != 0)`: the for-loop precheck is the
// only entry test, and adding the if duplicates it as a beqz/sltu pair.  The
// struct sizes are load-bearing: SPLINE_MOTION_WORK is 816 bytes (stride seen
// in the outer t1 += 0x330) and IK_WORK is 256 bytes (inner t0 += 0x100).

class classMOTION_BASE {
public:
    unsigned char pad0[0x34];
    unsigned int mCommon_attr;
};

class IK_WORK {
public:
    unsigned char pad[0xe0];
    unsigned int Attr;
    unsigned char pad2[0x100 - 0xe4];
};

class SPLINE_MOTION_WORK {
public:
    unsigned char pad[0x2c0];
    IK_WORK *pIk_work;
    unsigned char pad2[0x2dc - 0x2c4];
    unsigned int Attr;
    unsigned char pad3[0x330 - 0x2e0];
};

class classMOTION_SPLINE : public classMOTION_BASE {
public:
    unsigned char pad0[0x1d0 - 0x38];
    SPLINE_MOTION_WORK *mpSpline_motion_work;
    unsigned char pad1[0x1f4 - 0x1d4];
    unsigned char mMotion_work_num;
    unsigned char mIk_num;

    void prepare();
};

void classMOTION_SPLINE::prepare()
{
    SPLINE_MOTION_WORK *pSmw;
    unsigned int i, j;
    for (i = 0; i < mMotion_work_num; i++) {
        pSmw = &mpSpline_motion_work[i];
        pSmw->Attr &= ~8;
        for (j = 0; j < mIk_num; j++)
            pSmw->pIk_work[j].Attr &= ~1;
    }
    mCommon_attr &= ~4;
}

#endif
