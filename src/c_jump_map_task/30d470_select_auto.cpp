// Recovered from c_jump_map_task.cpp: select_auto at 0x30d470, 360 bytes.
// select_auto: blink bounce, case chain reversed

#ifndef RECOVERED_SELECT_AUTO_CPP
#define RECOVERED_SELECT_AUTO_CPP

// classJUMP_MAP_TASK::select_auto (0x30d470): the jump map's automatic
// pick. It pulses the cursor blink, hands over to the manual selection when
// a point is chosen, and otherwise counts down, then lights the default
// point and confirms it after another 120 frames (or a button press).

class classJUMP_MAP_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;                // +0x03
    unsigned char _pad_4[0x14 - 4];
    signed char mSelect;                // +0x14
    signed char mDefault;               // +0x15
    unsigned char _pad_16[0x1a - 0x16];
    short mCursor;                      // +0x1a
    unsigned char _pad_1c[0x1e - 0x1c];
    short mTimer;                       // +0x1e
    short mBlink;                       // +0x20
    short mBlink_add;                   // +0x22

    int select();
    int select_auto();
};

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

extern unsigned int DAT_004bd318;

int classJUMP_MAP_TASK::select_auto()
{
    int ret;
    unsigned int trg;

    trg = DAT_004bd318;
    mBlink += mBlink_add;
    ret = 0;
    if (mBlink > 64 || mBlink < 0) {
        mBlink_add = -mBlink_add;
        mBlink += mBlink_add;
    }
    if (mSelect < 0) {
        return select();
    }
    switch (mRno3) {
    case 0:
        mRno3 = 1;
        mTimer = 120;
        break;
    case 1:
        if (mTimer-- <= 0 || (trg & 1)) {
            mRno3 = 2;
            mTimer = 120;
            mCursor = mDefault;
            mBlink = 64;
            mBlink_add = 1;
            se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    case 2:
        if (mTimer-- <= 0 || (trg & 1)) {
            ret = 1;
        }
        break;
    }
    return ret;
}

#endif
