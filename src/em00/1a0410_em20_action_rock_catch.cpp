// Recovered from em00.cpp: em20_action_rock_catch at 0x1a0410, 900 bytes.

#ifndef RECOVERED_EM20_ACTION_ROCK_CATCH_CPP
#define RECOVERED_EM20_ACTION_ROCK_CATCH_CPP

// Recovered from em00.cpp: em20_action_rock_catch at 0x1a0410, 900 bytes.
// Enemy 20 catches a thrown rock. Step 0 gives up when there is no target
// weapon. Step 1 plays the catch-ready motion (a different one when already
// holding a rock) and turns the neck. Step 2 waits for a flying rock (state 6)
// within 120 units horizontally and up to 300 above: the first frame it puts
// away its own weapon; after that it plays the catch motion, takes the rock as
// its own, sets which hand holds it, unlocks the target and plays the catch
// sound. With no flying rock it ends the action. Step 3 ends the action when
// the motion finishes.

#include "include/vu0.h"

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x002
    unsigned char _pad_3[0x8d];
    sceVu0FVECTOR mPos;             // +0x090
    unsigned char _pad_a0[0x2e4];
    void *mpOwner;                  // +0x384
    unsigned char _pad_388[0xd];
    signed char mHand;              // +0x395
    signed char mJoint;             // +0x396
    signed char mStatus;            // +0x397
    unsigned char _pad_398[0x150];
    unsigned long mFlag;            // +0x4e8
    unsigned char _pad_4f0[0x61];
    unsigned char mThrow_type;      // +0x551
    short mThrow_timer;             // +0x552
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void frame_add_set(int frame, unsigned int blend);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x17c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x2aa];
    signed char mCarry_flag;        // +0x4ca
    unsigned char _pad_4cb[0x51];
    classWEAPON *mpWeapon;          // +0x51c
    unsigned char _pad_520[0x230];
    short mNeck_adj_flag;           // +0x750
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char _pad_633[0x71];
    classWEAPON *mpWeapon_target;   // +0x6a4
};

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" int throw_param_set(classWEAPON *, int, void *);
extern "C" void status_set(classWEAPON *, int);
extern "C" void target_unlock(classEM_CONTROLLER *, int);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" float sqrtf(float);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

inline int rock_chk(classWEAPON *w)
{
    if (w != 0) {
        if (w->mType == 42) return 1;
    }
    return 0;
}

void em20_action_rock_catch(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    classWEAPON * pWep;
    int cont_flag;
    float yy;

    pWep = pCtrl->mpWeapon_target;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pWep == 0) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
            break;
        }
        pCtrl->mTask_rno1++;
    case 1:
        com_wep_ex_motion_set(pEm, 0, 0);
        if (pEm->mCarry_flag != 0 || rock_chk(pEm->mpWeapon)) {
            pEm->mpMotion->frame_add_set(5315, 64);
        } else {
            pEm->mpMotion->frame_add_set(2608, 64);
        }
        thread_mask(pCtrl, 0);
        motion_adj_neck_dir(pEm, -1);
        pEm->mNeck_adj_flag = 1;
        pCtrl->mTask_rno1++;
        pCtrl->mTask_rno2 = 0;
    case 2:
        cont_flag = 0;
        if (pWep && pWep->mStatus == 6) {
            cont_flag = 1;
            if (sqrtf((pWep->mPos[0] - pEm->mPos[0]) * (pWep->mPos[0] - pEm->mPos[0]) + (pWep->mPos[2] - pEm->mPos[2]) * (pWep->mPos[2] - pEm->mPos[2])) < 120.0f) {
                yy = pWep->mPos[1] - pEm->mPos[1];
                if (yy > 0.0f && yy < 300.0f) {
                    if (pCtrl->mTask_rno2 == 0 && pEm->mpWeapon) {
                        throw_param_set(pEm->mpWeapon, 3, 0);
                        pEm->mpWeapon->mThrow_type = 3;
                        pEm->mpWeapon->mThrow_timer = 300;
                        pCtrl->mTask_rno2++;
                    } else {
                        com_wep_ex_motion_set(pEm, 0, 0);
                        pEm->mpMotion->frame_add_set(1476, 64);
                        status_set(pWep, 2);
                        pWep->mpOwner = pEm;
                        pWep->mJoint = -1;
                        switch (pWep->mFlag & 3) {
                        case 1:
                        case 3:
                            pWep->mHand = 0;
                            break;
                        case 2:
                            pWep->mHand = 1;
                            break;
                        }
                        target_unlock(pCtrl, 2);
                        pCtrl->mTask_rno1++;
                        se_call(0x2b200900, pEm, pEm->mPos, 0, 0, 0);
                        break;
                    }
                }
            }
        }
        if (cont_flag == 0) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            pCtrl->mTask_rno1 = 10;
            Human_action_end(pEm, pCtrl);
        }
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            pCtrl->mTask_rno1 = 10;
            Human_action_end(pEm, pCtrl);
        }
        break;
    case 10:
        break;
    }
}

#endif
