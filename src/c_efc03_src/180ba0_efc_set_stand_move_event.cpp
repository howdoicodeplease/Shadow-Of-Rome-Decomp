// Recovered from c_efc03_src.cpp: efc_set_stand_move_event at 0x180ba0, 1032 bytes.
// efc_set_stand_move_event

#ifndef RECOVERED_EFC_SET_STAND_MOVE_EVENT_CPP
#define RECOVERED_EFC_SET_STAND_MOVE_EVENT_CPP

// classEFC_SET_STAND::efc_set_stand_move_event at 0x180ba0, 1032 bytes
// (c_efc03_src.icp). Per-frame update of a standing sprite: decides
// visibility, steps the colour animation, then the alpha fade and the radius
// fade (each a sine wave or a clamped random walk).

#include "include/vu0.h"

struct EFC_SET_DATA_STAND {
    unsigned char _pad_0[0xb];
    unsigned char alpha;           // +0x0b
    unsigned char _pad_c;
    unsigned char disp_mode;       // +0x0d
    unsigned char _pad_e;
    unsigned char disp_mask;       // +0x0f
    unsigned char _pad_10[0x24 - 0x10];
    unsigned short radius;         // +0x24
    unsigned char _pad_26[0x32 - 0x26];
    unsigned short fade_spd;       // +0x32
    unsigned char _pad_34[2];
    unsigned short size_spd;       // +0x36
};

class classEFC_SET_STAND {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x20 - 0x12];
    unsigned char _pad_20[3];
    unsigned char mA;              // +0x23
    unsigned short mRadius;        // +0x24
    unsigned char _pad_26[0x90 - 0x26];
    EFC_SET_DATA_STAND * mpData;   // +0x90
    unsigned char _pad_94[4];
    unsigned char mCol_flag;       // +0x98
    unsigned char mCol_add;        // +0x99
    signed char mCol_wait;         // +0x9a
    unsigned char mCol_no;         // +0x9b
    unsigned int * mpCol_tbl;      // +0x9c
    unsigned char mFade_flag;      // +0xa0
    unsigned char mFade_type;      // +0xa1
    unsigned short mFade_angle;    // +0xa2
    float mFade_width;             // +0xa4
    unsigned char mSize_flag;      // +0xa8
    unsigned char mSize_type;      // +0xa9
    unsigned short mSize_angle;    // +0xaa
    float mSize_width;             // +0xac
    void efc_set_stand_move_event(void);
};

// Sine table, 4096 entries for one turn.
extern float DAT_004232f0[4096];
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004e74a5;

extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

#define mFade_lo (((unsigned char *)this)[0xa2])
#define mFade_hi (((unsigned char *)this)[0xa3])
#define mFade_step (((unsigned char *)this)[0xa4])
#define mSize_lo (((unsigned short *)this)[0xaa / 2])
#define mSize_hi (((unsigned short *)this)[0xac / 2])
#define mSize_step (((unsigned short *)this)[0xae / 2])
inline int MIN(int a, int b) { if (b < a) a = b; return a; }
inline int MAX(int a, int b) { if (a < b) a = b; return a; }

inline int disp_check(unsigned char mode, unsigned char mask)
{
    if (mode) {
        if (DAT_004ea16c & 0x40000000) {
            if (mode & 2) {
                return 0;
            }
        } else {
            if (mode & 1) {
                return 0;
            }
        }
    }
    if (mask) {
        if (!(unsigned char)~(mask | DAT_004e74a5)) {
            return 0;
        }
    }
    return 1;
}

void classEFC_SET_STAND::efc_set_stand_move_event(void)
{
    if (disp_check(mpData->disp_mode, mpData->disp_mask)) {
        mStatus |= 1;
    } else {
        mStatus &= 0xfffe;
    }
    if ((mCol_flag & 0x40) ? 1 : 0) {
        if (--mCol_wait <= 0) {
            unsigned int no = mCol_no + mCol_add;
            int temp = 0xff >> ((mCol_flag & 0x30) >> 4);
            if (no > temp) {
                if (mCol_flag & 0x80) {
                    no = no - temp - 1;
                } else {
                    no = temp;
                    mCol_flag &= 0xbf;
                }
            }
            mCol_no = no;
            mCol_wait = mCol_flag & 0xf;
        }
        *(unsigned int *)&_pad_20 = (*(unsigned int *)&_pad_20 & 0xff000000) | (mpCol_tbl[mCol_no] & 0xffffff);
    }
    if (mFade_flag) {
        if (mFade_type == 0) {
            float * pSin = DAT_004232f0;
            float s = pSin[(short)mFade_angle & 0xfff];
            int base = mpData->alpha;
            mA = base + (unsigned char)(mFade_width * (0.5f * (1.0f + s)));
            mFade_angle = (mFade_angle + mpData->fade_spd) & 0xfff;
        } else {
            int a = mA;
            int n;
            if (RAND_STEP() & 1) {
                if ((n = a + mFade_step) > mFade_hi) n = mFade_hi;
            } else {
                if ((n = a - mFade_step) < mFade_lo) n = mFade_lo;
            }
            mA = n;
        }
    }
    if (mSize_flag) {
        if (mSize_type == 0) {
            float * pSin = DAT_004232f0;
            float s = pSin[(short)mSize_angle & 0xfff];
            int base = mpData->radius;
            mRadius = base + (unsigned short)(mSize_width * (0.5f * (1.0f + s)));
            mSize_angle = (mSize_angle + mpData->size_spd) & 0xfff;
        } else {
            int a = mRadius;
            int n;
            if ((RAND_STEP() >> 3) & 1) {
                if ((n = a + mSize_step) > mSize_hi) n = mSize_hi;
            } else {
                if ((n = a - mSize_step) < mSize_lo) n = mSize_lo;
            }
            mRadius = n;
        }
    }
}

#endif
