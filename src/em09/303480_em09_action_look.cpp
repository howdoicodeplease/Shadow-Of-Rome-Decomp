// Recovered from em09.cpp: em09_action_look at 0x303480, 536 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_ACTION_LOOK_CPP
#define RECOVERED_EM09_ACTION_LOOK_CPP

// Recovered from em09.cpp: em09_action_look at 0x303480, 536 bytes.
// Looks in a direction: the task type picks motion 0xab5-0xab8, or for
// type 0 the motion is picked from where the task's target point lies
// (0xab4 ahead, 0xab5/0xab6 to the side, 0xab7/0xab8 behind). Without a
// target point the action ends at once. When the motion ends it returns to
// stance and ends the action.

#define ABS(x) ((x) < 0 ? -(x) : (x))

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char mType;                // +0x39
    unsigned char _pad_3a[2];
    int mTarget_no;                     // +0x3c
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
    unsigned char _pad_752[0x775 - 0x752];
    unsigned char mDoubt;               // +0x775
};

class classEM_CONTROLLER {
public:
    int target_pos_get(float *pos, int *pNo, int no);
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
int Dir_diff_get(int, int);

void em09_action_look(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    unsigned int motion;
    int diff;
    float pos[4];

    pEm->mCondition |= 1;
    pEm->mDoubt = 1;
    motion = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        switch (pCtrl->mpParam->mType) {
        case 0:
            if (pCtrl->target_pos_get(pos, 0, pCtrl->mpParam->mTarget_no) == 0) {
                pCtrl->mAction_end_flag = 1;
                pCtrl->mTask_rno1 = 2;
                return;
            }
            diff = Dir_diff_get(pEm->mDir, Dir_get(pEm->mPos_x, pEm->mPos_z, pos[0], pos[2]));
            if (ABS(diff) < 0x200) {
                motion = 0xb4;
            } else if (ABS(diff) < 0x600) {
                motion = (diff > 0) ? 0xb5 : 0xb6;
            } else {
                motion = (diff > 0) ? 0xb8 : 0xb7;
            }
            break;
        case 1:
            motion = 0xb5;
            break;
        case 2:
            motion = 0xb6;
            break;
        case 3:
            motion = 0xb7;
            break;
        case 4:
            motion = 0xb8;
            break;
        }
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 1;
        pEm->mpMotion->set(motion | 0xa00, 64);
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0xa00, 64);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
}

#endif
