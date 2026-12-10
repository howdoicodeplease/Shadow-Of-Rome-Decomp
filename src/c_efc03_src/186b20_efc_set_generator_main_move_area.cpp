// Recovered from c_efc03_src.cpp: efc_set_generator_main_move_area at 0x186b20, 2120 bytes.
// efc_set_generator_main_move_area

#ifndef RECOVERED_EFC_SET_GENERATOR_MAIN_MOVE_AREA_CPP
#define RECOVERED_EFC_SET_GENERATOR_MAIN_MOVE_AREA_CPP

// efc_set_generator_main_move_area at 0x186b20, 2120 bytes (c_efc03_src.icp).

#ifndef RECOVERED_EFC_SET_GENERATOR_MAIN_MOVE_EVENT_CPP
#define RECOVERED_EFC_SET_GENERATOR_MAIN_MOVE_EVENT_CPP

// classEFC_SET_GENERATOR_MAIN::efc_set_generator_main_move_area at
// 0x1921c0, 2792 bytes. Per-frame update of a connected generator: follows
// its connect target (killing itself when the target is gone), steps the
// colour table animation, then runs the wait / emit / rest state machine,
// spawning sub-generators of the data's type (keyframe, path or plain, each
// optionally attached to the connect target) at random intervals.

#include "include/vu0.h"

class classEFC_SYS_COMMON;
class classEFFECT;

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[0x2e];
    unsigned short num;            // +0x2e
    unsigned short count;          // +0x30
    unsigned char _pad_32[6];
    unsigned short wait;           // +0x38
    unsigned short rest;           // +0x3a
    unsigned short interval;       // +0x3c
};

class classEFC_SET_GENERATOR_SUB {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x40 - 0x12];
    void * mpConnect;              // +0x40
    unsigned char _pad_44[0x70 - 0x44];
    sceVu0FVECTOR mConnect_ofs;    // +0x70
    unsigned char _pad_80[0xaa - 0x80];
    unsigned char mConnect0;       // +0xaa
    unsigned char mConnect1;       // +0xab
};

class classEFC_SET_GENERATOR_MAIN {
public:
    unsigned char mNo0;            // +0x0
    unsigned char mNo1;            // +0x1
    unsigned char _pad_2;
    unsigned char mType;           // +0x3
    unsigned int mAttr;            // +0x4
    unsigned char _pad_8[8];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x20 - 0x12];
    unsigned int mColor;           // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mMode;           // +0x2c
    unsigned char _pad_2d[0x40 - 0x2d];
    void * mpConnect;              // +0x40
    unsigned char _pad_44[4];
    unsigned int mConnect_dir;     // +0x48
    unsigned char _pad_4c[4];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x10];
    sceVu0FVECTOR mConnect_ofs;    // +0x70
    unsigned char _pad_80[0x10];
    EFC_SET_DATA_GENERATOR * mpData; // +0x90
    short mTimer;                  // +0x94
    short mInterval;               // +0x96
    unsigned char mCol_flag;       // +0x98
    unsigned char mCol_add;        // +0x99
    signed char mCol_wait;         // +0x9a
    unsigned char mCol_no;         // +0x9b
    unsigned int * mpCol_tbl;      // +0x9c
    unsigned char _pad_a0[2];
    unsigned short mCount;         // +0xa2
    unsigned char mConnect0;       // +0xa4
    unsigned char mConnect1;       // +0xa5
    unsigned int efc_set_generator_main_move_area(void);
};

extern classEFC_SYS_COMMON DAT_004e7490;

extern "C" classEFFECT * call(classEFC_SYS_COMMON *, unsigned long);
extern "C" void efc_set_kfrm_gen_sub_init_area(classEFC_SET_GENERATOR_SUB *, classEFC_SET_GENERATOR_MAIN *, unsigned int);
extern "C" void efc_set_path_gen_sub_init_area(classEFC_SET_GENERATOR_SUB *, classEFC_SET_GENERATOR_MAIN *, unsigned int);
extern "C" void efc_set_generator_sub_init_area(classEFC_SET_GENERATOR_SUB *, classEFC_SET_GENERATOR_MAIN *);
extern "C" void efc_set_generator_sub_calc_area(classEFC_SET_GENERATOR_SUB *, classEFC_SET_GENERATOR_MAIN *, unsigned int);

