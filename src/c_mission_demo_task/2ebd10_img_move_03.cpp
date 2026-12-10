// Recovered from c_mission_demo_task.cpp: img_move_03 at 0x2ebd10, 216 bytes.
// big10 clean C

#include "include/vu0.h"
// Recovered from c_mission_demo_task.cpp: classMISSION_DEMO_IMAGE::img_move_03
// at 0x2ebd10. Cut 3 of the mission demo image: from frame 64 scrolls the
// image back by 14 per frame and fades the alpha out over the last 2048.

#ifndef RECOVERED_IMG_MOVE_03_CPP
#define RECOVERED_IMG_MOVE_03_CPP

class classMISSION_DEMO_IMAGE {
public:
    unsigned char mCut;             // +0x00
    unsigned char mStep;            // +0x01
    unsigned char mDisp;            // +0x02
    unsigned char _pad_3[5];
    int mScroll;                    // +0x08
    unsigned char _pad_c[0x18 - 0xc];
    unsigned short mAlpha;          // +0x18
    void img_move_03(unsigned char cut_no);
};

extern unsigned char DAT_00550129;

void classMISSION_DEMO_IMAGE::img_move_03(unsigned char cut_no)
{
    switch (mStep) {
    case 0:
        mAlpha = 0x8000;
        mStep++;
        mDisp = 0;
    case 1:
        if (cut_no < 64) {
            break;
        }
        mScroll -= 14;
        if (mScroll <= 0) {
            mAlpha = 0;
            mDisp = 255;
        } else if (mScroll > 2048) {
            mAlpha = 0x8000;
        } else {
            DAT_00550129 |= 1;
            mAlpha = (unsigned short)Vu0FloatToInt(32768.0f * (mScroll / 2048.0f));
        }
        break;
    }
}

#endif
