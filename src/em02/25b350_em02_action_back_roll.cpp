// Recovered from em02.cpp: em02_action_back_roll at 0x25b350, 204 bytes.
// Back roll: OR 2 into +0x20 and clear m4c9 at entry; state 0 plays frame 2576/64 and advances; state 1 calls func_253ba0 first, then func_23e230, and advances.

#ifndef RECOVERED_EM02_ACTION_BACK_ROLL_CPP
#define RECOVERED_EM02_ACTION_BACK_ROLL_CPP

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
};
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

void em02_action_back_roll(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    *(unsigned long long *)((char *)pEm + 0x20) |= 2;
    pEm->m4c9 = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mpMotion->frame_add_set(2576, 64);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_253ba0(pEm, pCtrl);
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
}

#endif
