// Recovered from em01.cpp: Em01_atck_morningstar_normal at 0x1ac8c0, 356 bytes.
// Morningstar: state 0 calls func_2485c0(5), the DAT_004e7ce0 effect (1,180), thread_mask and seeds m270 from controller+0xb54->+0x3c; state 1 runs func_2485b0 and, when m64f==1 and m270>0, ORs 0x20000 into m630, clears m71d bits 4-5, calls atck_disable_time_add(30) and decrements m270; then advances after func_2484f0.

#ifndef RECOVERED_EM01_ATCK_MORNINGSTAR_NORMAL_CPP
#define RECOVERED_EM01_ATCK_MORNINGSTAR_NORMAL_CPP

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
    char pad1[0x270 - 0x220];
    short m270;
    char pad2[0x4c9 - 0x272];
    unsigned char m4c9;
    char pad3[0x630 - 0x4ca];
    unsigned int m630;
    unsigned char m631;
    char pad4[0x64f - 0x635];
    signed char m64f;
    char pad5[0x71d - 0x650];
    unsigned char m71d;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    unsigned char m632;
    char pad1[0xb54 - 0x633];
    unsigned int mB54;
};
extern char DAT_004e7ce0 __attribute__((section(".data")));
extern "C" int func_250e30(classEMNPC_EX *, classEM_CONTROLLER *, int);
extern "C" void func_2485c0(classEMNPC_EX *, int, int, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void func_2485b0(classEMNPC_EX *);
extern "C" void func_1d3de0(void *, classEMNPC_EX *, int);
extern "C" int func_2484f0(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void Em01_atck_morningstar_normal(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (func_250e30(pEm, pCtrl, 0) == 0)
        return;
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_2485c0(pEm, 5, 0, 0);
        func_1d3e20(&DAT_004e7ce0, pEm, 1, 180);
        thread_mask(pCtrl, 0);
        pEm->m270 = *(unsigned int *)((char *)pCtrl->mB54 + 0x3c);
        pCtrl->mTask_rno1++;
        pCtrl->m632 = 0;
    case 1:
        func_2485b0(pEm);
        switch (pEm->m64f) {
        case 1:
            if (pEm->m270 > 0) {
                pEm->m630 |= 0x20000;
                pEm->m71d &= 0xcf;
                func_1d3de0(&DAT_004e7ce0, pEm, 30);
                pEm->m270 -= 1;
            }
            break;
        case 2:
            break;
        }
        if (func_2484f0(pEm) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
}

#endif