extern unsigned int DAT_004ec278;
#define RAND_STEP() (DAT_004ec278 = \
    ((DAT_004ec278 << 1) + (DAT_004ec278 >> 31) + 1) ^ 0x873ca9e5u)

inline unsigned short spread_calc(unsigned short a, unsigned short r)
{
    if (!(a & 0xf000)) {
        return a & 0xfff;
    } else {
        return (a & 0xfff) + (r & (0xfff >> (12 - (a >> 12))));
    }
}

inline int flag_ck(unsigned char flag, unsigned char mask)
{
    if (flag & mask) {
        return 1;
    }
    return 0;
}

#define CALL_ID(id) (((unsigned long)mAttr & 0xffffffffUL) << 32 | ((unsigned long)mNo0 | ((unsigned long)mNo1 << 8) | (id)))
#define MAIN this

unsigned int classEFC_SET_GENERATOR_MAIN::efc_set_generator_main_move_area(void)
{
    unsigned int result = 0;
    int num;
    classEFC_SET_GENERATOR_SUB * pEfc;

    if (flag_ck(mCol_flag, 0x40) && flag_ck(mCol_flag, 0x80)) {
        if (--mCol_wait <= 0) {
            unsigned int no = mCol_no + mCol_add;
            unsigned int max = 0xff >> ((mCol_flag & 0x30) >> 4);
            if (max < no) {
                if (mCol_flag & 0x80) {
                    no = no - max - 1;
                } else {
                    no = max;
                    mCol_flag &= 0xbf;
                }
            }
            mCol_no = no;
            mCol_wait = mCol_flag & 0xf;
        }
        mColor = (mColor & 0xff000000) | (mpCol_tbl[mCol_no] & 0xffffff);
    }
    switch (mMode) {
    case 0:
        if ((mTimer = spread_calc(mpData->rest, RAND_STEP())) == 0) {
            mTimer = spread_calc(mpData->wait, RAND_STEP() >> 3);
            mInterval = spread_calc(mpData->interval, RAND_STEP() >> 6);
            mMode = 1;
        } else {
            mMode = 2;
        }
        break;
    case 1:
        if (mInterval == 0) {
            num = spread_calc(mpData->num, RAND_STEP());
            if (!num) {
                num = 1;
            }
            switch (mType & 0xf) {
            case 7:
                do {
                    if ((pEfc = (classEFC_SET_GENERATOR_SUB *)call(&DAT_004e7490, CALL_ID(0x31030000)))) {
                        efc_set_kfrm_gen_sub_init_area(pEfc, MAIN, 0);
                    }
                } while (--num);
                break;
            case 8:
                do {
                    if ((pEfc = (classEFC_SET_GENERATOR_SUB *)call(&DAT_004e7490, CALL_ID(0x32030000)))) {
                        efc_set_path_gen_sub_init_area(pEfc, MAIN, 0);
                    }
                } while (--num);
                break;
            default:
                do {
                    if ((pEfc = (classEFC_SET_GENERATOR_SUB *)call(&DAT_004e7490, CALL_ID(0x30030000)))) {
                        efc_set_generator_sub_init_area(pEfc, MAIN);
                        efc_set_generator_sub_calc_area(pEfc, MAIN, 0);
                    }
                } while (--num);
                break;
            }
            mInterval = spread_calc(mpData->interval, RAND_STEP() >> 3);
            result = 1;
        } else {
            mInterval--;
        }
        if (mpData->count) {
            if (++mCount == mpData->count) {
                mMode = 3;
                break;
            }
        }
        if (--mTimer <= 0) {
            if ((mTimer = spread_calc(mpData->rest, RAND_STEP())) == 0) {
                mTimer = spread_calc(mpData->wait, RAND_STEP() >> 3);
                mInterval = spread_calc(mpData->interval, RAND_STEP() >> 6);
                mMode = 1;
            } else {
                mMode = 2;
            }
        }
        break;
    case 2:
        if (--mTimer <= 0) {
            mTimer = spread_calc(mpData->wait, RAND_STEP() >> 3);
            mInterval = spread_calc(mpData->interval, RAND_STEP() >> 6);
            mMode = 1;
        }
        break;
    case 3:
        mStatus |= 0x8000;
        break;
    }
    return result;
}

#endif

#endif
