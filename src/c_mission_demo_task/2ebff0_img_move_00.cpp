// Recovered from c_mission_demo_task.cpp: img_move_00 at 0x2ebff0, 360 bytes.
// big10 clean C

// Recovered from c_mission_demo_task.cpp: classMISSION_DEMO_IMAGE::img_move_00
// at 0x2ebff0. Cut 0 of the mission demo image: from frame 65 zooms the
// image to 2048, from frame 96 slides it for 128 frames and then snaps it to
// the image data position, and from frame 128 hides it.

#ifndef RECOVERED_IMG_MOVE_00_CPP
#define RECOVERED_IMG_MOVE_00_CPP

struct MISSION_DEMO_IMAGE_DATA {
    unsigned char _pad_0[4];
    short x;                        // +0x04
    short y;                        // +0x06
};

class classMISSION_DEMO_IMAGE {
public:
    unsigned char mCut;             // +0x00
    unsigned char mStep;            // +0x01
    unsigned char mDisp;            // +0x02
    unsigned char _pad_3;
    unsigned short mScale;          // +0x04
    unsigned short mTimer;          // +0x06
    int mX;                         // +0x08
    int mY;                         // +0x0c
    unsigned char _pad_10[4];
    unsigned short mScale2;         // +0x14
    unsigned char _pad_16[2];
    unsigned short mAlpha;          // +0x18
    unsigned char _pad_1a[0x24 - 0x1a];
    MISSION_DEMO_IMAGE_DATA *mpData; // +0x24
    void img_move_00(unsigned char cut_no);
};

void classMISSION_DEMO_IMAGE::img_move_00(unsigned char cut_no)
{
    switch (mStep) {
    case 0:
        mAlpha = 0x8000;
        mDisp = 1;
        mStep++;
    case 1:
        if (cut_no < 65) {
            break;
        }
        mDisp = 0;
        mScale += 6;
        if (mScale < 2048) {
            break;
        }
        mScale = 2048;
        mDisp = 1;
        mStep++;
        break;
    case 2:
        if (cut_no < 96) {
            break;
        }
        mDisp = 0;
        mStep++;
        mTimer = 128;
        mScale2 = 8192;
    case 3:
        if (mTimer-- != 0) {
            mX += 21;
            mY += 14;
        } else {
            mX = mpData->x + 2720;
            mY = mpData->y + 1792;
            mDisp = 1;
            mStep++;
        }
        break;
    case 4:
        if (cut_no < 128) {
            break;
        }
        mAlpha = 0;
        mDisp = 255;
        break;
    }
}

#endif
