#ifndef RECOVERED_C_EMNPC_CORE_EM_COM_ATTACK_CTRL_INIT_CPP
#define RECOVERED_C_EMNPC_CORE_EM_COM_ATTACK_CTRL_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::em_com_attack_ctrl_init
// at 0x2485c0, 48 bytes. Initialises the attack control and clears the
// control bits in the state byte.

void classEMNPC_CORE::em_com_attack_ctrl_init(int id, int type, int timer)
{
    com_attack_init(id, type, timer);
    *(unsigned char*)((char*)this + 0x71d) &= 0xcf;
}

#endif
