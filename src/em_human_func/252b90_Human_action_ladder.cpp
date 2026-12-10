// Recovered from em_human_func.cpp: Human_action_ladder at 0x252b90, 924 bytes.
// track0 is set before mTimer0, so the two get different registers

// Recovered from em_human_func.cpp: Human_action_ladder at 0x252b90, 924 bytes.
// A human climbing a ladder. Step 0 sets the climb motion (left or right
// foot from the controller), snaps to the ladder's position and direction
// and starts the climb. Step 1 waits for the motion to end and swaps the
// foot. Step 2 reads the stick direction: at the top or bottom (the action
// area check) it starts the getting-off motion, otherwise it steps up or
// down and goes back to step 1. Step 3 waits for the getting-off motion,
// then ends the action.

#ifndef RECOVERED_HUMAN_ACTION_LADDER_CPP
#define RECOVERED_HUMAN_ACTION_LADDER_CPP

#include "include/vu0.h"

class classACT_ATR;
class classCHARACTER;
struct ACT_ATR_PARAM;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void motion_set(unsigned int, int);
    char pad0[0x34 - 4];
    unsigned int mFlag;             // +0x34
};

struct LADDER {
    char pad0[0xc];
    short mDir;                     // +0xc
    char pad1[0x30 - 0xe];
    sceVu0FVECTOR mPos;             // +0x30
};

struct CTRL_INPUT {
    char pad0[0x39];
    unsigned char mUp;              // +0x39
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad1[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    char pad2[0xb2 - 0xa0];
    short mB2;                      // +0xb2
    char pad3[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    char pad4[0x270 - 0x220];
    short mTimer0;                  // +0x270
    char pad5[0x4c8 - 0x272];
    signed char mJump_flag;         // +0x4c8
    signed char mGuard_flag;        // +0x4c9
    char pad6[0x588 - 0x4ca];
    LADDER *mpLadder;               // +0x588
    char pad7[0x7d2 - 0x58c];
    signed char mLadder_end_flag;   // +0x7d2
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    char pad1[0x698 - 0x632];
    signed char mAction_end_flag;   // +0x698
    char pad2[0xb54 - 0x699];
    CTRL_INPUT *mpInput;            // +0xb54
};

extern classACT_ATR DAT_004e8080;

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" ACT_ATR_PARAM *act_atr_check(classACT_ATR *, float *, unsigned char, unsigned char, short, unsigned int);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

void Human_action_ladder(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    ACT_ATR_PARAM *act_atr_param;
    unsigned int ret_flag;
    unsigned int track0;
    int data;

    pEm->mGuard_flag = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 5);
        if (pCtrl->mpInput->mUp == 0) {
            track0 = 0;
            pEm->mTimer0 = 0;
        } else {
            track0 = 4;
            pEm->mTimer0 = 1;
        }
        pEm->mpMotion_spline->motion_set(track0 << 28 | 0xb6, 64);
        pEm->mpMotion_spline->mFlag |= 8;
        sceVu0CopyVector(pEm->mPos, pEm->mpLadder->mPos);
        pEm->mB2 = (short)((pEm->mpLadder->mDir + 2048) & 0xfff);
        move_sub_rotate_y(pEm->mpMotion_spline, 2048, 0);
        pEm->mJump_flag = 2;
        pEm->mLadder_end_flag = 0;
        pCtrl->mTask_rno1++;
    case 1:
        ret_flag = pEm->mpMotion_spline->end_check(0);
        if (ret_flag) {
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            pEm->mTimer0 ^= 1;
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pCtrl->mpInput->mUp) {
            data = 1;
        } else {
            data = -1;
        }
        if (data < 0 && act_atr_check(&DAT_004e8080, pEm->mPos, 2, 0, 0, 2)) {
            pEm->mpMotion_spline->motion_set(0x300000b6, 64);
            pEm->mpMotion_spline->mFlag |= 8;
            pCtrl->mTask_rno1++;
        } else if (data > 0 && act_atr_check(&DAT_004e8080, pEm->mPos, 2, 1, 0, 2)) {
            pEm->mpMotion_spline->motion_set(0x0fff00b6, 192);
            pEm->mpMotion_spline->mFlag |= 8;
            pCtrl->mTask_rno1++;
        } else if (data > 0) {
            if (pEm->mTimer0 == 0) {
                track0 = 1;
            } else {
                track0 = 2;
            }
            pEm->mpMotion_spline->motion_set(track0 << 28 | 0x0fff00b6, 192);
            pEm->mpMotion_spline->mFlag |= 8;
            pCtrl->mTask_rno1--;
        } else {
            if (pEm->mTimer0 == 0) {
                track0 = 2;
            } else {
                track0 = 1;
            }
            pEm->mpMotion_spline->motion_set(track0 << 28 | 0xb6, 64);
            pEm->mpMotion_spline->mFlag |= 8;
            pCtrl->mTask_rno1--;
        }
        break;
    case 3:
        ret_flag = pEm->mpMotion_spline->end_check(0);
        if (ret_flag) {
            pCtrl->mAction_end_flag = 1;
            Human_motion_set(pEm, 0, 10, 80);
            pCtrl->mTask_rno1++;
            pEm->mJump_flag = 0;
        }
        break;
    case 4:
        break;
    }
    pEm->mCondition |= 1;
}

#endif
