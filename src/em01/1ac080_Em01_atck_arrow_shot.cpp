// Recovered from em01.cpp: Em01_atck_arrow_shot at 0x1ac080, 284 bytes.
// Arrow shot: attack-possible guard with parts=1; sets m812=1; state 0 either (m6e8&3)!=3 runs Human_motion_set(10,10,80)/func_253ba0 and sets state 2, or initializes ctrl 19, thread_mask, advances and clears m632; state 1 runs attack_prepare and on attack ctrl completion func_23e230/func_253ba0 and state 2.

#ifndef RECOVERED_EM01_ATCK_ARROW_SHOT_CPP
#define RECOVERED_EM01_ATCK_ARROW_SHOT_CPP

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
    unsigned char m632;
    char pad1[0x812 - 0x633];
    unsigned char m812;
};
class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad1[0x6e8 - 0x220];
    unsigned int m6e8;
};
extern "C" int Human_wep_attack_possible_check(classEMNPC_EX *, classEM_CONTROLLER *, int);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void em_com_attack_ctrl_init(classEMNPC_EX *, int, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void em_com_attack_prepare(classEMNPC_EX *);
extern "C" int em_com_attack_ctrl(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

void Em01_atck_arrow_shot(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (Human_wep_attack_possible_check(pEm, pCtrl, 1) == 0)
        return;
    pCtrl->m812 = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if ((pEm->m6e8 & 3) != 3) {
            Human_motion_set(pEm, 10, 10, 80);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1 = 2;
            break;
        }
        em_com_attack_ctrl_init(pEm, 19, 0, 0);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
        pCtrl->m632 = 0;
    case 1:
        em_com_attack_prepare(pEm);
        if (em_com_attack_ctrl(pEm) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        break;
    }
}

#endif
