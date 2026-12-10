// Recovered from em01.cpp: Em01_atck_gladius_normal at 0x1ad460, 480 bytes.
// Gladius normal: attack-possible guard; on failure calls func_253ba0 and returns. mTask 0 runs ctrl_init(2,0,0), func_1d3e20(0,60), thread_mask, advances and clears m632, then falls into state 1: attack_prepare, then on m64f==1 a switch over work+0x39 (case 0 checks m71d bits 4-7, case 2 checks frame > 42) ORs 0x20000, masks m71d with 0xcf and calls atck_disable_time_add(30); when em_com_attack_ctrl reports done it runs func_23e230/func_253ba0 and advances.

#ifndef RECOVERED_EM01_ATCK_GLADIUS_NORMAL_CPP
#define RECOVERED_EM01_ATCK_GLADIUS_NORMAL_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classWORK {
public:
    char pad0[0x39];
    unsigned char m39;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    unsigned char m632;
    char pad1[0x69c - 0x633];
    unsigned int m69c;
    char pad2[0xb54 - 0x6a0];
    classWORK *mB54;
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x630 - 0x220];
    unsigned int m630;
    char pad3[0x64f - 0x634];
    signed char m64f;
    char pad4[0x71d - 0x650];
    unsigned char m71d;
};
extern char DAT_004e7ce0 __attribute__((section(".data")));
extern "C" int Human_wep_attack_possible_check(classEMNPC_EX *, classEM_CONTROLLER *, int);
extern "C" void em_com_attack_ctrl_init(classEMNPC_EX *, int, int, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void em_com_attack_prepare(classEMNPC_EX *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int atck_disable_time_add(void *, classEMNPC_EX *, int);
extern "C" int em_com_attack_ctrl(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void Em01_atck_gladius_normal(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    int s0 = pCtrl->mB54->m39;
    if (Human_wep_attack_possible_check(pEm, pCtrl, 0) == 0) {
        func_253ba0(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        em_com_attack_ctrl_init(pEm, 2, 0, 0);
        func_1d3e20(&DAT_004e7ce0, pEm, 0, 60);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
        pCtrl->m632 = 0;
    case 1:
        em_com_attack_prepare(pEm);
        switch (pEm->m64f) {
        case 0:
            break;
        case 1:
            switch (s0) {
            case 0:
                if ((pEm->m71d & 0xf0) != 0) {
                    pEm->m630 |= 0x20000;
                    pEm->m71d &= 0xcf;
                    atck_disable_time_add(&DAT_004e7ce0, pEm, 30);
                }
                break;
            case 2:
                if (frame_no_get(pEm->mpMotion, 0) > 42) {
                    pEm->m630 |= 0x20000;
                    pEm->m71d &= 0xcf;
                    atck_disable_time_add(&DAT_004e7ce0, pEm, 30);
                }
                break;
            }
            break;
        case 2:
            break;
        }
        if (em_com_attack_ctrl(pEm) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
    default:
        goto done;
    }
done:;
}

#endif
