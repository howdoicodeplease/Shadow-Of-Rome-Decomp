// Recovered from em01.cpp: em01_action_sit_wait at 0x1af330, 228 bytes.
// em01_action_sit_wait matched (group2)

#ifndef RECOVERED_EM01_ACTION_SIT_WAIT_CPP
#define RECOVERED_EM01_ACTION_SIT_WAIT_CPP

// em01_action_sit_wait at 0x1af330 (em01.cpp).

class classCHARACTER;
class classEMNPC_CORE;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void motion_set(int no, int blend);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mStatus;          // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion;  // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    unsigned char m4cd;             // +0x4cd
    unsigned char _pad_4ce[0x730 - 0x4ce];
    signed char m730;               // +0x730
    unsigned char _pad_731[0x750 - 0x731];
    short m750;                     // +0x750
    unsigned char _pad_752[0x775 - 0x752];
    unsigned char m775;             // +0x775
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x70f - 0x632];
    unsigned char m70f;             // +0x70f
};

extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void motion_adj_neck_dir(classEMNPC_CORE *, int);

void em01_action_sit_wait(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    int blend;

    pEm->m775 = 1;
    pEm->m4cd = 1;
    pEm->m730 |= 6;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (motion_no_get(pEm->mpMotion, 0) == 244) {
            blend = 15;
        } else {
            blend = 0;
        }
        com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 32);
        pEm->mpMotion->motion_set((blend << 8) | 0xf3, 0);
        motion_adj_neck_dir((classEMNPC_CORE *)pEm, -1);
        pEm->m750 = 1;
        pCtrl->mTask_rno1++;
        pCtrl->m70f = 1;
        break;
    case 1:
        break;
    }
    pEm->mStatus |= 1;
}

#endif
