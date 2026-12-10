// Recovered from c_emnpc_unit.cpp: unit_task_wait at 0x28ce50, 212 bytes.
// group1 clean C

#ifndef RECOVERED_UNIT_TASK_WAIT_CPP
#define RECOVERED_UNIT_TASK_WAIT_CPP

// Recovered from c_emnpc_unit.cpp: unit_task_wait at 0x28ce50, 212 bytes.
// Wait task: marks the unit busy; on entry (or when re-armed by +0x63d)
// resets the unit's two 0x82 shorts, then arms the wait end-term and the
// task destination, and each frame checks the end-term.

struct UNIT_TASK {
    unsigned char m0;
    unsigned char m1;
    unsigned char mDst_type;        // +0x02
    unsigned char _pad_3[5];
    int mDst0;                      // +0x08
    int mDst1;                      // +0x0c
    int mDst2;                      // +0x10
};

class classEMNPC_UNIT {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad28[0xca0 - 0x28];
    short mca0;
    short mca2;
    signed char mca4;
};

class classEM_CONTROLLER {
public:
    char pad0[0x630];
    unsigned char m630;
    char pad1[0x63d - 0x631];
    signed char m63d;
    char pad2[0xb54 - 0x63e];
    UNIT_TASK *mpTask;              // +0xb54
    void com_task_dst_set(int, int, int, int, int);
};

extern "C" int Emc_env_com_wait_end_term_set(classEM_CONTROLLER *);
extern "C" int Emc_env_com_wait_end_term_check(classEM_CONTROLLER *);

void unit_task_wait(classEMNPC_UNIT *pUnit, classEM_CONTROLLER *pCtrl)
{
    UNIT_TASK *pTask = pCtrl->mpTask;

    pUnit->mCondition |= 1;
    if (pCtrl->m63d != 0) {
        pUnit->mca0 = 0x82;
        pUnit->mca2 = 0x82;
        pUnit->mca4 &= ~1;
        pCtrl->m63d = 0;
    }
    switch (pCtrl->m630) {
    case 0:
        pUnit->mca0 = 0x82;
        pUnit->mca2 = 0x82;
        pUnit->mca4 &= ~1;
        Emc_env_com_wait_end_term_set(pCtrl);
        pCtrl->com_task_dst_set(pTask->mDst_type, pTask->mDst0, pTask->mDst1, pTask->mDst2, 0);
        pCtrl->m630 = 1;
    case 1:
        Emc_env_com_wait_end_term_check(pCtrl);
        break;
    }
}

#endif
