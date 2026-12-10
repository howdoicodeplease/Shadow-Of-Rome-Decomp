// Recovered from em00.cpp: em00_sitatuki_hammer at 0x19e930, 556 bytes.
// big10 clean C

// Recovered from em00.cpp: em00_sitatuki_hammer at 0x19e930. Grab attack
// "hammer": starts the swing with a 16-unit lunge that slows by 1 a frame;
// a connecting hit jumps straight to the end and plays the impact sound at
// frame 110, otherwise frame 41 starts the follow-through motion.

#ifndef RECOVERED_EM00_SITATUKI_HAMMER_CPP
#define RECOVERED_EM00_SITATUKI_HAMMER_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void frame_add_set(int frame, unsigned int blend);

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

class classEMNPC_EX {
public:
    unsigned char _pad_0;
    unsigned char mGroup;           // +0x01
    unsigned char mId;              // +0x02
    unsigned char _pad_3[29];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x17c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x28];
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[0x15a];
    short mAtck_flag;               // +0x3a6
    unsigned char _pad_3a8[0x290];
    classHIT *mpCom_attack_hit;     // +0x638
    unsigned char _pad_63c;
    unsigned char mCom_attack_work_no; // +0x63d
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
};

extern int DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void Pos_set(classEMNPC_EX *, float, float, float);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

void em00_sitatuki_hammer(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 1, 16);
        com_wep_ex_motion_set(pEm, -1, 0);
        pEm->mpMotion->frame_add_set(2652, 64);
        atck_disable_entry(&DAT_004e7ce0, pEm, 2, 300);
        thread_mask(pCtrl, 0);
        pEm->mSpd_z = 16.0f;
        pCtrl->mTask_rno1++;
        pEm->mAtck_flag &= ~0x100;
        break;
    case 1:
        if (pEm->mpCom_attack_hit->get_hit_work_adr(pEm->mCom_attack_work_no)->mHit_flag != 0) {
            pCtrl->mTask_rno1 = 3;
            pEm->mAtck_flag |= 0x100;
            break;
        }
    case 2:
        Pos_set(pEm, 0.0f, 0.0f, pEm->mSpd_z);
        pEm->mSpd_z -= 1.0f;
        if (pEm->mSpd_z <= 0.0f) {
            pEm->mSpd_z = 0.0f;
        }
        if (pEm->mpMotion->frame_no_get(0) >= 41) {
            pEm->mpMotion->frame_add_set(0x25005d, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
        }
        if (pEm->mpMotion->frame_no_get(0) == 110 && (pEm->mAtck_flag & 0x100)) {
            se_call_setid_com(0x2200090a, (unsigned int)pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
        }
        break;
    }
}

#endif
