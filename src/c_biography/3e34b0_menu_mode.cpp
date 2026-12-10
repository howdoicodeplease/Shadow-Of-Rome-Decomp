// Recovered from c_biography.cpp: menu_mode at 0x3e34b0, 420 bytes.
// biography menu input; pad trigger cached in a local (retail loads it once)

// classBIOGRAPHY::menu_mode  0x3e34b0  (420 bytes)
// Biography menu input: up/down move the cursor (and the scroll window,
// which shows at most 8 rows), circle opens the selected entry and cross
// leaves; a cursor move plays the cursor sound.

#ifndef RECOVERED_MENU_MODE_CPP
#define RECOVERED_MENU_MODE_CPP

extern unsigned int DAT_004bd31c;   // pad trigger bits

class classBIOGRAPHY {
public:
    unsigned char _pad_0[0xfac];
    unsigned char mRno;             // +0xfac
    unsigned char mFade_rno;        // +0xfad
    unsigned char mFade_mode;       // +0xfae
    unsigned char _pad_faf[0xfb9 - 0xfaf];
    unsigned char mFb9;             // +0xfb9
    unsigned char _pad_fba[2];
    int mFbc;                       // +0xfbc
    unsigned char _pad_fc0[0xfc6 - 0xfc0];
    unsigned char mNum;             // +0xfc6
    unsigned char _pad_fc7;
    signed char mCursor;            // +0xfc8
    unsigned char _pad_fc9;
    signed char mDisp;              // +0xfca

    void menu_mode();
};

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classBIOGRAPHY::menu_mode()
{
    int bak;
    unsigned int trg;

    trg = DAT_004bd31c;
    bak = mCursor;
    if (mNum == 0) {
        if (trg & 2) {
            mRno++;
        }
        return;
    }
    if (trg & 2) {
        mRno++;
    } else if (trg & 0x20) {
        mCursor = bak - 1;
        mDisp--;
        if (mCursor < 0) {
            mCursor = 0;
        }
        if (mDisp < 0) {
            mDisp = 0;
        }
    } else if (trg & 0x10) {
        mCursor = bak + 1;
        mDisp++;
        if (mCursor >= mNum) {
            mCursor = mNum - 1;
        }
        if (mDisp >= mNum) {
            mDisp = mNum - 1;
        }
        if (mDisp >= 8) {
            mDisp = 7;
        }
    } else if (trg & 1) {
        mFade_rno = 1;
        mFade_mode = 2;
        mFb9 = 0;
        mFbc = -512;
        se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
    }
    if (mCursor != bak) {
        se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
    }
}

#endif
