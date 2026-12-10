// Recovered from npc01.cpp: npc01_atck_revenge_punch at 0x277e10, 244 bytes.
// Revenge punch: OR 0x80000000, func_1b9b10(0,1), com_wep(0,0) and frame 2610/64; state 1 plays Human_motion_set(10,10,0) and sets m698; tail runs func_1b9920 and em_com_attack_horming(m69c,64).

#ifndef RECOVERED_NPC01_ATCK_REVENGE_PUNCH_CPP
#define RECOVERED_NPC01_ATCK_REVENGE_PUNCH_CPP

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
    char pad1[0x698 - 0x632];
    unsigned char m698;
    char pad2[0x69c - 0x699];
    unsigned int m69c;
};
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void npc01_atck_revenge_punch(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        *(unsigned long long *)((char *)pNpc + 0x20) |= 0x80000000ULL;
        func_1b9b10(pNpc, 0, 1);
        com_wep_ex_motion_set(pNpc, 0, 0);
        pNpc->mpMotion->frame_add_set(2610, 64);
        pCtrl->mTask_rno1++;
    case 1:
        if (pNpc->mpMotion->v1(0) != 0) {
            Human_motion_set(pNpc, 10, 10, 0);
            pCtrl->m698 = 1;
            pCtrl->mTask_rno1++;
        }
        break;
    }
    func_1b9920(pNpc);
    em_com_attack_horming(pNpc, (void *)pCtrl->m69c, 64);
}

#endif
