// Recovered from em03.cpp: em03_atck_knife_normal at 0x34d8e0, 344 bytes.
// Knife normal: when m520 is zero runs func_250fd0(10,15,64) and func_253ba0 then returns; state 0 ORs 0x80000000, thread_mask, func_1b9b10(2,17), com_wep_ex_motion_set(1,0), frame 2620/64, masks m71d and advances; state 1 on motion end runs com_wep_motion_set/func_23e230/func_253ba0; tail runs func_1b9920 and horming.

#ifndef RECOVERED_EM03_ATCK_KNIFE_NORMAL_CPP
#define RECOVERED_EM03_ATCK_KNIFE_NORMAL_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    unsigned int m69c;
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
extern "C" void func_250fd0(classEMNPC_EX *, int, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void thread_mask(void *, int);
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em03_atck_knife_normal(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    unsigned int horming = pCtrl->m69c;
    if (pEm->m520 == 0) {
        func_250fd0(pEm, 10, 15, 64);
        func_253ba0(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->m20 |= 0x80000000ULL;
        thread_mask(pCtrl, 0);
        func_1b9b10(pEm, 2, 17);
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion->frame_add_set(2620, 64);
        pEm->m71d &= 0xcf;
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            com_wep_motion_set(pEm);
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
    func_1b9920(pEm);
    if (horming != 0)
        em_com_attack_horming(pEm, (void *)horming, 64);
}

#endif
