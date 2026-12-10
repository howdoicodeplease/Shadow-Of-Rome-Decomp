// Recovered from em00.cpp: em20_atck_stonepole_break at 0x19c4a0, 364 bytes.
// Stonepole break: OR 0x80000000, com_wep(-1,0), frame 0x10000aca/64, func_1b9b10(0,7) and thread_mask; state 1 plays frame 3897/64 when the frame is above 139; state 2 runs com_wep_motion_set/func_23e230/func_253ba0; tail runs func_1b9920, horming and m7c7=1.

#ifndef RECOVERED_EM20_ATCK_STONEPOLE_BREAK_CPP
#define RECOVERED_EM20_ATCK_STONEPOLE_BREAK_CPP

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
    char pad2[0x7c7 - 0x220];
    unsigned char m7c7;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    unsigned int m69c;
};
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_wep_motion_set(void *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em20_atck_stonepole_break(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        com_wep_ex_motion_set(pEm, -1, 0);
        pEm->mpMotion->frame_add_set(0x10000aca, 64);
        func_1b9b10(pEm, 0, 7);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 139) {
            pEm->mpMotion->frame_add_set(3897, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0) != 0) {
            com_wep_motion_set(pEm);
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
    func_1b9920(pEm);
    em_com_attack_horming(pEm, (void *)pCtrl->m69c, 64);
    pEm->m7c7 = 1;
}

#endif
