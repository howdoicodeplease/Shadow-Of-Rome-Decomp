// Recovered from em02.cpp: em02_atck_punch_l at 0x259950, 320 bytes.
// Punch-L: if Human_hand_attack_possible_check(pEm,pCtrl,1) is zero it calls func_253ba0 and returns; otherwise OR 0x80000000, func_1b9b10(0,0), thread_mask, com_wep_motion_set and frame 2622/64; state 1 runs the motion pair; tail runs func_1b9920 and the horming call only when m69c is nonzero.

#ifndef RECOVERED_EM02_ATCK_PUNCH_L_CPP
#define RECOVERED_EM02_ATCK_PUNCH_L_CPP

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
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    unsigned int m69c;
};
extern "C" int func_250f10(classEMNPC_EX *, classEM_CONTROLLER *, int);
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void com_wep_motion_set(void *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em02_atck_punch_l(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    unsigned int target = pCtrl->m69c;
    if (func_250f10(pEm, pCtrl, 1) == 0) {
        func_253ba0(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        func_1b9b10(pEm, 0, 0);
        thread_mask(pCtrl, 0);
        com_wep_motion_set(pEm);
        pEm->mpMotion->frame_add_set(2622, 64);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
    func_1b9920(pEm);
    if (target != 0)
        em_com_attack_horming(pEm, (void *)target, 64);
}

#endif
