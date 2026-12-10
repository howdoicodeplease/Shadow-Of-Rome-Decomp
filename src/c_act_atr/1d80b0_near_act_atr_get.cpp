// Recovered from c_act_atr.cpp: near_act_atr_get at 0x1d80b0, 636 bytes.
// shuffle dup_local

#ifndef RECOVERED_NEAR_ACT_ATR_GET_CPP
#define RECOVERED_NEAR_ACT_ATR_GET_CPP

// Recovered from c_act_atr.cpp: classACT_ATR::near_act_atr_get at 0x1d80b0, 636 bytes.
// Collects up to 8 enabled action points near pos into the hit list: first
// the area's data points, then the 64 runtime points. Type 0 uses the
// action point's own hit test (facing dir_y); type 1 takes points whose
// distance from pos is within dist squared. Returns the number found.

#include "include/vu0.h"

struct ACT_ATR_PARAM {
    unsigned char Act_id;           // +0x0
    unsigned char Act_type;         // +0x1
    unsigned char Shape;            // +0x2
    unsigned char Prio;             // +0x3
    unsigned short Flags;           // +0x4
    unsigned char _pad_6[0x2a];
    sceVu0FVECTOR Pos;              // +0x30
    unsigned char _pad_40[0x40];
};

class classACT_ATR {
public:
    unsigned char _pad_0[0x14];
    ACT_ATR_PARAM * mpAct_hit_list[8]; // +0x14
    int mAct_hit_list_num;          // +0x34
    unsigned char _pad_38[4];
    unsigned char * mpData_ptr;     // +0x3c
    unsigned char _pad_40[0x10];
    ACT_ATR_PARAM mParam[64];       // +0x50

    float hit_check_sub(ACT_ATR_PARAM *pParam, float *pos, short dir_y);
    int near_act_atr_get(float * pos, short dir_y, float dist, unsigned int type);
};

extern "C" void * memset(void *, int, unsigned int);
extern "C" float sqrtf(float);

static inline float act_dist(float * pos0, float * pos1)
{
    float dx;
    float dy;
    float dz;
    float dz_b;

    dy = pos0[1] - pos1[1];
    dx = pos0[0] - pos1[0];
    dz = pos0[2] - pos1[2];
    dz_b = pos0[2] - pos1[2];
    return sqrtf(dx * dx + dy * dy + dz_b * dz);
}

int classACT_ATR::near_act_atr_get(float * pos, short dir_y, float dist, unsigned int type)
{
    ACT_ATR_PARAM * pParam;
    int i;
    int ctr;
    ACT_ATR_PARAM * pAp;

    mAct_hit_list_num = 0;
    memset(mpAct_hit_list, 0, sizeof(mpAct_hit_list));
    if (mpData_ptr != 0) {
        pParam = (ACT_ATR_PARAM *)(mpData_ptr + mpData_ptr[1]);
        for (i = mpData_ptr[3]; i > 0; i--, pParam++) {
            if (pParam->Flags & 1) {
                if ((type == 0 && hit_check_sub(pParam, pos, dir_y) >= 0.0f) ||
                    (type == 1 && act_dist(pos, pParam->Pos) <= dist * dist)) {
                    mpAct_hit_list[mAct_hit_list_num] = pParam;
                    mAct_hit_list_num++;
                    if (mAct_hit_list_num >= 8) {
                        return mAct_hit_list_num;
                    }
                }
            }
        }
    }
    pAp = mParam;
    for (ctr = 0; ctr < 64; ctr++, pAp++) {
        if (pAp->Act_id != 0 && (pAp->Flags & 1)) {
            if ((type == 0 && hit_check_sub(pAp, pos, dir_y) >= 0.0f) ||
                (type == 1 && act_dist(pos, pAp->Pos) <= dist * dist)) {
                mpAct_hit_list[mAct_hit_list_num] = pAp;
                mAct_hit_list_num++;
                if (mAct_hit_list_num >= 8) {
                    return mAct_hit_list_num;
                }
            }
        }
    }
    return mAct_hit_list_num;
}

#endif
