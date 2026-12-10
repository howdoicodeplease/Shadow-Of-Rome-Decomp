// Recovered from c_mission_demo_task.cpp: img_move_01 at 0x2ebf10, 224 bytes.
// big10 clean C

// Recovered from c_mission_demo_task.cpp: classMISSION_DEMO_IMAGE::img_move_01
// at 0x2ebf10. Cut 1 of the mission demo image: from frame 16 fades the
// alpha up to 0x8000, then from frame 64 scrolls the image until 8192.

#ifndef RECOVERED_IMG_MOVE_01_CPP
#define RECOVERED_IMG_MOVE_01_CPP

class classMISSION_DEMO_IMAGE {
public:
    unsigned char mCut;             // +0x00
    unsigned char mStep;            // +0x01
    unsigned char mDisp;            // +0x02
    unsigned char _pad_3[5];
    int mScroll;                    // +0x08
    unsigned char _pad_c[0x18 - 0xc];
    unsigned short mAlpha;          // +0x18
    void img_move_01(unsigned char cut_no);
};

void classMISSION_DEMO_IMAGE::img_move_01(unsigned char cut_no)
{
    switch (mStep) {
    case 0:
        mDisp = 1;
        mStep++;
    case 1:
        if (cut_no < 16) {
            break;
        }
        if (mAlpha < 0x8000) {
            mDisp = 0;
            mAlpha += 128;
        } else {
            mAlpha = 0x8000;
            mDisp = 1;
            mStep++;
        }
        break;
    case 2:
        if (cut_no < 64) {
            break;
        }
        mDisp = 0;
        mScroll += 32;
        if (mScroll < 8192) {
            break;
        }
        mAlpha = 0;
        mDisp = 255;
        mStep++;
        break;
    }
}

#endif
