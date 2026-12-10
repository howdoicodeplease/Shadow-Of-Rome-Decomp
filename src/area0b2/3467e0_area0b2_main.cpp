// Recovered from area0b2.cpp: area0b2_main at 0x3467e0, 940 bytes.
// area0b2 per-frame script

// Recovered from area0b2.cpp: area0b2_main at 0x3467e0, 940 bytes.
// Per-frame script for area 0b2. In scenario 1 it plays sound 2849 once
// the timer reaches 1500; in scenario 0 it keeps sound 2848 going. In
// scenario 2 it flips action attribute bit 2 on the (3,0)/(5,2) pair by
// whether the player has item 137 (also raising flag 0x200000 at scene 64)
// and on the (3,1)/(5,1) pair once the counter reaches 450, queues messages
// 10 and 731 when their attributes are hit, and keeps sound 2848 going.

#ifndef RECOVERED_AREA0B2_MAIN_CPP
#define RECOVERED_AREA0B2_MAIN_CPP

#include "include/vu0.h"

class classAREA;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *act_atr_check(unsigned char a0, unsigned char a1, unsigned char a2,
                                 unsigned char a3);
    ACT_ATR_PARAM *data_get(unsigned char a0, unsigned char a1, unsigned char a2);
};

class classMESSAGE {
public:
    int queue(short no, unsigned char pri, unsigned int flag);
};

class classSCENARIO {
public:
    unsigned char item_check(unsigned char lv, unsigned int no);
};

extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classSCENARIO DAT_00551c00;
extern short DAT_004be2e0;
extern unsigned short DAT_004be338;
extern unsigned short DAT_0053e320;
extern unsigned int DAT_00552234;
extern unsigned char DAT_00552505;
extern unsigned short DAT_00552b30;
extern unsigned char DAT_0055140f;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg,
             signed char Par0, unsigned char Par1);

// The player character kind is bits 4..7 of the save word.
static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

// The item level is 0 for the two main characters, 1 for kind 1 and 2 otherwise.
static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

static inline void se_2848(void)
{
    sceVu0FVECTOR pos = {-1009.0f, 0.0f, -4318.0f, 1.0f};

    se_call(0x90c00, 2848, pos, 4, 0, 0);
}

void area0b2_main(classAREA *pArea)
{
    ACT_ATR_PARAM *ptr;

    switch (DAT_004be2e0) {
    case 1:
        if (DAT_0053e320 == 1500) {
            float pos[4];

            pos[0] = 748.0f;
            pos[1] = 0.0f;
            pos[2] = -524.0f;
            pos[3] = 1.0f;
            se_call(0x530c00, 2849, pos, 0, 0, 0);
        }
        break;
    case 0: {
        se_2848();
        break;
    }
    case 2: {
        if (DAT_00551c00.item_check(pl_item_lv(), 137) == 1) {
            if (DAT_00552505 == 64) {
                DAT_00552234 |= 0x200000;
            }
            if ((ptr = DAT_004e8080.data_get(3, 0, 255)) != 0) {
                ptr->mFlag &= ~2;
            }
            if ((ptr = DAT_004e8080.data_get(5, 2, 255)) != 0) {
                ptr->mFlag |= 2;
            }
        } else {
            if ((ptr = DAT_004e8080.data_get(3, 0, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            if ((ptr = DAT_004e8080.data_get(5, 2, 255)) != 0) {
                ptr->mFlag &= ~2;
            }
        }
        if (DAT_00552b30 >= 450) {
            if ((ptr = DAT_004e8080.data_get(3, 1, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            if ((ptr = DAT_004e8080.data_get(5, 1, 255)) != 0) {
                ptr->mFlag &= ~2;
            }
        } else {
            if ((ptr = DAT_004e8080.data_get(3, 1, 255)) != 0) {
                ptr->mFlag &= ~2;
            }
            if ((ptr = DAT_004e8080.data_get(5, 1, 255)) != 0) {
                ptr->mFlag |= 2;
            }
        }
        if (DAT_004e8080.act_atr_check(1, 5, 2, 255) != 0) {
            DAT_004f0830.queue(10, 255, 0);
        }
        if (DAT_004e8080.act_atr_check(1, 5, 1, 255) != 0) {
            DAT_004f0830.queue(731, DAT_0055140f ? 3 : 0, 0);
        }
        se_2848();
        break;
    }
    }
}

#endif
