// Recovered from c_mission_demo_task.cpp: img_move_08 at 0x2eb5b0, 264 bytes.
// big10 clean C

// Recovered from c_mission_demo_task.cpp: classMISSION_DEMO_IMAGE::img_move_08
// at 0x2eb5b0. Cut 8 of the mission demo image: fades the alpha in, holds it
// for 256 frames, then from frame 131 fades it out again.

#ifndef RECOVERED_IMG_MOVE_08_CPP
#define RECOVERED_IMG_MOVE_08_CPP

class classMISSION_DEMO_IMAGE {
public:
    unsigned char mCut;             // +0x00
    unsigned char mStep;            // +0x01
    unsigned char mDisp;            // +0x02
    unsigned char _pad_3[3];
    unsigned short mTimer;          // +0x06
    int mScroll;                    // +0x08
    unsigned char _pad_c[0x18 - 0xc];
    unsigned short mAlpha;          // +0x18
    void img_move_08(unsigned char cut_no);
};

void classMISSION_DEMO_IMAGE::img_move_08(unsigned char cut_no)
{
    switch (mStep) {
    case 0:
        mDisp = 0;
        mTimer = 256;
        mStep++;
    case 1:
        mAlpha += 2048;
        if (mAlpha >= 0x8000) {
            mAlpha = 0x8000;
        }
        if (--mTimer == 0) {
            mDisp = 1;
            mStep++;
        }
        break;
    case 2:
        if (cut_no < 131) {
            break;
        }
        mDisp = 0;
        mStep++;
    case 3:
        if (mAlpha <= 2048) {
            mAlpha = 0;
            mDisp = 1;
            mStep++;
        } else {
            mAlpha -= 2048;
        }
        break;
    }
}

#endif
