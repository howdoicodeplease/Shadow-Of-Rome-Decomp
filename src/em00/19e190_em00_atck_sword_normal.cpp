// Recovered from em00.cpp: em00_atck_sword_normal at 0x19e190, 364 bytes.
// Identical body to em20_atck_sword_straight (0x19daf0) with func_1b9b10's third argument changed from 18 to 10 and the state-0 frame from 2615 to 2611; the two retail functions differ by exactly those immediates.

#ifndef RECOVERED_EM00_ATCK_SWORD_NORMAL_CPP
#define RECOVERED_EM00_ATCK_SWORD_NORMAL_CPP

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
    char pad2[0x51c - 0x220];
    int m51c;
    char pad3[0x71d - 0x520];
    unsigned char m71d;
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    void *mpCharacter_target;
    char pad2[0xbae - 0x6a0];
    unsigned char mBae;
};

extern char DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void func_250fd0(classEMNPC_EX *, int, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" void func_22da80(classEM_CONTROLLER *, int);
extern "C" void func_1b6f40(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void func_248440(classEMNPC_EX *, void *, int);

void em00_atck_sword_normal(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->m51c == 0) {
        func_250fd0(pEm, 10, 15, 64);
        func_253ba0(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        func_1b9b10(pEm, 1, 10);
        com_wep_ex_motion_set(pEm, -1, 0);
        pEm->mpMotion->frame_add_set(2611, 64);
        func_1d3e20(&DAT_004e7ce0, pEm, 0, 60);
        pEm->m71d &= 0xcf;
        func_22da80(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_1b6f40(pEm);
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
    func_1b9920(pEm);
    func_248440(pEm, pCtrl->mpCharacter_target, 64);
    if ((pEm->m71d & 0x30) != 0)
        pCtrl->mBae = 1;
}

#endif
