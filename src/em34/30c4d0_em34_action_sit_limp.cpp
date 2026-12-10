// Recovered from em34.cpp: em34_action_sit_limp at 0x30c4d0, 180 bytes.
// families.py template port + hand fix

#ifndef RECOVERED_EM34_ACTION_SIT_LIMP_CPP
#define RECOVERED_EM34_ACTION_SIT_LIMP_CPP

// Sibling clone of em04_action_salute (0x2f3360) onto em34_action_sit_limp (0x30c4d0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from em04.cpp: em34_action_sit_limp at 0x2f3360, 212 bytes.
// exact

#ifndef RECOVERED_EM04_ACTION_SALUTE_CPP
#define RECOVERED_EM04_ACTION_SALUTE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long mFlag;
    char pad28[0x21c - 0x2a];
    classMOTION_SPLINE *mpMotion;
    char pad220[0x750 - 0x220];
    unsigned short m750;
    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void motion_adj_neck_dir(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad632[0x698 - 0x632];
    unsigned char m698;
};

void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

void em34_action_sit_limp(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mFlag |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->motion_adj_neck_dir(-1);
        pEm->m750 = 0;
        pEm->com_wep_ex_motion_set(4, 42);
        pEm->mpMotion->set(0xaec, 64);
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pCtrl->m698 = 1;
        }
        break;
    }
}

#endif

#endif
