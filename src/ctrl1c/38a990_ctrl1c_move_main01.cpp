// Recovered from ctrl1c.cpp: ctrl1c_move_main01 at 0x38a990, 664 bytes.
// tooling clean C

#ifndef RECOVERED_CTRL1C_MOVE_MAIN01_CPP
#define RECOVERED_CTRL1C_MOVE_MAIN01_CPP

// ctrl1c_move_main01 at 0x38a990 (664 bytes, ctrl1c.cpp).

#include "include/vu0.h"


struct HIT_WORK {
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0x14 - 1];
    float mRadius;                 // +0x14
    unsigned char _pad_18[0x68 - 0x18];
    short m68;                     // +0x68
    unsigned char _pad_6a[0x70 - 0x6a];
    unsigned long mAttr;           // +0x70
    unsigned char _pad_78[0x80 - 0x78];
    unsigned char m80;             // +0x80
    unsigned char _pad_81[0xa8 - 0x81];
    short mA8;                     // +0xa8
};

class classHIT {
public:
    unsigned char _pad_0[4];
};

class classCTRL {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x244 - 0xa0];
    float m244;                    // +0x244
    unsigned char _pad_248[0x270 - 0x248];
    short mTimer0;                 // +0x270
    short mTimer1;                 // +0x272
    unsigned char _pad_274[0x384 - 0x274];
    classHIT mHit;                 // +0x384
    unsigned char _pad_388[0x3b0 - 0x388];
    int mFree[32];                 // +0x3b0
};

extern "C" void prepare(classHIT *);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void all_param_clear(classHIT *);

void ctrl1c_move_main01(classCTRL * pCtrl)
{
    prepare(&pCtrl->mHit);
    get_hit_work_adr(&pCtrl->mHit, 0);
    switch (pCtrl->mRno2) {
    case 0:
        if (++pCtrl->mFree[0] >= 4) {
            pCtrl->mRno2++;
        }
        get_hit_work_adr(&pCtrl->mHit, 0)->mRadius = pCtrl->mTimer0 * pCtrl->mFree[0] / 4;
        get_hit_work_adr(&pCtrl->mHit, 1)->mRadius = pCtrl->mTimer0 * pCtrl->mFree[0] / 8;
        get_hit_work_adr(&pCtrl->mHit, 2)->mRadius = pCtrl->mTimer0 * pCtrl->mFree[0] / 6;
    case 1:
        if (--pCtrl->mTimer1 > 0) {
            get_hit_work_adr(&pCtrl->mHit, 0)->mFlag = 0;
            get_hit_work_adr(&pCtrl->mHit, 1)->mFlag = 1;
            get_hit_work_adr(&pCtrl->mHit, 1)->m68 = 0;
            get_hit_work_adr(&pCtrl->mHit, 1)->m80 = 0;
            get_hit_work_adr(&pCtrl->mHit, 1)->mA8 = pCtrl->mTimer1 / 2;
            get_hit_work_adr(&pCtrl->mHit, 1)->mAttr = 0x20000400000UL;
            get_hit_work_adr(&pCtrl->mHit, 2)->mFlag = 1;
            get_hit_work_adr(&pCtrl->mHit, 2)->m68 = 0;
            get_hit_work_adr(&pCtrl->mHit, 2)->m80 = 0;
            get_hit_work_adr(&pCtrl->mHit, 2)->mA8 = pCtrl->mTimer1 / 2;
            get_hit_work_adr(&pCtrl->mHit, 2)->mAttr = 0x10000002000UL;
            pCtrl->mCondition |= 0x80000000000UL;
        } else {
            pCtrl->mRno1 = 3;
            pCtrl->mRno2 = 0;
            pCtrl->mRno3 = 0;
        }
        all_param_clear(&pCtrl->mHit);
        break;
    }
}

#endif
