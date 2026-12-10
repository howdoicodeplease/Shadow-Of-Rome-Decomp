// Recovered from em01.cpp: em01_atck_fake at 0x1abcc0, 196 bytes.
// Attack fake: state 0 calls func_2485c0(36), the DAT_004e7ce0 effect and clears m632; state 1 runs com_wep_motion_set, func_23e230 and ctrl_resume, then sets state 2.

#ifndef RECOVERED_EM01_ATCK_FAKE_CPP
#define RECOVERED_EM01_ATCK_FAKE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    unsigned char m632;
};
extern char DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void func_2485c0(classEMNPC_EX *, int, int, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" int func_2484f0(classEMNPC_EX *);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void ctrl_resume(void *);

void em01_atck_fake(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_2485c0(pEm, 36, 0, 0);
        func_1d3e20(&DAT_004e7ce0, pEm, 0, 60);
        pCtrl->mTask_rno1++;
        pCtrl->m632 = 0;
    case 1:
        if (func_2484f0(pEm) != 0) {
            com_wep_motion_set(pEm);
            func_23e230(pEm->mpMotion, 0, 0);
            ctrl_resume(pCtrl);
            pCtrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        break;
    }
}

#endif
