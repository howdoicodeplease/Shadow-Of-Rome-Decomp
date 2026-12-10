// Recovered from em00.cpp: em20_atck_jump_kick at 0x19e800, 292 bytes.
// Jump kick: state 0 ORs 0x80000000, calls func_1b9b10(0,4), com_wep(0,0), frame 2617/64, the DAT_004e7ce0 effect (1,120) and thread_mask; state 1 runs func_23e230/func_253ba0; tail runs func_1b9920, em_com_attack_horming(m69c,64) and sets motion+0x34 bit 3.

#ifndef RECOVERED_EM20_ATCK_JUMP_KICK_CPP
#define RECOVERED_EM20_ATCK_JUMP_KICK_CPP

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
extern char DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em20_atck_jump_kick(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        func_1b9b10(pEm, 0, 4);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2617, 64);
        func_1d3e20(&DAT_004e7ce0, pEm, 1, 120);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
    func_1b9920(pEm);
    em_com_attack_horming(pEm, (void *)pCtrl->m69c, 64);
    *(unsigned int *)((char *)pEm->mpMotion + 0x34) |= 8;
}

#endif
