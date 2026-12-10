// Recovered from em01.cpp: Em01_action_nuance at 0x1ae1b0, 280 bytes.
// Nuance: state 0 plays frame 0xaca with bit 28 set when the controller selection byte is zero, masks the thread, applies neck -1 and sets m750; state 1 advances before func_253ba0; tail ORs 1 and calls em_com_attack_horming(pEm, m69c, 64).

#ifndef RECOVERED_EM01_ACTION_NUANCE_CPP
#define RECOVERED_EM01_ACTION_NUANCE_CPP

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
    char pad2[0xb54 - 0x6a0];
    unsigned int mB54;
};
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void Em01_action_nuance(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set(pEm, 4, 0);
        {
            unsigned int sel = *(unsigned char *)((char *)pCtrl->mB54 + 0x39);
            pEm->mpMotion->frame_add_set(0xaca | ((unsigned int)!(sel > 0) << 28), 64);
        }
        thread_mask(pCtrl, 0);
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 1;
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
    em_com_attack_horming(pEm, (void *)pCtrl->m69c, 64);
}

#endif
