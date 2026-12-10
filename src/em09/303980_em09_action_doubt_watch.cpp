// Recovered from em09.cpp: em09_action_doubt_watch at 0x303980, 376 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_ACTION_DOUBT_WATCH_CPP
#define RECOVERED_EM09_ACTION_DOUBT_WATCH_CPP

// Recovered from em09.cpp: em09_action_doubt_watch at 0x303980, 376 bytes.
// Looks around in doubt: plays look motion 0xab1 (0xabb when the task's
// type +0x39 is set) while turning toward the target, then 0xf00, and ends
// the action 16 frames into it.

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char mType;                // +0x39
};

class classWEAPON {
public:
    void status_set(int status);
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int blend);
    unsigned int frame_no_get(unsigned int no);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;                       // +0x90
    float mPos_y;                       // +0x94
    float mPos_z;                       // +0x98
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                  // +0x02
    unsigned char _pad_3[0x20 - 3];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos_x;                       // +0x90
    float mPos_y;                       // +0x94
    float mPos_z;                       // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                         // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    classWEAPON *mpWeapon;              // +0x51c
    unsigned char _pad_520[0x750 - 0x520];
    short m750;                         // +0x750
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;           // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    signed char mAction_end_flag;       // +0x698
    unsigned char _pad_699[3];
    classCHARACTER *mpTarget;           // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EMC_TASK_PARAM *mpParam;            // +0xb54
};

extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
short Dir_get(float, float, float, float);
short Dir_move(short *, short, short);

void em09_action_doubt_watch(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pTgt = pCtrl->mpTarget;
    short dir;

    pEm->mCondition |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 0;
        if (pCtrl->mpParam->mType == 0) {
            pEm->mpMotion->set(0xab1, 64);
        } else {
            pEm->mpMotion->set(0xabb, 64);
        }
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (pTgt != 0) {
            dir = Dir_get(pEm->mPos_x, pEm->mPos_z, pTgt->mPos_x, pTgt->mPos_z);
            Dir_move(&pEm->mDir, dir, 0x80);
        }
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0xf00, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pEm->mpMotion->frame_no_get(0) > 15) {
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
