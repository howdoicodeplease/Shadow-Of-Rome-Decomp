// Recovered from em_human_func.cpp: Human_action_move_step at 0x253920, 236 bytes.
// Move step: OR 2 and m4c9=0; state 0 picks motion 17/16 from controller+0xb54->+0x39 and calls Human_motion_set(...,10,64) plus thread_mask; state 1 runs thread_unmask, m698=1 and func_23e230; no tail.

#ifndef RECOVERED_HUMAN_ACTION_MOVE_STEP_CPP
#define RECOVERED_HUMAN_ACTION_MOVE_STEP_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x4c9 - 0x220];
    unsigned char m4c9;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x698 - 0x632];
    unsigned char m698;
    char pad2[0xb54 - 0x699];
    unsigned int mB54;
};
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void thread_mask(void *, int);
extern "C" void thread_unmask(void *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

void Human_action_move_step(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    *(unsigned long long *)((char *)pEm + 0x20) |= 2;
    pEm->m4c9 = 0;
    switch (pCtrl->mTask_rno1) {
    case 0: {
        unsigned int sel = *(unsigned char *)((char *)pCtrl->mB54 + 0x39);
        Human_motion_set(pEm, (unsigned char)(sel ? 17 : 16), 10, 64);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    }
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            thread_unmask(pCtrl, 0);
            pCtrl->m698 = 1;
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
}

#endif
