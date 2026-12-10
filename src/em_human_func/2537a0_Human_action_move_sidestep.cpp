// Recovered from em_human_func.cpp: Human_action_move_sidestep at 0x2537a0, 384 bytes.
// group1 clean C

#ifndef RECOVERED_HUMAN_ACTION_MOVE_SIDESTEP_CPP
#define RECOVERED_HUMAN_ACTION_MOVE_SIDESTEP_CPP

// Recovered from em_human_func.cpp: Human_action_move_sidestep at 0x2537a0,
// 384 bytes.
// Side-step action. State 0 picks the step motion from the controller's
// side-step type (0 left = 18, 1 right = 19, 2 = away from where the
// target faces), masks the enemy thread and moves on; state 1 waits for
// the motion to end, unmasks the thread and flags the action as done.

class classEM_CTRLCODE;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    void frame_add_set(int frame, unsigned int blend);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;                   // +0x90
    float mPos_y;                   // +0x94
    float mPos_z;                   // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                     // +0xb2
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long long mFlag;       // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos_x;                   // +0x90
    float mPos_y;                   // +0x94
    float mPos_z;                   // +0x98
    unsigned char _pad_9c[0x21c - 0x9c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x4c9 - 0x220];
    signed char mGuard_flag;        // +0x4c9
};

struct SIDESTEP_INFO {
    unsigned char _pad_0[0x39];
    unsigned char mType;            // +0x39
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    signed char mAction_end_flag;   // +0x698
    unsigned char _pad_699[0x69c - 0x699];
    classCHARACTER *mpTarget;       // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    SIDESTEP_INFO *mpInfo;          // +0xb54
};

extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void thread_mask(classEM_CTRLCODE *, int);
extern "C" void thread_unmask(classEM_CTRLCODE *, int);
short Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);

void Human_action_move_sidestep(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pTgt;
    unsigned int motion;

    pEm->mFlag |= 2;
    pEm->mGuard_flag = 0;
    motion = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        switch (pCtrl->mpInfo->mType) {
        case 0:
            motion = 18;
            break;
        case 1:
            motion = 19;
            break;
        case 2:
            pTgt = pCtrl->mpTarget;
            motion = 19;
            if (pTgt != 0) {
                if (Dir_ck(pTgt->mDir, (Dir_get(pEm->mPos_x, pEm->mPos_z, pTgt->mPos_x, pTgt->mPos_z) + 0x800) & 0xfff, 8) <= 0) {
                    motion = 19;
                } else {
                    motion = 18;
                }
            }
            break;
        }
        Human_motion_set(pEm, motion, 10, 64);
        thread_mask((classEM_CTRLCODE *)pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            thread_unmask((classEM_CTRLCODE *)pCtrl, 0);
            pCtrl->mAction_end_flag = 1;
            pEm->mpMotion->frame_add_set(0, 0);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
}

#endif
