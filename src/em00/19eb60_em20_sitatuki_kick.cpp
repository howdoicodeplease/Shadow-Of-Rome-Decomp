// Recovered from em00.cpp: em20_sitatuki_kick at 0x19eb60, 452 bytes.

#ifndef RECOVERED_EM20_SITATUKI_KICK_CPP
#define RECOVERED_EM20_SITATUKI_KICK_CPP

// Recovered em20_sitatuki_kick at 0x19eb60, 452 bytes.
// Enemy 20 crouching kick. Step 0 starts the attack motion, registers the
// attack and sets a forward speed that closes on the target over 13 frames
// (capped at 100 units). Step 1 moves forward until frame 13. Step 2 waits
// for the motion to end, then ends the action.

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
    unsigned char _pad_220[0x28];
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[0x2c8];
    classTARGET *mpTarget;          // +0x514
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
};

extern "C" float sqrtf(float);
extern int DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void Pos_set(classEMNPC_EX *, float, float, float);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

void em20_sitatuki_kick(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    float dist;

    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 0, 1);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2624, 64);
        atck_disable_entry(&DAT_004e7ce0, pEm, 2, 300);
        pEm->mSpd_z = 0.0f;
        if (pEm->mpTarget != 0) {
            dist = sqrtf((pEm->mpTarget->mPos[0] - pEm->mPos[0]) * (pEm->mpTarget->mPos[0] - pEm->mPos[0])
                       + (pEm->mpTarget->mPos[2] - pEm->mPos[2]) * (pEm->mpTarget->mPos[2] - pEm->mPos[2]));
            if (!(dist <= 100.0f)) dist = 100.0f;
            pEm->mSpd_z = dist / 13.0f;
        }
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
        break;
    case 1:
        Pos_set(pEm, 0.0f, 0.0f, pEm->mSpd_z);
        if (pEm->mpMotion->frame_no_get(0) >= 13) {
            pCtrl->mTask_rno1++;
        }
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    pEm->mpMotion->mFlag |= 8;
}

#endif
