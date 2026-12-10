// Recovered from c_status.cpp: normal_mode at 0x2fdd80, 380 bytes.
// big10 clean C

#ifndef RECOVERED_NORMAL_MODE_CPP
#define RECOVERED_NORMAL_MODE_CPP

// Recovered from c_status.cpp: classSTATUS::normal_mode at 0x2fdd80.
// Status screen list mode: cancel fades out and leaves, up/down move the
// cursor within the list, confirm opens the detail view of the selected
// entry. A cursor move plays the cursor sound.

#ifndef RECOVERED_C_STATUS_NORMAL_MODE_CPP
#define RECOVERED_C_STATUS_NORMAL_MODE_CPP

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
    unsigned char m05;              // +0x05
    signed char mDetail;            // +0x06
    unsigned char m07;              // +0x07
    unsigned char _pad_8[4];
    int mScroll;                    // +0x0c
    signed char mItem[9];           // +0x10
    unsigned char mOrder[9];        // +0x19
    unsigned char mState[9];        // +0x22
    unsigned char mNum;             // +0x2b
    void normal_mode();
};

extern classFADE_TASK DAT_00503b40;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd31c;

void se_call(unsigned int id, unsigned int work, float *pos, unsigned int flag, signed char vol, unsigned char pan);

void classSTATUS::normal_mode()
{
    int bak;
    int trg;
    int rep;

    trg = DAT_004bd318;
    rep = DAT_004bd31c;
    bak = mCursor;
    if (trg & 2) {
        mSub_rno0++;
        DAT_00503b40.fade_out(10, 0, 0, 255, 0xfffffd);
    } else if (rep & 0x20) {
        mCursor = bak - 1;
        if (mCursor < 0) {
            mCursor = 0;
        }
    } else if (rep & 0x10) {
        mCursor = bak + 1;
        if (mCursor > mNum - 1) {
            mCursor = mNum - 1;
        }
    } else if (trg & 1) {
        mDetail = mItem[mOrder[bak]];
        mState[mOrder[mCursor]] = 6;
        mSub_rno1 = 1;
        mSub_rno2 = 0;
        m07 = 0;
        m05 = 0;
        mScroll = -388;
        se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
    }
    if (mCursor != bak) {
        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
    }
}

#endif

#endif
