// Recovered from em01.cpp: em01_atck_maul_low at 0x1abf80, 244 bytes.
// Identical body to em01_atck_halbert_low (0x1abe80) with the func_2485c0 part code changed from 7 to 9; the two retail functions differ by exactly that immediate.

#ifndef RECOVERED_EM01_ATCK_MAUL_LOW_CPP
#define RECOVERED_EM01_ATCK_MAUL_LOW_CPP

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

extern "C" int func_250e30(classEMNPC_EX *, classEM_CONTROLLER *, int);
extern "C" void func_2485c0(classEMNPC_EX *, int, int, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" void func_22da80(classEM_CONTROLLER *, int);
extern "C" void func_2485b0(classEMNPC_EX *);
extern "C" void func_1b6f40(classEMNPC_EX *);
extern "C" int func_2484f0(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em01_atck_maul_low(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (func_250e30(pEm, pCtrl, 0) == 0)
        return;
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_2485c0(pEm, 9, 0, 0);
        func_1d3e20(&DAT_004e7ce0, pEm, 0, 60);
        func_22da80(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        func_2485b0(pEm);
        if (func_2484f0(pEm) == 0)
            return;
        func_1b6f40(pEm);
        func_23e230(pEm->mpMotion, 0, 0);
        func_253ba0(pEm, pCtrl);
        pCtrl->mTask_rno1++;
        break;
    case 2:
        break;
    }
}

#endif
