// Recovered from c_efc09.cpp: efc0900_sand_smoke at 0x1cf310, 520 bytes.
// big10 clean C

// Recovered from c_efc09.cpp: classEFC09::efc0900_sand_smoke at 0x1cf310.
// Moves one sand smoke sprite: scrolls its UV, steps the colour table
// animation, then fades in, holds and fades out before ending itself.

#ifndef RECOVERED_EFC0900_SAND_SMOKE_CPP
#define RECOVERED_EFC0900_SAND_SMOKE_CPP

#include "include/vu0.h"

struct EFC09_DATA {
    unsigned char _pad_0[2];
    unsigned char hold;             // +0x02
    unsigned char fade_out;         // +0x03
    unsigned char _pad_4[0xc - 4];
    unsigned short u_spd;           // +0x0c
    unsigned short v_spd;           // +0x0e
};

inline int flag_ck(unsigned char flag, unsigned char mask)
{
    if (flag & mask) {
        return 1;
    }
    return 0;
}

class classEFC09 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x20 - 0x12];
    union {
        unsigned int mColor;        // +0x20
        unsigned char mRgba[4];
    };
    unsigned short mU;              // +0x24
    unsigned short mV;              // +0x26
    unsigned char _pad_28[0x2c - 0x28];
    unsigned char mMode;            // +0x2c
    unsigned char _pad_2d[0x90 - 0x2d];
    int mTimer;                     // +0x90
    unsigned int mAlpha;            // +0x94
    unsigned int mAlpha_spd;        // +0x98
    unsigned int mAlpha_now;        // +0x9c
    unsigned char _pad_a0[0xac - 0xa0];
    unsigned char mCol_flag;        // +0xac
    unsigned char mCol_add;         // +0xad
    signed char mCol_wait;          // +0xae
    unsigned char mCol_no;          // +0xaf
    unsigned int *mpCol_tbl;        // +0xb0
    EFC09_DATA *mpData;             // +0xb4
    void efc0900_sand_smoke(void);
};

void classEFC09::efc0900_sand_smoke(void)
{
    mU += mpData->u_spd;
    mV += mpData->v_spd;
    if (flag_ck(mCol_flag, 0x40)) {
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
        mMode = 1;
    case 1:
        mAlpha_now += mAlpha_spd;
        mRgba[3] = mAlpha_now >> 24;
        if (--mTimer == 0) {
            mTimer = mpData->hold;
            mRgba[3] = mAlpha;
            mMode = 2;
        }
        break;
    case 2:
        if (--mTimer == 0) {
            mAlpha_spd = (mAlpha << 24) / mpData->fade_out;
            mAlpha_now = mRgba[3] << 24;
            mMode = 3;
        }
        break;
    case 3:
        if (mAlpha_now <= mAlpha_spd) {
            mRgba[3] = 0;
            mStatus |= 0x8000;
        } else {
            mAlpha_now -= mAlpha_spd;
            mRgba[3] = mAlpha_now >> 24;
        }
        break;
    }
}

#endif
