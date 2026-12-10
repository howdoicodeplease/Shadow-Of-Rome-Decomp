// Recovered from c_audience.cpp: cheer_cnt_add at 0x1fc6a0, 760 bytes.
// career max as an inline, product cnt*rate*cb0

// classAUDIENCE::cheer_cnt_add at 0x1fc6a0, 760 bytes.

#ifndef RECOVERED_CHEER_CNT_ADD_CPP
#define RECOVERED_CHEER_CNT_ADD_CPP

#include "include/vu0.h"

class classCOCKPIT;
class classSAVEDATA;

class classAUDIENCE {
public:
    unsigned char _pad_0[0xc50];
    unsigned char mC50;
    unsigned char _pad_c51[2];
    unsigned char mSalvo_flag;      // +0xc53
    unsigned char mC54;
    unsigned char _pad_c55[0xc74 - 0xc55];
    int mCombo;                     // +0xc74
    int mCombo_max;                 // +0xc78
    unsigned char _pad_c7c[8];
    int mCheer;                     // +0xc84
    int mCheer_max;                 // +0xc88
    unsigned char _pad_c8c[4];
    int mCnt;                       // +0xc90
    unsigned char _pad_c94[4];
    int mC98;                       // +0xc98
    unsigned char _pad_c9c[4];
    int mCa0;                       // +0xca0
    int mCa4;                       // +0xca4
    int mCa8;                       // +0xca8
    int mRate;                      // +0xcac
    int mCb0;                       // +0xcb0
    unsigned char _pad_cb4[8];
    int mId_hist[4];                // +0xcbc
    int salvo_area_check(unsigned short, unsigned char);
    int cheer_cnt_add(int id, int cnt, int combo, unsigned char flag);
};

extern classCOCKPIT DAT_004ff610;
extern classSAVEDATA DAT_00551c00;
extern unsigned short DAT_004be2e8;
extern int DAT_00551a20;

extern "C" void set_disp_salvo_id(classCOCKPIT *, unsigned char, unsigned char);
extern "C" int get_career(classSAVEDATA *, int);
extern "C" int set_career(classSAVEDATA *, int, int);

inline void career_max(int no, int val)
{
    if (get_career(&DAT_00551c00, no) < val) {
        set_career(&DAT_00551c00, no, val);
    }
}

int classAUDIENCE::cheer_cnt_add(int id, int cnt, int combo, unsigned char flag)
{
    int salvo;

    if (salvo_area_check(DAT_004be2e8, 0xff) < 0) {
        return 0;
    }
    if (id < 0 && mCnt != 0) {
        return 0;
    }
    mSalvo_flag |= flag;
    set_disp_salvo_id(&DAT_004ff610, id, flag);
    if (id >= 0) {
        mId_hist[3] = mId_hist[2];
        mId_hist[2] = mId_hist[1];
        mId_hist[1] = mId_hist[0];
        if (combo < 4) {
            int i;
            for (i = combo; i < 4; i++) {
                mId_hist[i] = -1;
            }
        }
        mId_hist[0] = id;
    }
    mCnt = cnt;
    if (mCombo < combo) {
        mCombo = combo;
    }
    if (mCombo > 99) {
        mCombo = 99;
    }
    if (mCombo_max < mCombo) {
        mCombo_max = mCombo;
    }
    career_max(7, mCombo_max);
    if (DAT_00551a20 < mCombo_max) {
        DAT_00551a20 = mCombo_max;
    }
    mCb0 = mCombo + 9;
    if (mCb0 < 10) {
        mCb0 = 10;
    }
    if (mC50 == 4 && mC54 == 4) {
        mRate = 2;
    } else {
        mRate = 1;
    }
    salvo = (mCnt * mRate * mCb0) / 10;
    mCheer += salvo;
    mC98 += salvo;
    if (mC98 < 0) {
        mC98 = 0;
    }
    if (salvo > 0) {
        mCa0 += salvo;
        if (mCa0 > 99999999) {
            mCa0 = 99999999;
        }
        mCa4 += salvo;
        if (mCa4 > 99999999) {
            mCa4 = 99999999;
        }
    }
    if (mCheer_max < mCa0) {
        mCheer_max = mCa0;
    }
    if (salvo > 0) {
        mCa8 = 180;
    }
    return mCheer;
}

#endif
