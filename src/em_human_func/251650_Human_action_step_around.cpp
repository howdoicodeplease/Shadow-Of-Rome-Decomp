// Recovered from em_human_func.cpp: Human_action_step_around at 0x251650, 204 bytes.
// sibling of walk_around (motions 19/18)

// Recovered from em_human_func.cpp: Human_action_step_around at 0x251650, 204 bytes.
// No target: unmask the thread and flag +0x698. Otherwise state 0 inits the
// step-around and picks motion 19 (+0xb68 > 0) or 18; state 1 moves.

#ifndef RECOVERED_HUMAN_ACTION_STEP_AROUND_CPP
#define RECOVERED_HUMAN_ACTION_STEP_AROUND_CPP

class classEMNPC_EX;
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x698 - 0x632];
    unsigned char m698;
    char pad2[0x69c - 0x699];
    void *mpTarget;
    char pad3[0xb68 - 0x6a0];
    short mb68;
};
extern "C" void thread_unmask(classEM_CONTROLLER *, int);
extern "C" void Human_action_step_around_init(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void Human_action_step_around_move(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

void Human_action_step_around(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pCtrl->mpTarget == 0) {
        thread_unmask(pCtrl, 0);
        pCtrl->m698 = 1;
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        Human_action_step_around_init(pEm, pCtrl);
        if (pCtrl->mb68 > 0) {
            Human_motion_set(pEm, 19, 10, 64);
        } else {
            Human_motion_set(pEm, 18, 10, 64);
        }
        pCtrl->mTask_rno1++;
        break;
    case 1:
        Human_action_step_around_move(pEm, pCtrl);
        break;
    }
}

#endif
