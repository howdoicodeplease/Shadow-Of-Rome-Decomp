#ifndef RECOVERED_C_MOTION_BASE_SETUP_CPP
#define RECOVERED_C_MOTION_BASE_SETUP_CPP

#include "include/recovered_types.h"

// Recovered from c_motion_base.cpp: classMOTION_BASE::setup at
// 0x23c0f0, 80 bytes. The slope work is only reset when it exists; the model
// and sequence mask are stored unconditionally.

struct SLOPE_ADJ_WORK {
    unsigned int mMatrix[6];
    unsigned int mZero[3];
    unsigned char mFlag24;
    unsigned char mFlag25;
    unsigned char mFlag26;
};

void classMOTION_BASE::setup(classMODEL* pModel, unsigned int seq_mask)
{
    SLOPE_ADJ_WORK* work = mpSlope_adj_work;
    mpModel = pModel;
    mSequence_mask = seq_mask;
    if (work != 0) {
        work->mFlag24 = 0;
        work->mFlag26 = 0;
        work->mFlag25 = 0;
        work->mMatrix[0] = 0x3f800000;
        work->mMatrix[1] = 0x3f800000;
        work->mMatrix[2] = 0x3f800000;
        work->mMatrix[3] = 0x3f800000;
        work->mMatrix[4] = 0x3f800000;
        work->mMatrix[5] = 0x3f800000;
        work->mZero[0] = 0;
        work->mZero[1] = 0;
        work->mZero[2] = 0;
    }
}

#endif
