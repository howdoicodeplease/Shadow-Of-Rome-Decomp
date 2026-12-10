// Recovered from em_human_func.cpp: Human_action_quick_turn at 0x253a10, 396 bytes.
// small thread clean C

#ifndef RECOVERED_HUMAN_ACTION_QUICK_TURN_CPP
#define RECOVERED_HUMAN_ACTION_QUICK_TURN_CPP

// Human_action_quick_turn  0x253a10  (396 bytes)  from em_human_func.cpp
// Human enemy quick turn: picks the left or right quick turn motion (or a
// random one) from the move info, holds the controller thread until the
// motion ends, then releases it.

class classMOTION {
public:
    virtual void v0();
    virtual int end_check(int no);
};

class classMOTION_SPLINE : public classMOTION {
public:
    void frame_add_set(int frame, unsigned int blend);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x4c9 - 0x220];
    signed char mGuard_flag;        // +0x4c9
    unsigned char _pad_4ca[0x750 - 0x4ca];
    short m750;                     // +0x750
    void motion_adj_neck_dir(int dir);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

struct EM_MOVE_INFO {
    unsigned char _pad_0[0x39];
    unsigned char mQuick_turn_type; // +0x39
};

class classEM_CTRLCODE {
public:
    void thread_mask(int no);
    void thread_unmask(int no);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    unsigned char m698;             // +0x698
    unsigned char _pad_699[0xb54 - 0x699];
    EM_MOVE_INFO *mpInfo;           // +0xb54
};

extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

void Human_action_quick_turn(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mCondition |= 2;
    pEm->mGuard_flag = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->motion_adj_neck_dir(-1);
        switch (pCtrl->mpInfo->mQuick_turn_type) {
        case 0:
            Human_motion_set(pEm, 6, 10, 64);
            break;
        case 1:
            Human_motion_set(pEm, 7, 10, 64);
            break;
        default:
            Human_motion_set(pEm, (RAND_STEP() & 1) ? (unsigned char)7 : (unsigned char)6, 10, 64);
            break;
        }
        pCtrl->thread_mask(0);
        pEm->m750 = 1;
        pCtrl->mTask_rno1 = 1;
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pCtrl->thread_unmask(0);
            pCtrl->m698 = 1;
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->m750 = 2;
            pCtrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        break;
    }
}

#endif
