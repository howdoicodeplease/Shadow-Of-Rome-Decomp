// Recovered from em02.cpp: em02_atck_kick_r at 0x259820, 296 bytes.
// Kick-R: OR 0x80000000, func_1b9b10(0,1), thread_mask, com_wep_motion_set and frame 2623/64; state 1 runs the motion pair; tail runs func_1b9920, the conditional horming call and motion+0x34 bit 3.

#ifndef RECOVERED_EM02_ATCK_KICK_R_CPP
#define RECOVERED_EM02_ATCK_KICK_R_CPP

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
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void com_wep_motion_set(void *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em02_atck_kick_r(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    unsigned int target = pCtrl->m69c;
    switch (pCtrl->mTask_rno1) {
    case 0:
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        func_1b9b10(pEm, 0, 1);
        thread_mask(pCtrl, 0);
        com_wep_motion_set(pEm);
        pEm->mpMotion->frame_add_set(2623, 64);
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
    *(unsigned int *)((char *)pEm->mpMotion + 0x34) |= 8;
}

#endif
