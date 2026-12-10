// Recovered from em00.cpp: em00_sitatuki_kneedrop at 0x19ed30, 740 bytes.

#ifndef RECOVERED_EM00_SITATUKI_KNEEDROP_CPP
#define RECOVERED_EM00_SITATUKI_KNEEDROP_CPP

// Recovered from em00.cpp: em00_sitatuki_kneedrop at 0x19ed30, 740 bytes.
// Enemy 00 knee drop onto a downed target. Step 0 starts the attack motion
// and registers the attack. Step 1 waits for the wind-up, then jumps
// (upward speed 14) with a forward speed that reaches the target over 24
// frames, capped at 150 units. Step 2 falls under gravity until it lands.
// Steps 3 and 4 hold the knee down and get up at frame 9, or skip to the
// end when the attack hit. Step 5 waits for the motion and ends the action.

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void frame_add_set(int frame, unsigned int blend);

    unsigned char _pad_4[0x30];
    unsigned int mFlag;             // +0x34

    unsigned int frame_no_get(unsigned int no);
};

struct HIT_WORK {
    unsigned char _pad_0[0x88];
    int mHit_flag;                  // +0x88
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int no);
};

class classTARGET {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x17c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x24];
    float mSpd_y;                   // +0x244
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[0x27c];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x4b];
    classTARGET *mpTarget;          // +0x514
    unsigned char _pad_518[0x120];
    classHIT *mpCom_attack_hit;     // +0x638
    unsigned char _pad_63c;
    unsigned char mCom_attack_work_no; // +0x63d
    unsigned char _pad_63e[0xdf];
    unsigned char mGuard_flag;      // +0x71d
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
};

extern "C" float sqrtf(float);
extern int DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void Pos_set(classEMNPC_EX *, float, float, float);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

void em00_sitatuki_kneedrop(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    float dist;

    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 0, 5);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2620, 64);
        atck_disable_entry(&DAT_004e7ce0, pEm, 2, 300);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
        pCtrl->mTask_rno2 = 0;
        pEm->mGuard_flag &= 0xcf;
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(111, 64);
            pEm->mSpd_z = 0.0f;
            if (pEm->mpTarget != 0) {
                dist = sqrtf((pEm->mpTarget->mPos[0] - pEm->mPos[0]) * (pEm->mpTarget->mPos[0] - pEm->mPos[0])
                           + (pEm->mpTarget->mPos[2] - pEm->mPos[2]) * (pEm->mpTarget->mPos[2] - pEm->mPos[2]));
                if (!(dist <= 150.0f)) dist = 150.0f;
                pEm->mSpd_z = dist / 24.0f;
            }
            pEm->mSpd_y = 14.0f;
            pEm->mJump_flag = 1;
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        pEm->mSpd_y -= 1.5f;
        Pos_set(pEm, 0.0f, pEm->mSpd_y, pEm->mSpd_z);
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
        }
        if (pEm->mJump_flag == 0) {
            pEm->mpMotion->frame_add_set(62, 64);
            pCtrl->mTask_rno1++;
        }
        pEm->mpMotion->mFlag |= 8;
        break;
    case 3:
        if (pEm->mpCom_attack_hit->get_hit_work_adr(pEm->mCom_attack_work_no)->mHit_flag != 0) {
            pCtrl->mTask_rno1 = 5;
            break;
        }
    case 4:
        if (pEm->mpMotion->frame_no_get(0) >= 9) {
            pEm->mpMotion->frame_add_set(0x9003f, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 5:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
}

#endif
