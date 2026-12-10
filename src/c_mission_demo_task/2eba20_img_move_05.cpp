// Recovered from c_mission_demo_task.cpp: img_move_05 at 0x2eba20, 384 bytes.
// big10 clean C

#include "include/vu0.h"
// Recovered from c_mission_demo_task.cpp: classMISSION_DEMO_IMAGE::img_move_05
// at 0x2eba20. Cut 5 of the mission demo image: waits for the confirm
// button, then scrolls the image up while fading it in; once it has
// scrolled 4096 it starts over. Past cut frame 112 it is hidden.

#ifndef RECOVERED_IMG_MOVE_05_CPP
#define RECOVERED_IMG_MOVE_05_CPP

struct MISSION_DEMO_POS {
    unsigned char _pad_0[4];
    short mX;                       // +0x4
    short mY;                       // +0x6
};

class classMISSION_DEMO_IMAGE {
public:
    unsigned char mCut;             // +0x00
    unsigned char mStep;            // +0x01
    unsigned char mDisp;            // +0x02
    unsigned char _pad_3[5];
    int mScroll;                    // +0x08
    int mScroll_y;                  // +0x0c
    unsigned char _pad_10[0x18 - 0x10];
    unsigned short mAlpha;          // +0x18
    unsigned char _pad_1a[0x24 - 0x1a];
    MISSION_DEMO_POS *mpPos;        // +0x24
    void img_move_05(unsigned char cut_no);
};

extern unsigned char DAT_00550129;
extern unsigned char DAT_0055012a;

void classMISSION_DEMO_IMAGE::img_move_05(unsigned char cut_no)
{
    if (cut_no >= 112) {
        mAlpha = 0;
        mDisp = 255;
        return;
    }
    switch (mStep) {
    case 0:
        mStep++;
        mDisp = 1;
    case 1:
        if (!(DAT_0055012a & 2)) {
            break;
        }
        mStep++;
        mScroll = mpPos->mX;
        mScroll_y = mpPos->mY;
    case 2:
        mScroll_y -= 4;
        mAlpha += 256;
        if (mAlpha >= 0x8000) {
            mAlpha = 0x8000;
            mStep++;
        }
        break;
    case 3:
        mScroll_y -= 4;
        if (mScroll_y < -4095) {
            mAlpha = 0;
            mStep = 1;
        } else if (mScroll_y > -3584) {
            mAlpha = 0x8000;
        } else {
            DAT_00550129 |= 1;
            mAlpha = (unsigned short)Vu0FloatToInt(32768.0f * ((-4096 - mScroll_y) / -512.0f));
        }
        break;
    }
}

#endif
