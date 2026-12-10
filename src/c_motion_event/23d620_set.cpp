// Recovered from c_motion_event.cpp: set at 0x23d620, 392 bytes.
// big10 clean C

#ifndef RECOVERED_SET_CPP
#define RECOVERED_SET_CPP

// Recovered from c_motion_event.cpp: classMOTION_EVENT::set at 0x23d620.
// Starts motion event `data` from the loaded event bank: parses its header
// (frame count, joint count, joint info and number tables, frame table,
// rate values, per-joint data offsets) and stores the start position.

#ifndef RECOVERED_C_MOTION_EVENT_SET_CPP
#define RECOVERED_C_MOTION_EVENT_SET_CPP

#include "include/vu0.h"

class classMOTION_EVENT {
public:
    unsigned char _pad_0[0x38];
    unsigned char *mpBank;          // +0x38
    unsigned char _pad_3c[0x7c - 0x3c];
    unsigned char *mpData;          // +0x7c
    unsigned char *mpJnt_info;      // +0x80
    signed char *mpJnt_no;          // +0x84
    unsigned int *mpLcp;            // +0x88
    unsigned int *mpFrame_tbl;      // +0x8c
    unsigned char _pad_90[0x98 - 0x90];
    unsigned int mFlag;             // +0x98
    unsigned int mFrame_value;      // +0x9c
    unsigned int mFrame_value_old;  // +0xa0
    unsigned char _pad_a4[0xac - 0xa4];
    unsigned int mFrame;            // +0xac
    unsigned short mFrame_max;      // +0xb0
    unsigned char _pad_b2[0xb4 - 0xb2];
    unsigned char mJnt_cnt;         // +0xb4
    unsigned char _pad_b5[0xc0 - 0xb5];
    unsigned char *mWork[64];       // +0xc0
    float mRot_rate_rev;            // +0x1c0
    float mPos_rate_rev;            // +0x1c4
    float mDpos[3];                 // +0x1c8
    unsigned char mInit_need_flag;  // +0x1d4
    unsigned int set(unsigned int data, float *dpos);
};

unsigned int classMOTION_EVENT::set(unsigned int data, float *dpos)
{
    unsigned int mot_ofs;
    unsigned char *pMot;
    float *pValue;
    unsigned int i;

    mot_ofs = ((unsigned int *)mpBank)[(data & 0xff) + 1];
    if (!mot_ofs) {
        mpData = 0;
        return 0;
    }
    pMot = mpBank + mot_ofs;
    if (!pMot) {
        mpData = 0;
        return 0;
    }
    mpData = pMot;
    mFrame_max = *(unsigned short *)pMot - 1;
    mFrame = 0;
    mJnt_cnt = pMot[2];
    mpJnt_info = pMot + 3;
    mpJnt_no = (signed char *)(mpJnt_info + mJnt_cnt);
    mpLcp = (unsigned int *)(((unsigned int)mpJnt_no + mJnt_cnt + 3) & ~3);
    mpFrame_tbl = (unsigned int *)(pMot + *mpLcp);
    mpLcp++;
    pValue = (float *)(mpLcp + mJnt_cnt);
    mRot_rate_rev = pValue[0];
    mPos_rate_rev = pValue[1];
    mInit_need_flag = 1;
    mFlag = 8;
    mFrame_value = mpFrame_tbl[mFrame];
    mFrame_value_old = 0;
    for (i = 0; i < mJnt_cnt; i++) {
        mWork[i] = pMot + mpLcp[i];
    }
    if (dpos) {
        mDpos[0] = dpos[0];
        mDpos[1] = dpos[1];
        mDpos[2] = dpos[2];
    } else {
        mDpos[0] = 0;
        mDpos[1] = 0;
        mDpos[2] = 0;
    }
    return 1;
}

#endif

#endif
