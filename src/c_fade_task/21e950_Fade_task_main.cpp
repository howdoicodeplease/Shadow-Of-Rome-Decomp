// Recovered from c_fade_task.cpp: Fade_task_main at 0x21e950, 440 bytes.
// exact; System/classFADE_TASK DWARF layouts

#ifndef RECOVERED_FADE_TASK_MAIN_CPP
#define RECOVERED_FADE_TASK_MAIN_CPP

// Fade_task_main (0x21e950): the fade task loop.

class classTASK {
public:
    void exit();
    void sleep(unsigned char);
};

class classTASK_MODULE {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mCnt0;
    unsigned char mCnt1;
    unsigned char mCnt2;
    unsigned char mCnt3;
};

class classFADE_TASK : public classTASK_MODULE {
public:
    unsigned int mFade_attr;
    unsigned int mFade_rgba;
    unsigned int mFade_prio;
    short mFade_timer;
    short mFade_timer_max;
    short mTimer16;
    unsigned char mKind;

    void task_move();
};

class classSYSTEM {
public:
    unsigned int mVsync_flg;
    int mThread_id;
    unsigned char Dummy;
    unsigned char mFrame_fin_flg;
    unsigned char mWb_id;
    unsigned char mBg_type;
    unsigned int mTimer;
    unsigned int mTask_status_back[6];
    unsigned int mSystem_flg;
    unsigned int mStatus_flg;
    unsigned int mStop_flg[5];
    unsigned int mStop_set[5];
};

extern classFADE_TASK Fade_task;
extern classSYSTEM System;
extern classTASK DAT_004bd720;

void Fade_task_main(void)
{
    Fade_task.mRno0 = 0;
    Fade_task.mRno1 = 0;
    Fade_task.mRno2 = 0;
    Fade_task.mRno3 = 0;
    while (1) {
        switch (Fade_task.mRno0) {
        case 0:
            Fade_task.mRno0 = 1;
            Fade_task.mRno1 = 0;
            Fade_task.mRno2 = 0;
            Fade_task.mRno3 = 0;
            Fade_task.mTimer16 = 0;
            System.mStatus_flg |= 0x20000000;
        case 1:
            Fade_task.task_move();
            break;
        default:
            if (Fade_task.mFade_attr & 0x40000) {
                System.mBg_type = 0;
                Fade_task.mFade_attr &= ~0x40000;
            }
            if (Fade_task.mFade_attr & 0x80000) {
                Fade_task.mFade_attr &= ~0x80000;
                System.mStop_set[1] &= 0x9e7fff;
                System.mStop_set[0] = System.mStop_set[1] | System.mStop_set[2] | System.mStop_set[3] | System.mStop_set[4];
            }
            Fade_task.mFade_attr = 0;
            Fade_task.mRno0 = 0;
            Fade_task.mRno1 = 0;
            Fade_task.mRno2 = 0;
            Fade_task.mRno3 = 0;
            System.mStatus_flg &= ~0x20000000;
            DAT_004bd720.exit();
            break;
        }
        DAT_004bd720.sleep(1);
    }
}

#endif
