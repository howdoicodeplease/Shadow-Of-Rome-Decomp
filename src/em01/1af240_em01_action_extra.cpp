// Recovered from em01.cpp: em01_action_extra at 0x1af240, 240 bytes.
// em01_action_extra matched (group2)

#ifndef RECOVERED_EM01_ACTION_EXTRA_CPP
#define RECOVERED_EM01_ACTION_EXTRA_CPP

// em01_action_extra at 0x1af240 (em01.cpp).

class classCHARACTER;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mStatus;          // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion;  // +0x21c
    unsigned char _pad_220[0x775 - 0x220];
    unsigned char m775;             // +0x775
};

struct EM_ACTION_DATA {
    unsigned char _pad_0[0x39];
    unsigned char mMotion;          // +0x39
    unsigned char _pad_3a[2];
    int mEnd_check;                 // +0x3c
    int mMotion_hi;                 // +0x40
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x70f - 0x632];
    unsigned char m70f;             // +0x70f
    unsigned char _pad_710[0xb54 - 0x710];
    EM_ACTION_DATA * mpAction;      // +0xb54
};

extern int DAT_00436760[];

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em01_action_extra(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    pEm->m775 = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 32);
        pEm->mpMotion->motion_set((pCtrl->mpAction->mMotion_hi << 8) | DAT_00436760[pCtrl->mpAction->mMotion], 16);
        pCtrl->mTask_rno1++;
        pCtrl->m70f = 1;
    case 1:
        if (pCtrl->mpAction->mEnd_check && pEm->mpMotion->motion_end_check(0)) {
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    pEm->mStatus |= 1;
}

#endif
