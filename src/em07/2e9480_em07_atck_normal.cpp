// Recovered from em07.cpp: em07_atck_normal at 0x2e9480, 420 bytes.
// Attack normal: state 0 ORs 0x80000000, func_1b9b10(0,0), frame 2611/64, masks m71d and advances; state 1 above frame 30 triggers when (work+0x39==0 and m71d bits 4-7) or work+0x39==2, masking m71d, playing frame 2612/64 and advancing; state 2 on motion end runs func_250fd0(10,10,0) and sets m698; tail runs func_1b9920 and horming.

#ifndef RECOVERED_EM07_ATCK_NORMAL_CPP
#define RECOVERED_EM07_ATCK_NORMAL_CPP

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
    char pad1[0x698 - 0x632];
    unsigned char m698;
    char pad2[0x69c - 0x699];
    unsigned int m69c;
    char pad3[0xb54 - 0x6a0];
    classWORK *mB54;
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x71d - 0x220];
    unsigned char m71d;
};
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void func_250fd0(classEMNPC_EX *, int, int, int);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em07_atck_normal(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    void *horming = (void *)pCtrl->m69c;
    int work39 = pCtrl->mB54->m39;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->m20 |= 0x80000000ULL;
        func_1b9b10(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2611, 64);
        pEm->m71d &= 0xcf;
        pCtrl->mTask_rno1++;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 30) {
            if ((work39 == 0 && (pEm->m71d & 0xf0) != 0) || work39 == 2) {
                pEm->m71d &= 0xcf;
                func_1b9b10(pEm, 0, 0);
                pEm->mpMotion->frame_add_set(2612, 64);
            }
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0) != 0) {
            func_250fd0(pEm, 10, 10, 0);
            pCtrl->m698 = 1;
        }
        break;
    }
    func_1b9920(pEm);
    if (horming != 0)
        em_com_attack_horming(pEm, horming, 64);
}

#endif
