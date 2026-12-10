// Recovered from c_status.cpp: detail_mode at 0x2fdba0, 468 bytes.
// big10 clean C

#ifndef RECOVERED_DETAIL_MODE_CPP
#define RECOVERED_DETAIL_MODE_CPP

// Recovered from c_status.cpp: classSTATUS::detail_mode at 0x2fdba0.
// Status screen detail view: slides the panel in over 16 frames, cancel
// returns to the list, up/down scroll the detail lines and the furthest
// line seen is remembered per entry. A scroll plays the cursor sound.

#ifndef RECOVERED_C_STATUS_DETAIL_MODE_CPP
#define RECOVERED_C_STATUS_DETAIL_MODE_CPP

class classFADE_TASK {
public:
    int fade_out(unsigned short time, unsigned int a, unsigned int b, unsigned char alpha, unsigned int color);
};

class classSTATUS {
public:
    unsigned char mSub_rno0;        // +0x00
    unsigned char mSub_rno1;        // +0x01
    unsigned char mSub_rno2;        // +0x02
    unsigned char mCount;           // +0x03
    signed char mCursor;            // +0x04
    signed char mLine;              // +0x05
    signed char mDetail;            // +0x06
    unsigned char mTimer;           // +0x07
    unsigned char _pad_8[4];
    int mScroll;                    // +0x0c
    signed char mItem[9];           // +0x10
    unsigned char mOrder[9];        // +0x19
    unsigned char mState[9];        // +0x22
    unsigned char mNum;             // +0x2b
    void detail_mode();
};

extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd31c;

void se_call(unsigned int id, unsigned int work, float *pos, unsigned int flag, signed char vol, unsigned char pan);

void classSTATUS::detail_mode()
{
    int trg;
    int rep;
    int bak;
    float rate;

    trg = DAT_004bd318;
    rep = DAT_004bd31c;
    bak = mLine;
    if (mSub_rno2 == 0) {
        mTimer++;
        rate = (float)(16 - mTimer) / 16.0f;
        rate *= rate;
        rate *= rate;
        mScroll = (int)(-300.0f * rate - 88.0f);
        if (mTimer >= 16) {
            mScroll = -88;
            mSub_rno2 = 1;
        }
    }
    if (trg & 2) {
        mSub_rno1 = 0;
        se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
    } else if (rep & 0x20) {
        mLine--;
        if (mLine < 0) {
            mLine = 0;
        }
    } else if (rep & 0x10) {
        if (mDetail > 6) {
            mLine++;
            if (mLine > mDetail - 6) {
                mLine = mDetail - 6;
            }
        }
    }
    if (mState[mOrder[mCursor]] < mLine + 6) {
        mState[mOrder[mCursor]] = mLine + 6;
    }
    if (mLine != bak) {
        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
    }
}

#endif

#endif
