// Recovered from c_screen_effect.cpp: quake at 0x158bb0, 280 bytes.
// big10 clean C

// Recovered from c_screen_effect.cpp: classSCREEN_EFFECT::quake at 0x158bb0.
// Screen shake: counts the quake timer down (a negative timer never ends)
// and moves the display offset by the quake width scaled by the remaining
// time, flipping the direction every frame while the flip flag is set.

#ifndef RECOVERED_QUAKE_CPP
#define RECOVERED_QUAKE_CPP

class classSCREEN_EFFECT {
public:
    unsigned char _pad_0[0x50];
    unsigned char mQuake_dir;       // +0x50
    unsigned char _pad_51;
    unsigned short mQuake_x;        // +0x52
    unsigned short mQuake_y;        // +0x54
    short mQuake_time;              // +0x56
    short mQuake_time_max;          // +0x58

    void quake(short *pDisp_x, short *pDisp_y);
};

extern unsigned char DAT_004ea14a;

void classSCREEN_EFFECT::quake(short *pDisp_x, short *pDisp_y)
{
    unsigned short x;
    unsigned short y;
    short t;

    if ((t = mQuake_time) == 0) {
        return;
    }
    if (t > 0) {
        mQuake_time--;
        if ((t = mQuake_time) == 0) {
            mQuake_time = 0;
            mQuake_x = 0;
            mQuake_y = 0;
            return;
        }
    }
    x = (mQuake_x * t / mQuake_time_max) >> 8;
    y = (mQuake_y * t / mQuake_time_max) >> 8;
    if (mQuake_dir & 1) {
        *pDisp_x = *pDisp_x + x;
    } else {
        *pDisp_x = *pDisp_x - x;
    }
    if (mQuake_dir & 2) {
        *pDisp_y = *pDisp_y + y;
    } else {
        *pDisp_y = *pDisp_y - y;
    }
    if (DAT_004ea14a) {
        mQuake_dir ^= 0xff;
    }
}

#endif
