// Recovered from c_character.cpp: hit_stop_init at 0x1b3fe0, 416 bytes.
// small clean C

#ifndef RECOVERED_HIT_STOP_INIT_CPP
#define RECOVERED_HIT_STOP_INIT_CPP

struct MOTION_DATA {
    unsigned char _pad_0[0x320];
    unsigned int mFrame_max;
};

struct MOTION_WORK {
    unsigned char _pad_0[0x1d0];
    MOTION_DATA *pData;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void motion_set(int frame, unsigned int blend);
    unsigned int attr_get(unsigned int track_no);
    void attr_set(unsigned int attr, unsigned int track_no);
    int frame_add_get(unsigned int track_no);
    unsigned int frame_no_get(unsigned int track_no);
    unsigned char motion_no_get(unsigned int track_no);
};

class classCHARACTER {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[500];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[953];
    signed char mHit_stop_disable_flag; // +0x5d9
    short mHit_stop_frame_add; // +0x5da
    short mHit_stop_timer; // +0x5dc
    short mHit_stop_cnt; // +0x5de
    short mHit_slow_timer; // +0x5e0
    short mHit_slow_cnt; // +0x5e2
    unsigned char _pad_5e4[109];
    signed char mCom_attack_tame_flag; // +0x651
    void hit_stop_init(unsigned int stop_time, unsigned int slow_time, unsigned int track_no);
};

void classCHARACTER::hit_stop_init(unsigned int stop_time, unsigned int slow_time, unsigned int track_no)
{
    int flag;

    flag = 0;
    if (mHit_stop_disable_flag) {
        return;
    }
    mHit_stop_disable_flag = 1;
    if (mCondition |= 0x400000000) {
        if (mCom_attack_tame_flag == 0) {
            mCom_attack_tame_flag = -1;
        }
        mpMotion_spline->attr_set(mpMotion_spline->attr_get(0) & ~0x80, 0);
        mHit_stop_frame_add = 0x100;
    } else if (mHit_stop_cnt == 0 && mHit_slow_cnt == 0) {
        mHit_stop_frame_add = mpMotion_spline->frame_add_get(0);
    }
    if (mHit_stop_cnt < stop_time) {
        mHit_stop_timer = stop_time;
        flag = 1;
        mHit_stop_cnt = stop_time;
    }
    if (mHit_slow_cnt < slow_time) {
        mHit_slow_timer = slow_time;
        flag = 1;
        mHit_slow_cnt = slow_time;
    }
    if (flag) {
        unsigned int max = ((MOTION_WORK *)mpMotion_spline)->pData->mFrame_max;
        if (max < mpMotion_spline->frame_no_get(0)) {
            mpMotion_spline->motion_set(
                (track_no << 28) | (mpMotion_spline->motion_no_get(0) | ((mpMotion_spline->frame_no_get(0) - 1) << 16)),
                mpMotion_spline->attr_get(0));
        }
    }
}

#endif
