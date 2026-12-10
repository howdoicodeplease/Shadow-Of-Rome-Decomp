// Recovered from em03.cpp: em03_atck_breakdance at 0x34da40, 324 bytes.

#ifndef RECOVERED_EM03_ATCK_BREAKDANCE_CPP
#define RECOVERED_EM03_ATCK_BREAKDANCE_CPP

// Sibling clone of em20_atck_hammer_lower (0x19d370) onto em03_atck_breakdance (0x34da40) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from em00.cpp: em03_atck_breakdance at 0x19d370, 332 bytes.
// Identical body to em20_atck_hammer_shaft (0x19d220) with func_1b9b10's third argument 15->7, frame 2615->2626 and frame_add_set's angle 120->180; the two retail functions differ by exactly those immediates.

#ifndef RECOVERED_EM20_ATCK_HAMMER_LOWER_CPP
#define RECOVERED_EM20_ATCK_HAMMER_LOWER_CPP

// em03_atck_breakdance at 0x34da40, 324 bytes (family port of em20_atck_hammer_lower, body from retail).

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
extern "C" void frame_add_set(void *, classEMNPC_EX *, int, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *, int);
extern "C" void func_1b6f40(classEMNPC_EX *);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void func_248440(classEMNPC_EX *, void *, int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(classEMNPC_EX *, int, int);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(classMOTION_SPLINE *, int, unsigned int);
extern "C" void ctrl_resume__18classEM_CONTROLLERFv(classEM_CONTROLLER *);
extern "C" void se_call(unsigned int, void *, void *, unsigned int, signed char, unsigned char);

void em03_atck_breakdance(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->m51c == 0) {
        func_250fd0(pEm, 10, 15, 64);
        func_253ba0(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->m20 |= 0x80000000ULL;
        com_attack_param_init(pEm, 0, 7);
        com_wep_ex_motion_set__14classCHARACTERFii(pEm, 4, 97);
        pEm->mpMotion->frame_add_set(2626, 64);
        pEm->m71d &= 0xcf;
        se_call(0x903090c, pEm, (char *)pEm + 0x90, 0, 0, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            frame_add_set__18classMOTION_SPLINEFiUi(pEm->mpMotion, 0, 0);
            ctrl_resume__18classEM_CONTROLLERFv(pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
    com_attack_param_set(pEm);
}

#endif

#endif
