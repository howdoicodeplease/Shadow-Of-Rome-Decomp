// Recovered from em01.cpp: Em01_action_burn_start at 0x1ae810, 232 bytes.
// Burn start: frame 2726/64, motion_adj_neck_dir(pEm,-1), m750=1, state advance, m70f=1; case 1 advances after the motion check and ORs 1 into +0x20.

#ifndef RECOVERED_EM01_ACTION_BURN_START_CPP
#define RECOVERED_EM01_ACTION_BURN_START_CPP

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
    char pad2[0x750 - 0x220];
    short m750;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x70f - 0x632];
    unsigned char m70f;
};
extern "C" void func_1b6e60(void *, int, int);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(void *, void *);
void Em01_action_burn_start(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b6e60(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2726, 64);
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 1;
        pCtrl->mTask_rno1++;
        pCtrl->m70f = 1;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
}

#endif
