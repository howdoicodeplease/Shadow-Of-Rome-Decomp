// Recovered from em02.cpp: em02_atck_fake at 0x258d40, 252 bytes.
// Attack fake: OR 0x80000000, func_1b9b10(2,1), com_wep_motion_set, frame 2625/64 and m71d&=0xcf with thread_mask; state 1 runs func_23e230, ctrl_resume and thread_unmask then sets state 2.

#ifndef RECOVERED_EM02_ATCK_FAKE_CPP
#define RECOVERED_EM02_ATCK_FAKE_CPP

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
    char pad2[0x71d - 0x220];
    unsigned char m71d;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
};
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_motion_set(void *);
extern "C" void thread_mask(void *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void ctrl_resume(void *);
extern "C" void thread_unmask(void *, int);

void em02_atck_fake(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        func_1b9b10(pEm, 2, 1);
        com_wep_motion_set(pEm);
        pEm->mpMotion->frame_add_set(2625, 64);
        pEm->m71d &= 0xcf;
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            ctrl_resume(pCtrl);
            thread_unmask(pCtrl, 0);
            pCtrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        break;
    }
}

#endif
