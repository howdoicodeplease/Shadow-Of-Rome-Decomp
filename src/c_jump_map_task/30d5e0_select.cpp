// Recovered from c_jump_map_task.cpp: select at 0x30d5e0, 348 bytes.
// classJUMP_MAP_TASK::select: trg masked with 0x3d at load

#ifndef RECOVERED_SELECT_CPP
#define RECOVERED_SELECT_CPP

// classJUMP_MAP_TASK::select (0x30d5e0): the jump map's manual pick. Returns
// 1 once confirmed; otherwise, after the repeat delay, left/up moves the
// cursor back and right/down forward (wrapping round the point count),
// lighting the new point and playing the cursor sound.

class classJUMP_MAP_TASK {
public:
    unsigned char _pad_0[0x16];
    short mWait;                        // +0x16
    unsigned char _pad_18[0x1a - 0x18];
    short mCursor;                      // +0x1a
    short mNum;                         // +0x1c
    short mTimer;                       // +0x1e
    short mBlink;                       // +0x20
    short mBlink_add;                   // +0x22

    int select();
};

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

extern unsigned int DAT_004bd318;

int classJUMP_MAP_TASK::select()
{
    int ret;
    unsigned int trg;

    trg = DAT_004bd318 & 0x3d;
    ret = 0;
    if (mWait > 0) {
        mWait--;
    }
    if (trg & 1) {
        ret = 1;
    } else if (mWait <= 0) {
        if (trg == 0x20 || trg == 8) {
            mCursor--;
            if (mCursor < 0) {
                mCursor = mNum - 1;
            }
            mBlink = 64;
            mBlink_add = 1;
            mWait = 5;
            se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
        } else if (trg == 0x10 || trg == 4) {
            mCursor++;
            if (mCursor > mNum - 1) {
                mCursor = 0;
            }
            mBlink = 64;
            mBlink_add = 1;
            mWait = 5;
            se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
        }
    }
    return ret;
}

#endif
