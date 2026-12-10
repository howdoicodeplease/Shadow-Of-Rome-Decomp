// Recovered from npc01.cpp: npc01_action_deg90_turn at 0x278ed0, 404 bytes.
// big10 clean C

// Recovered from npc01.cpp: npc01_action_deg90_turn at 0x278ed0, 404 bytes.
// npc01 turns 90 degrees: the task parameter picks the left or right turn
// motion (anything else turns a random way), and the action ends when the
// motion ends.

#ifndef RECOVERED_NPC01_ACTION_DEG90_TURN_CPP
#define RECOVERED_NPC01_ACTION_DEG90_TURN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
struct EMC_TASK_PARAM {
    char pad0[0x39];
    unsigned char m39;              // +0x39
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x4c9 - 0x220];
    signed char mGuard_flag;        // +0x4c9
    char pad3[0x750 - 0x4ca];
    short mNeck_adj_flag;           // +0x750
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    char pad1[0xb54 - 0x632];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
};

extern unsigned int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);

void npc01_action_deg90_turn(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    pNpc->mCondition |= 2;
    pNpc->mGuard_flag = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        motion_adj_neck_dir(pNpc, -1);
        switch (pCtrl->mpCurrent_param->m39) {
        case 0:
            pNpc->mpMotion->set(2564, 64);
            break;
        case 1:
            pNpc->mpMotion->set(2562, 64);
            break;
        default:
            pNpc->mpMotion->set((RAND() & 1 ? 2 : 4) | 0xa00, 64);
            break;
        }
        thread_mask(pCtrl, 0);
        pNpc->mNeck_adj_flag = 1;
        pCtrl->mTask_rno1 = 1;
        break;
    case 1:
        if (pNpc->mpMotion->v1(0)) {
            Human_action_end(pNpc, pCtrl);
            frame_add_set(pNpc->mpMotion, 0, 0);
            pNpc->mNeck_adj_flag = 1;
            pCtrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        break;
    }
}

#endif
