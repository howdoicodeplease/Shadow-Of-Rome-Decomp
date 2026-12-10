// Recovered from em09.cpp: em09_action_shake_up at 0x302730, 1084 bytes.
// fable2 clean C

// Recovered from em09.cpp: em09_action_shake_up at 0x302730, 1084 bytes.
// Shakes a sleeping comrade awake: turn to the target, kneel and shake in
// rounds while the target is still down, then stand up and end the action.
// The target's own free work is told which wake-up stage it is in.

#ifndef RECOVERED_EM09_ACTION_SHAKE_UP_CPP
#define RECOVERED_EM09_ACTION_SHAKE_UP_CPP

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x3c];
    unsigned int mTime;                 // +0x3c
};

struct EM09_FREE {
    unsigned char m0;
    unsigned char mShake;               // +0x01
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int blend);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;          // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0x9a0 - 0xa0];
    signed char mEmnpc_free[96];        // +0x9a0
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                       // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                      // +0x270
    short mTimer1;                      // +0x272
    unsigned char _pad_274[0x775 - 0x274];
    signed char mHead_move_mask_flag;   // +0x775
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;           // +0x631
    unsigned char _pad_632[0x69c - 0x632];
    classEMNPC_CORE *mpTarget;          // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EMC_TASK_PARAM *mpParam;            // +0xb54
};

extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" int Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);

// Tell the target which stage of the shake it is in, while it is still down.
static inline void shake_stage_set(classEM_CONTROLLER *pCtrl, int stage)
{
    classEMNPC_CORE *pObj = pCtrl->mpTarget;
    EM09_FREE *pFree = (EM09_FREE *)pObj->mEmnpc_free;
    if (pObj->mCondition2 & 0x100000000UL) {
        pFree->mShake = stage;
    }
}

void em09_action_shake_up(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classEMNPC_CORE *pObj;
    EM09_FREE *pFree2;
    int tdir;

    pObj = pCtrl->mpTarget;
    pEm->mCondition |= 1;
    if (!pObj) {
        frame_add_set(pEm->mpMotion, 0, 0);
        Human_action_end(pEm, pCtrl);
    } else {
        pFree2 = (EM09_FREE *)pObj->mEmnpc_free;
        pEm->mHead_move_mask_flag = 1;
        switch (pCtrl->mTask_rno1) {
        case 0:
            com_wep_motion_set(pEm);
            pEm->mpMotion->set(0xfff0a7d, 192);
            pEm->mTimer0 = pCtrl->mpParam->mTime;
            thread_mask(pCtrl, 0);
            pCtrl->mTask_rno1 = 1;
        case 1:
            if (pEm->mpMotion->end_check(0)) {
                frame_add_set(pEm->mpMotion, 0, 0);
                pCtrl->mTask_rno1 = 2;
            }
            if (pObj) {
                tdir = Dir_get(pEm->mPos[0], pEm->mPos[2], pObj->mPos[0], pObj->mPos[2]);
                Dir_move(&pEm->mRot_y, tdir, 128);
            }
            shake_stage_set(pCtrl, 2);
            break;
        case 2:
            com_wep_motion_set(pEm);
            pEm->mpMotion->set(1483, 64);
            shake_stage_set(pCtrl, 1);
            pCtrl->mTask_rno1++;
            if (!(pObj->mCondition2 & 0x100000000UL)) {
                pEm->mpMotion->set(1490, 64);
                pCtrl->mTask_rno1 = 7;
            }
            break;
        case 3:
            if (pEm->mpMotion->end_check(0)) {
                pFree2->mShake = 2;
                frame_add_set(pEm->mpMotion, 0, 0);
                pEm->mTimer1 = 60;
                pCtrl->mTask_rno1++;
            }
            shake_stage_set(pCtrl, 2);
            if (!(pObj->mCondition2 & 0x100000000UL)) {
                pEm->mpMotion->set(1490, 64);
                pCtrl->mTask_rno1 = 7;
            }
            break;
        case 4:
            shake_stage_set(pCtrl, 2);
            if (--pEm->mTimer1 <= 0) {
                if (pEm->mTimer0 > 0 && --pEm->mTimer0 <= 0) {
                    pCtrl->mTask_rno1 = 5;
                    break;
                }
                pCtrl->mTask_rno1 = 2;
            }
            if (!(pObj->mCondition2 & 0x100000000UL)) {
                pEm->mpMotion->set(1490, 64);
                pCtrl->mTask_rno1 = 7;
            }
            break;
        case 5:
            pEm->mTimer0 = 60;
            shake_stage_set(pCtrl, 3);
            pCtrl->mTask_rno1++;
        case 6:
            if (--pEm->mTimer0 <= 0) {
                pEm->mpMotion->set(1490, 64);
                pCtrl->mTask_rno1 = 7;
            }
            break;
        case 7:
            if (pEm->mpMotion->end_check(0)) {
                frame_add_set(pEm->mpMotion, 0, 0);
                Human_action_end(pEm, pCtrl);
                pCtrl->mTask_rno1++;
            }
            break;
        }
    }
}

#endif
