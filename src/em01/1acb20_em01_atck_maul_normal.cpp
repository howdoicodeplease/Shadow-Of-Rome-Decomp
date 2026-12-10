// Recovered from em01.cpp: em01_atck_maul_normal at 0x1acb20, 236 bytes.
// Cloned from em01_atck_great_sword_low (0x1abd90); body and constants identical, only the function name differs.

#ifndef RECOVERED_EM01_ATCK_MAUL_NORMAL_CPP
#define RECOVERED_EM01_ATCK_MAUL_NORMAL_CPP

// Recovered from em01.cpp: em01_atck_maul_normal at 0x1abd90, 236 bytes.
// Early func_250e30 guard, then state 0 calls func_2485c0(pEm,8,0,0), func_1d3e20(&DAT_004e7ce0,pEm,1,180) and func_22da80, advances and clears pCtrl+0x632 before falling through. State 1 calls func_2485b0, returns if func_2484f0 is zero, then func_23e230 and func_253ba0 before advancing. Case 2 is an explicit empty exit.

#ifndef RECOVERED_EM01_ATCK_GREAT_SWORD_LOW_CPP
#define RECOVERED_EM01_ATCK_GREAT_SWORD_LOW_CPP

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
extern "C" int func_2484f0(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em01_atck_maul_normal(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (func_250e30(pEm, pCtrl, 0) == 0)
        return;
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_2485c0(pEm, 8, 0, 0);
        func_1d3e20(&DAT_004e7ce0, pEm, 1, 180);
        func_22da80(pCtrl, 0);
        pCtrl->mTask_rno1++;
        pCtrl->m632 = 0;
    case 1:
        func_2485b0(pEm);
        if (func_2484f0(pEm) == 0)
            return;
        func_23e230(pEm->mpMotion, 0, 0);
        func_253ba0(pEm, pCtrl);
        pCtrl->mTask_rno1++;
        break;
    case 2:
        break;
    }
}

#endif

#endif
