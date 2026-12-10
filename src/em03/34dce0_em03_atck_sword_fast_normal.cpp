// Recovered from em03.cpp: em03_atck_sword_fast_normal at 0x34dce0, 660 bytes.
// Sword fast normal: m51c-zero guard runs func_250fd0(10,15,64)/func_253ba0 and returns; state 0 ORs 0x80000000, thread_mask, func_1b9b10(1,23), com_wep_motion_set, frame 2617/64, masks m71d and advances; state 1 above frame 25 either triggers (work39==0 with m71d bits or work39>=2) with func_1b9b10(1,24) and frame 1338/64 and advances, or sets state 3; state 2 above frame 24 triggers when work39==0 with m71d bits or work39>=3 with func_1b9b10(1,25) and frame 1339/64, then advances; state 3 on motion end runs com_wep_motion_set/func_23e230/func_253ba0; tail runs func_1b9920 and horming.

#ifndef RECOVERED_EM03_ATCK_SWORD_FAST_NORMAL_CPP
#define RECOVERED_EM03_ATCK_SWORD_FAST_NORMAL_CPP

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
    char pad1[0x69c - 0x632];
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
    char pad2[0x51c - 0x220];
    unsigned int m51c;
    char pad3[0x71d - 0x520];
    unsigned char m71d;
};
extern "C" void func_250fd0(classEMNPC_EX *, int, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void thread_mask(void *, int);
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em03_atck_sword_fast_normal(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    void *horming = (void *)pCtrl->m69c;
    int work39 = pCtrl->mB54->m39;
    if (pEm->m51c == 0) {
        func_250fd0(pEm, 10, 15, 64);
        func_253ba0(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->m20 |= 0x80000000ULL;
        thread_mask(pCtrl, 0);
        func_1b9b10(pEm, 1, 23);
        com_wep_motion_set(pEm);
        pEm->mpMotion->frame_add_set(2617, 64);
        pEm->m71d &= 0xcf;
        pCtrl->mTask_rno1++;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 25) {
            if ((work39 == 0 && (pEm->m71d & 0xf0) != 0) || work39 >= 2) {
                pEm->m71d &= 0xcf;
                func_1b9b10(pEm, 1, 24);
                pEm->mpMotion->frame_add_set(1338, 64);
                pCtrl->mTask_rno1++;
            } else
                pCtrl->mTask_rno1 = 3;
        }
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion, 0) > 24) {
            if ((work39 == 0 && (pEm->m71d & 0xf0) != 0) || work39 >= 3) {
                pEm->m71d &= 0xcf;
                func_1b9b10(pEm, 1, 25);
                pEm->mpMotion->frame_add_set(1339, 64);
            }
            pCtrl->mTask_rno1++;
        }
        break;
    case 3:
        if (pEm->mpMotion->v1(0) != 0) {
            com_wep_motion_set(pEm);
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
    func_1b9920(pEm);
    if (horming != 0)
        em_com_attack_horming(pEm, horming, 64);
}

#endif
