// Recovered from em01.cpp: em01_atck_sling at 0x1ac290, 212 bytes.
// Sling variant of Em01_atck_torch: no func_1d3e20/m632 store, func_2485c0(...,20,0,0), func_250e30(...,1).

#ifndef RECOVERED_EM01_ATCK_SLING_CPP
#define RECOVERED_EM01_ATCK_SLING_CPP

// Recovered from em01.cpp: em01_atck_sling at 0x1ac1a0, 236 bytes.
// Sibling of em01_atck_great_sword_low (0x1abd90): func_250e30(...,1), func_1d3e20(...,0,60) and state set to 2 after case 1.

#ifndef RECOVERED_EM01_ATCK_TORCH_CPP
#define RECOVERED_EM01_ATCK_TORCH_CPP

// Recovered from em01.cpp: em01_atck_sling at 0x1abd90, 236 bytes.
// Early func_250e30 guard, then state 0 calls func_2485c0(pEm,17,0,0), func_1d3e20(&DAT_004e7ce0,pEm,1,60) and func_22da80, advances and clears pCtrl+0x632 before falling through. State 1 calls func_2485b0, returns if func_2484f0 is zero, then func_23e230 and func_253ba0 before advancing. Case 2 is an explicit empty exit.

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


extern "C" int func_250e30(classEMNPC_EX *, classEM_CONTROLLER *, int);
extern "C" void func_2485c0(classEMNPC_EX *, int, int, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" void func_22da80(classEM_CONTROLLER *, int);
extern "C" void func_2485b0(classEMNPC_EX *);
extern "C" int func_2484f0(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em01_atck_sling(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (func_250e30(pEm, pCtrl, 1) == 0)
        return;
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_2485c0(pEm, 20, 0, 0);
        func_22da80(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        func_2485b0(pEm);
        if (func_2484f0(pEm) == 0)
            return;
        func_23e230(pEm->mpMotion, 0, 0);
        func_253ba0(pEm, pCtrl);
        pCtrl->mTask_rno1 = 2;
        break;
    case 2:
        break;
    }
}

#endif

#endif

#endif
