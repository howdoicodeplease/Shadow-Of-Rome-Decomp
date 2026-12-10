#ifndef RECOVERED_EM20_ACTION_WEP_CHANGE_CPP
#define RECOVERED_EM20_ACTION_WEP_CHANGE_CPP

#include "include/recovered_types.h"

// Recovered from em00.cpp: em20_action_wep_change at 0x1a03e0, 44 bytes.

void Human_action_wep_change(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl);

void em20_action_wep_change(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl)
{
    Human_action_wep_change(pEm, pCtrl);
    *(unsigned char*)((char*)pEm + 0x7c7) = 1;
}

#endif
