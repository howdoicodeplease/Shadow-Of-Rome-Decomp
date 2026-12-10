// Recovered from em00.cpp: em00_atck_double_axe_handle at 0x19f680, 476 bytes.
// Double axe handle: state 0 rejects when both func_250f10 checks fail or m51c/m520 are set (shared short-circuit condition), else ORs 0x80000000, func_1b9b10(0,3), com_wep(0,0), frame 2669/64, func_1d3e20(1,120), thread_mask, advances and masks m71d with 0xcf, then falls into state 1: on motion end func_23e230/func_253ba0, and on frame 104 with m71d bits 4-5 spawns se_call_setid_com(0x2200090a,p+0x90); tail runs func_1b9920 and horming.

#ifndef RECOVERED_EM00_ATCK_DOUBLE_AXE_HANDLE_CPP
#define RECOVERED_EM00_ATCK_DOUBLE_AXE_HANDLE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    char pad0[0x20 - 3];
    unsigned long long m20;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x51c - 0x220];
    unsigned int m51c;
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
extern char DAT_004e7ce0 __attribute__((section(".data")));
extern "C" int func_250f10(classEMNPC_EX *, classEM_CONTROLLER *, int);
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em00_atck_double_axe_handle(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    unsigned char *p = (unsigned char *)pEm;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if ((func_250f10(pEm, pCtrl, 0) == 0
             && func_250f10(pEm, pCtrl, 1) == 0)
            || pEm->m51c != 0
            || pEm->m520 != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            return;
        }
        *(unsigned long long *)(p + 0x20) |= 0x80000000ULL;
        func_1b9b10(pEm, 0, 3);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2669, 64);
        func_1d3e20(&DAT_004e7ce0, pEm, 1, 120);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
        pEm->m71d &= 0xcf;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
        }
        if (frame_no_get(pEm->mpMotion, 0) == 104 && (pEm->m71d & 0x30) != 0)
            se_call_setid_com__FUiUiUcUcPfUiScUc(0x2200090a, (unsigned int)pEm,
                pEm->m1, pEm->m2, (float *)(p + 0x90), 0, 0, 0);
        break;
    default:
        goto done;
    }
done:
    func_1b9920(pEm);
    em_com_attack_horming(pEm, (void *)pCtrl->m69c, 64);
    return;
}

#endif
