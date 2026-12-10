// Recovered from c_emnpc_unit.cpp: unit_task_action at 0x28c9b0, 228 bytes.
// group1 clean C

#ifndef RECOVERED_UNIT_TASK_ACTION_CPP
#define RECOVERED_UNIT_TASK_ACTION_CPP

// Recovered from c_emnpc_unit.cpp: unit_task_action at 0x28c9b0, 228 bytes.
// Action task: arms the action end-term with the unit's 60-frame timers,
// latches +0x698 once the unit's busy bit is set, and clears the task
// request when the action ends.

class classEMNPC_UNIT {
public:
    char pad0[0xca0];
    short mca0;
    short mca2;
    signed char mca4;
};

class classEM_CONTROLLER {
public:
    char pad0[0x630];
    unsigned char m630;
    char pad631[0x634 - 0x631];
    unsigned char m634;
    char pad1[0x63d - 0x635];
    signed char m63d;
    char pad2[0x698 - 0x63e];
    signed char m698;
    int action_end_term_check();
};

extern "C" int Emc_env_com_action_end_term_set(classEM_CONTROLLER *);

void unit_task_action(classEMNPC_UNIT *pUnit, classEM_CONTROLLER *pCtrl)
{
    if (pCtrl->m63d != 0) {
        if (pCtrl->m698 == 0) {
            pUnit->mca0 = 60;
            pUnit->mca2 = 60;
            pUnit->mca4 &= ~1;
        }
        pCtrl->m63d = 0;
    }
    switch (pCtrl->m630) {
    case 0:
        pCtrl->m698 = 0;
        Emc_env_com_action_end_term_set(pCtrl);
        pUnit->mca0 = 60;
        pUnit->mca2 = 60;
        pUnit->mca4 &= ~1;
        pCtrl->m630 = 1;
    case 1:
        if (pUnit->mca4 & 1) {
            pCtrl->m698 = 1;
        }
        if (pCtrl->action_end_term_check() != 0) {
            pCtrl->m634 = 0;
        }
        break;
    }
}

#endif
