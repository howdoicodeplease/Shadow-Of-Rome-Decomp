// Recovered from em_human_func.cpp: Human_action_wep_hand at 0x252f30, 212 bytes.
// ORs 1 into pEm+0x20, clears pEm+0x4c9, then state 0 calls func_1b9f40(pEm,31,pCtrl->mpB54[57],0) and func_22da80(pCtrl,0); state 1 calls func_1b9f00(pEm), and on success func_22da60(pCtrl,0), sets mAction_end_flag and calls func_250fd0(pEm,0,10,80) before advancing. Case 2 is an explicit empty exit.

#ifndef RECOVERED_HUMAN_ACTION_WEP_HAND_CPP
#define RECOVERED_HUMAN_ACTION_WEP_HAND_CPP

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x4c9 - 0x28];
    unsigned char m4c9;
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x698 - 0x632];
    unsigned char mAction_end_flag;
    char pad2[0xb54 - 0x699];
    void *mpB54;
};

extern "C" void func_1b9f40(classEMNPC_EX *, int, int, int);
extern "C" void func_22da80(classEM_CONTROLLER *, int);
extern "C" int func_1b9f00(classEMNPC_EX *);
extern "C" void func_22da60(classEM_CONTROLLER *, int);
extern "C" void func_250fd0(classEMNPC_EX *, int, int, int);

void Human_action_wep_hand(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
    pEm->m4c9 = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b9f40(pEm, 31, *(unsigned char *)((char *)pCtrl->mpB54 + 57), 0);
        func_22da80(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (func_1b9f00(pEm) != 0) {
            func_22da60(pCtrl, 0);
            pCtrl->mAction_end_flag = 1;
            func_250fd0(pEm, 0, 10, 80);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
}

#endif
