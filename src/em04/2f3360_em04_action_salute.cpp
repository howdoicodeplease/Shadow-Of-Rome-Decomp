// Recovered from em04.cpp: em04_action_salute at 0x2f3360, 212 bytes.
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
    char pad28[0x21c - 0x28];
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

void em04_action_salute(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mFlag |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->motion_adj_neck_dir(-1);
        pEm->m750 = 0;
        pEm->com_wep_ex_motion_set(4, 40);
        pEm->mpMotion->set(0xae9, 64);
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            Human_motion_set(pEm, 0, 10, 64);
            pCtrl->m698 = 1;
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
