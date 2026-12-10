// Recovered from em02.cpp: em02_atck_knife_thrust at 0x259ff0, 344 bytes.
// Knife thrust: with pEm+0x520 clear it plays Human_motion_set(10,15,64) and returns; otherwise state 0 ORs 0x80000000, calls func_1b9b10(2,14), thread_mask, com_wep_motion_set, frame 2617/64 and clears m71d bits 4-5; state 1 runs func_23e230/func_253ba0; tail runs func_1b9920 and em_com_attack_horming only when m69c is nonzero.

#ifndef RECOVERED_EM02_ATCK_KNIFE_THRUST_CPP
#define RECOVERED_EM02_ATCK_KNIFE_THRUST_CPP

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
    char pad2[0x520 - 0x220];
    unsigned int m520;
    char pad3[0x71d - 0x524];
    unsigned char m71d;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    unsigned int m69c;
};
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void com_wep_motion_set(void *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em02_atck_knife_thrust(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    unsigned int target = pCtrl->m69c;
    if (pEm->m520 == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        func_253ba0(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        func_1b9b10(pEm, 2, 14);
        thread_mask(pCtrl, 0);
        com_wep_motion_set(pEm);
        pEm->mpMotion->frame_add_set(2617, 64);
        pEm->m71d &= 0xcf;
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
