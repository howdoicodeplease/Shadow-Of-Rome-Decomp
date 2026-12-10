// Recovered from em02.cpp: em02_action_jump_down at 0x25b140, 516 bytes.
// big10 clean C

// Recovered from em02.cpp: em02_action_jump_down at 0x25b140, 516 bytes.
// em02 jumps down from a ledge: with its controller suspended it crouches,
// takes off (jump state 1, forward speed 7, upward speed 12.83 falling by
// 1.5 a frame) and on landing plays the landing motion, then ends the action
// and resumes control.

#ifndef RECOVERED_EM02_ACTION_JUMP_DOWN_CPP
#define RECOVERED_EM02_ACTION_JUMP_DOWN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);

    unsigned char _pad_4[48];
    unsigned int mAttr;             // +0x34
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x244 - 0x220];
    float mSpd_y;                   // +0x244
    float mSpd_z;                   // +0x248
    char pad3[0x4c8 - 0x24c];
    signed char mJump_flag;         // +0x4c8
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
};

extern "C" void thread_all_suspend(classEM_CONTROLLER *);
extern "C" void sensor_suspend(classEM_CONTROLLER *);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void Pos_set(classEMNPC_EX *, float, float, float);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void ctrl_resume(classEM_CONTROLLER *);

void em02_action_jump_down(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mCondition |= 2;
    switch (pCtrl->mTask_rno1) {
    case 0:
        thread_all_suspend(pCtrl);
        sensor_suspend(pCtrl);
        com_wep_motion_set(pEm);
        pEm->mpMotion->set(2592, 64);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0)) {
            com_wep_motion_set(pEm);
            pEm->mpMotion->set(2593, 64);
            pEm->mJump_flag = 1;
            pEm->mSpd_z = 7.0f;
            pEm->mSpd_y = 12.833333f;
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        pEm->mSpd_y -= 1.5f;
        Pos_set(pEm, 0.0f, pEm->mSpd_y, pEm->mSpd_z);
        if (pEm->mpMotion->v1(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
        }
        if (pEm->mJump_flag) {
            pEm->mpMotion->mAttr |= 8;
        } else {
            com_wep_motion_set(pEm);
            pEm->mpMotion->set(290, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 3:
        if (pEm->mpMotion->v1(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
            ctrl_resume(pCtrl);
        }
        break;
    }
}

#endif
