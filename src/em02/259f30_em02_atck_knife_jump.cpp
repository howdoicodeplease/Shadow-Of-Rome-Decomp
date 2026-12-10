// Recovered from em02.cpp: em02_atck_knife_jump at 0x259f30, 188 bytes.
// Knife jump: m520 clear plays Human_motion_set(10,15,64); when bit 24 of +0x4e8 is clear it plays (10,10,64) and returns; otherwise it dispatches table 0x4592e0 and runs func_1b9920.

#ifndef RECOVERED_EM02_ATCK_KNIFE_JUMP_CPP
#define RECOVERED_EM02_ATCK_KNIFE_JUMP_CPP

class classEMNPC_EX {
public:
    char pad0[0x520];
    unsigned int m520;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
};
extern void (*DAT_004592e0[])(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void func_1b9920(classEMNPC_EX *);

void em02_atck_knife_jump(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    unsigned int w = pEm->m520;
    if (w == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        func_253ba0(pEm, pCtrl);
        return;
    }
    if (!(*(unsigned long long *)((char *)w + 0x4e8) & 0x1000000)) {
        Human_motion_set(pEm, 10, 10, 64);
        func_253ba0(pEm, pCtrl);
        return;
    }
    DAT_004592e0[pCtrl->mTask_rno1](pEm, pCtrl);
    func_1b9920(pEm);
}

#endif
