// Recovered from c_mission_demo_task.cpp: img_move_06 at 0x2eb830, 496 bytes.
// big10 clean C

#ifndef RECOVERED_IMG_MOVE_06_CPP
#define RECOVERED_IMG_MOVE_06_CPP

#include "include/vu0.h"

struct MISSION_DEMO_POS {
    unsigned char _pad_0[4];
    short mX;                       // +0x4
    short mY;                       // +0x6
    unsigned char _pad_8[4];
    unsigned short mW;              // +0xc
    unsigned short mH;              // +0xe
};

class classMISSION_DEMO_IMAGE {
public:
    unsigned char mCut;             // +0x00
    unsigned char mStep;            // +0x01
    unsigned char mDisp;            // +0x02
    unsigned char _pad_3[5];
    int mScroll;                    // +0x08
    int mScroll_y;                  // +0x0c
    unsigned char _pad_10[0x14 - 0x10];
    unsigned short mW;              // +0x14
    unsigned short mH;              // +0x16
    unsigned short mAlpha;          // +0x18
    unsigned char _pad_1a[0x24 - 0x1a];
    MISSION_DEMO_POS *mpPos;        // +0x24
    void img_move_06(unsigned char cut_no);
};

extern unsigned char DAT_00550129;
extern unsigned char DAT_0055012a;

void classMISSION_DEMO_IMAGE::img_move_06(unsigned char cut_no)
{
    if (cut_no >= 128) {
        mAlpha = 0;
        mDisp = 255;
        return;
    }
    switch (mStep) {
    case 0:
        mDisp = 1;
        mAlpha = 0x8000;
        mStep = 1;
        mH = 1792;
    case 1:
        if (cut_no < 96) {
            break;
        }
        mScroll -= 6;
        mH += 14;
        if (mH >= mpPos->mH) {
            mH = mpPos->mH;
            mStep = 4;
        }
        break;
    case 2:
        if (!(DAT_0055012a & 4)) {
            break;
        }
        mStep++;
        mScroll = mpPos->mX;
        mScroll_y = mpPos->mY;
    case 3:
        mScroll -= 6;
        mAlpha += 256;
        if (mAlpha >= 0x8000) {
            mAlpha = 0x8000;
            mW = mpPos->mW;
            mStep++;
        }
        break;
    case 4:
        mScroll -= 6;
        if (mScroll < -5471) {
            mAlpha = 0;
            mStep = 2;
        } else if (mScroll > -4704) {
            mAlpha = 0x8000;
        } else {
            DAT_00550129 |= 8;
            mAlpha = (unsigned short)Vu0FloatToInt(32768.0f * ((-5472 - mScroll) / -768.0f));
        }
        break;
    }
}

#endif
