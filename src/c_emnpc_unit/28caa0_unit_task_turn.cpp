#ifndef RECOVERED_C_EMNPC_UNIT_TASK_TURN_CPP
#define RECOVERED_C_EMNPC_UNIT_TASK_TURN_CPP

// Recovered from c_emnpc_unit.cpp: unit_task_turn at 0x28caa0, 172 bytes.
// Clears the +0x63d controller flag, then state 0 arms the turn speed
// (0x28e7e0) and turn end-term (0x28e610) before advancing; state 1 runs the
// end-term check (0x28e340), resets the unit's two 0x82 shorts, clears bit 0
// of +0xca4 and moves to state 2.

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

extern "C" int Emc_env_com_turn_spd_set(classEM_CONTROLLER *);
extern "C" int Emc_env_com_turn_end_term_set(classEM_CONTROLLER *);
extern "C" int Emc_env_com_turn_end_term_check(classEM_CONTROLLER *);

void unit_task_turn(classEMNPC_UNIT *pUnit, classEM_CONTROLLER *pCtrl)
{
    if (pCtrl->m63d != 0)
        pCtrl->m63d = 0;
    switch (pCtrl->m630) {
    case 0:
        Emc_env_com_turn_spd_set(pCtrl);
        Emc_env_com_turn_end_term_set(pCtrl);
        pCtrl->m630 = 1;
    case 1:
        Emc_env_com_turn_end_term_check(pCtrl);
        pUnit->mca0 = 0x82;
        pUnit->mca2 = 0x82;
        pUnit->mca4 &= ~1;
        pCtrl->m630 = 2;
    case 2:
        break;
    default:
        break;
    }
}

#endif
