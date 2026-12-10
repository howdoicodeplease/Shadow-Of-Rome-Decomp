#ifndef RECOVERED_C_EMNPC_UNIT_TASK_MOTION_CPP
#define RECOVERED_C_EMNPC_UNIT_TASK_MOTION_CPP

// Recovered from c_emnpc_unit.cpp: unit_task_motion at 0x28c900, 172 bytes.
// When the controller flag +0x63d is set, resets the unit's two shorts to 0x82
// and clears bit 0 of the +0xca4 byte.  State 0 calls the motion end-term set
// (0x28e200), repeats the reset and advances to state 1, which calls the
// end-term check (0x28e1f0).

class classEM_CONTROLLER;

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
    char pad1[0x63d - 0x631];
    signed char m63d;
};

extern "C" int Emc_env_com_motion_end_term_set(classEM_CONTROLLER *);
extern "C" int Emc_env_com_motion_end_term_check(classEM_CONTROLLER *);

void unit_task_motion(classEMNPC_UNIT *pUnit, classEM_CONTROLLER *pCtrl)
{
    if (pCtrl->m63d != 0) {
        pUnit->mca0 = 0x82;
        pUnit->mca2 = 0x82;
        pUnit->mca4 &= ~1;
        pCtrl->m63d = 0;
    }
    switch (pCtrl->m630) {
    case 0:
        Emc_env_com_motion_end_term_set(pCtrl);
        pUnit->mca0 = 0x82;
        pUnit->mca2 = 0x82;
        pUnit->mca4 &= ~1;
        pCtrl->m630 = 1;
    case 1:
        Emc_env_com_motion_end_term_check(pCtrl);
        break;
    default:
        break;
    }
}

#endif
