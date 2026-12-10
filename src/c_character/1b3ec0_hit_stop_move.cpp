// Recovered from c_character.cpp: hit_stop_move at 0x1b3ec0, 288 bytes.
// small thread: hit_stop_move

#ifndef RECOVERED_HIT_STOP_MOVE_CPP
#define RECOVERED_HIT_STOP_MOVE_CPP

// classCHARACTER::hit_stop_move  0x1b3ec0  (288 bytes)  from c_character.cpp
// Hit-stop and hit-slow: during a hit stop the motion is frozen; during a
// hit slow it runs at a speed that ramps back up to normal, and when the
// slow ends the motion frame is resynchronised.

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[0x34];
    unsigned int mFlag; // +0x34
    void frame_add_set(int add, unsigned int no);
    unsigned int frame_no_get(unsigned int no);
    void frame_no_org_set(unsigned int frame, unsigned int no);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMotion; // +0x21c
    unsigned char _pad_220[0x5da - 0x220];
    short mHit_stop_frame_add; // +0x5da
    unsigned char _pad_5dc[2];
    short mHit_stop_cnt; // +0x5de
    short mHit_slow_timer; // +0x5e0
    short mHit_slow_cnt; // +0x5e2
    void hit_stop_move(void);
};

void classCHARACTER::hit_stop_move(void)
{
    if (mHit_stop_cnt) {
        if (--mHit_stop_cnt > 0) {
            mpMotion->frame_add_set(0, 0);
            mpMotion->mFlag |= 0x40000000;
            return;
        }
        mpMotion->frame_add_set(mHit_stop_frame_add, 0);
    }
    if (mHit_slow_cnt) {
        if (--mHit_slow_cnt > 0) {
            mpMotion->frame_add_set(mHit_stop_frame_add * (mHit_slow_timer - mHit_slow_cnt) / mHit_slow_timer, 0);
        } else {
            mpMotion->frame_no_org_set(mpMotion->frame_no_get(0) << 8, 0);
            mpMotion->frame_add_set(mHit_stop_frame_add, 0);
        }
    }
    mpMotion->mFlag &= ~0x40000000;
}

#endif
