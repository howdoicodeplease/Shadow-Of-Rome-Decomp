// Recovered from em40.cpp: em40_atck_right_punch at 0x339290, 292 bytes.
// Right punch: OR 0x80000000, func_1b9b10(0,0), com_wep(0,0), frame 2612/64, neck 10, the DAT_004e7ce0 effect (0,60) with m750=0 in its delay slot and thread_mask; state 1 runs the motion pair; tail horming blend 32.

#ifndef RECOVERED_EM40_ATCK_RIGHT_PUNCH_CPP
#define RECOVERED_EM40_ATCK_RIGHT_PUNCH_CPP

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
    char pad1[0x69c - 0x632];
    unsigned int m69c;
};
extern char DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em40_atck_right_punch(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        func_1b9b10(pEm, 0, 0);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2612, 64);
        motion_adj_neck_dir(pEm, 10);
        pEm->m750 = 0;
        func_1d3e20(&DAT_004e7ce0, pEm, 0, 60);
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
    em_com_attack_horming(pEm, (void *)pCtrl->m69c, 32);
}

#endif
