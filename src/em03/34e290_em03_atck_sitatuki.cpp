// Recovered from em03.cpp: em03_atck_sitatuki at 0x34e290, 388 bytes.
// Sitatuki: OR 0x80000000, func_1b9b10(0,6), com_wep(0,0), frame 2622/64, m71d&=0xcf and thread_mask; state 1 clears m71d bits 4-5 on a nonzero high nibble and, when frame_no_get > 30, requests (frame<<16)|0x13f; state 2 runs the motion pair; tail func_1b9920 and horming.

#ifndef RECOVERED_EM03_ATCK_SITATUKI_CPP
#define RECOVERED_EM03_ATCK_SITATUKI_CPP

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
    char pad2[0x71d - 0x220];
    unsigned char m71d;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    unsigned int m69c;
};
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em03_atck_sitatuki(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        func_1b9b10(pEm, 0, 6);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2622, 64);
        pEm->m71d &= 0xcf;
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1 = 1;
    case 1:
        if ((pEm->m71d & 0xf0) != 0) {
            pEm->m71d &= 0xcf;
            pCtrl->mTask_rno1 = 2;
        }
        if (frame_no_get(pEm->mpMotion, 0) > 30) {
            pEm->mpMotion->frame_add_set(
                (int)((frame_no_get(pEm->mpMotion, 0) << 16) | 0x13f), 64);
            pCtrl->mTask_rno1 = 2;
        }
    case 2:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
    func_1b9920(pEm);
    em_com_attack_horming(pEm, (void *)pCtrl->m69c, 64);
}

#endif
