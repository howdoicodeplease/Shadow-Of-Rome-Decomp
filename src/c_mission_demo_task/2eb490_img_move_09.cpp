// Recovered from c_mission_demo_task.cpp: img_move_09 at 0x2eb490, 280 bytes.
// img_move_09: switch 0->1 fallthrough, --mTimer != 0

#ifndef RECOVERED_IMG_MOVE_09_CPP
#define RECOVERED_IMG_MOVE_09_CPP

// classMISSION_DEMO_IMAGE::img_move_09 (0x2eb490): mission demo image
// motion 09. Starts at alpha 0x4000 with a 30 frame wait; from cut 32
// it slides by (320, -200) per frame, then jumps to the second frame
// of its strip; from cut 64 it scrolls right by 32 per frame and hides
// itself at 0x2000.

class classTEX_HANDLE;
class IMG_DATA_TBL;

class classMISSION_DEMO_IMAGE {
public:
    unsigned char mId;
    unsigned char mRno;
    unsigned char mNext_flag;
    unsigned char mPrio;
    unsigned short mDir;
    unsigned short mTimer;
    int mDpos_x;
    int mDpos_y;
    short mUpos;
    short mVpos;
    unsigned short mW;
    unsigned short mH;
    unsigned short mAlpha;
    unsigned short pad16[1];
    float mScale;
    classTEX_HANDLE *mphTex;
    IMG_DATA_TBL *mpTbl;
    classMISSION_DEMO_IMAGE *mpPrev;
    classMISSION_DEMO_IMAGE *mpNext;

    void img_move_09(unsigned char cut_no);
};

void classMISSION_DEMO_IMAGE::img_move_09(unsigned char cut_no)
{
    switch (mRno) {
    case 0:
        mAlpha = 0x4000;
        mTimer = 30;
        mNext_flag = 1;
        mRno++;
    case 1:
        if (cut_no >= 32) {
            if (--mTimer != 0) {
                mNext_flag = 0;
                mDpos_x += 320;
                mDpos_y += -200;
            } else {
                mDpos_x = 0x1240;
                mDpos_y = 0x2b0;
                mH = 0x880;
                mUpos += mW;
                mNext_flag = 1;
                mRno++;
            }
        }
        break;
    case 2:
        if (cut_no >= 64) {
            mNext_flag = 0;
            mDpos_x += 32;
            if (mDpos_x >= 0x2000) {
                mAlpha = 0;
                mNext_flag = 0xff;
            }
        }
        break;
    }
}

#endif
