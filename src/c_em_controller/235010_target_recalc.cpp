// Recovered from c_em_controller.cpp: target_recalc at 0x235010, 232 bytes.
// small thread: target_recalc

#ifndef RECOVERED_TARGET_RECALC_CPP
#define RECOVERED_TARGET_RECALC_CPP

// classEM_CONTROLLER::target_recalc  0x235010  (232 bytes)  from c_em_controller.cpp
// Clears every target pointer and flag, then re-picks the protect target:
// the player for group 0, otherwise the nearest character when the
// environment allows a search; with no protect group the target is lost.

class classOBJ_MODEL;

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1596];
    signed char mCtrl_env_type; // +0x63c
    unsigned char _pad_63d[0x64c - 0x63d];
    float mSearch_dist; // +0x64c
    unsigned char _pad_650[0x69a - 0x650];
    signed char mProtect_target_group; // +0x69a
    unsigned char _pad_69b[1];
    classOBJ_MODEL *mpProtect_target; // +0x69c
    void *m6a0; // +0x6a0
    void *m6a4; // +0x6a4
    void *m6a8; // +0x6a8
    void *mpDamage_target; // +0x6ac
    void *mpTouch_target; // +0x6b0
    unsigned char _pad_6b4[44];
    void *m6e0; // +0x6e0
    unsigned char _pad_6e4[32];
    unsigned short mTarget_set_flag; // +0x704
    unsigned short mTarget_detect_flag; // +0x706
    unsigned short mTarget_lock_flag; // +0x708
    unsigned short mTarget_lost_flag; // +0x70a
    unsigned char _pad_70c[0xb64 - 0x70c];
    void *mb64; // +0xb64
    unsigned char _pad_b68[44];
    void *mb94; // +0xb94
    void target_recalc(void);
};

extern classOBJ_MODEL *DAT_004e6e60;

classOBJ_MODEL *Emc_env_around_char_search(classEM_CONTROLLER *, float, int, int, unsigned long);

void classEM_CONTROLLER::target_recalc(void)
{
    mTarget_lock_flag = 0;
    mTarget_set_flag = 0;
    mTarget_detect_flag = 0;
    mTarget_lost_flag = 0x7e;
    m6a4 = 0;
    m6a8 = 0;
    mpDamage_target = 0;
    mpTouch_target = 0;
    m6e0 = 0;
    m6a0 = 0;
    mb64 = 0;
    mb94 = 0;
    mpProtect_target = 0;
    if (mProtect_target_group >= 0) {
        if (mProtect_target_group == 0)
            mpProtect_target = DAT_004e6e60;
        else if (mCtrl_env_type)
            mpProtect_target = Emc_env_around_char_search(this, mSearch_dist, -1, 0, 0);
        if (mpProtect_target) {
            mTarget_lock_flag |= 1;
            mTarget_set_flag |= 1;
            mTarget_detect_flag |= 1;
        }
    } else {
        mTarget_lost_flag |= 1;
        mpProtect_target = 0;
    }
}

#endif
