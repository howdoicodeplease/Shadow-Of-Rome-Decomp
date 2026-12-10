// Recovered from c_act_atr.cpp: hit_check at 0x1d84b0, 452 bytes.
// big10 clean C

// classACT_ATR::hit_check at 0x1d84b0, 452 bytes.

#ifndef RECOVERED_HIT_CHECK_CPP
#define RECOVERED_HIT_CHECK_CPP

// Returns the action attribute hit at pos: the one with the best (lowest)
// priority, or among equals the nearest. Flag bit 0 stops at the first hit.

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
    ACT_ATR_PARAM *hit_check(float *pos, short dir_y, unsigned int flag);
};

ACT_ATR_PARAM *classACT_ATR::hit_check(float *pos, short dir_y, unsigned int flag)
{
    ACT_ATR_PARAM *pParam;
    ACT_ATR_PARAM *pRet;
    int i;
    float dist2;
    float dist2_min;
    unsigned char prio_tmp;

    prio_tmp = 255;
    pRet = 0;
    dist2_min = 3.4028235e38f;
    if (mpData_ptr == 0) {
        return 0;
    }
    i = mpData_ptr[3];
    pParam = (ACT_ATR_PARAM *)(mpData_ptr + mpData_ptr[1]);
    while (i > 0) {
        dist2 = hit_check_sub(pParam, pos, dir_y);
        if (dist2 >= 0.0f) {
            if (flag & 1) {
                goto end;
            }
            if (pParam->Prio < prio_tmp) {
                prio_tmp = pParam->Prio;
                pRet = pParam;
            } else if (dist2_min > dist2) {
                dist2_min = dist2;
                pRet = pParam;
            }
        }
        i--, pParam++;
    }
    pParam = mParam;
    for (i = 0; i < 64; i++, pParam++) {
        if (pParam->Act_id) {
            dist2 = hit_check_sub(pParam, pos, dir_y);
            if (dist2 >= 0.0f) {
                if (flag & 1) {
                    goto end;
                }
                if (pParam->Prio < prio_tmp) {
                    prio_tmp = pParam->Prio;
                    pRet = pParam;
                } else if (dist2_min > dist2) {
                    dist2_min = dist2;
                    pRet = pParam;
                }
            }
        }
    }
end:
    return pRet;
}

#endif
