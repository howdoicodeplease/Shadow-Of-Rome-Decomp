// Recovered from em05.cpp: em05_action_watch at 0x2f2ba0, 260 bytes.
// exact; em04_action_salute sibling, empty case 2

#ifndef RECOVERED_EM05_ACTION_WATCH_CPP
#define RECOVERED_EM05_ACTION_WATCH_CPP

// em05_action_watch (0x2f2ba0): em04_action_salute sibling with a loop count.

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
    char pad220[0x270 - 0x220];
    short m270;
    char pad272[0x750 - 0x272];
    unsigned short m750;
    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void motion_adj_neck_dir(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

class EM_ACTION_DATA {
public:
    char pad0[0x3c];
    int m3c;
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad632[0xb54 - 0x632];
    EM_ACTION_DATA *mpB54;
};

void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em05_action_watch(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mFlag |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->motion_adj_neck_dir(-1);
        pEm->m750 = 0;
        pEm->com_wep_ex_motion_set(1, 0);
        pEm->mpMotion->set(0xa2b, 64);
        pEm->m270 = pCtrl->mpB54->m3c;
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (pEm->mpMotion->end_check(0) && pEm->m270 > 0) {
            if (--pEm->m270 <= 0) {
                Human_action_end(pEm, pCtrl);
                pCtrl->mTask_rno1++;
            }
        }
        break;
    case 2:
        break;
    }
}

#endif
