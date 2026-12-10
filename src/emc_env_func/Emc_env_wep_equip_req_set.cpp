#ifndef RECOVERED_EMC_ENV_WEP_EQUIP_REQ_SET_CPP
#define RECOVERED_EMC_ENV_WEP_EQUIP_REQ_SET_CPP

#include "include/recovered_types.h"

// Recovered from emc_env_func.cpp: Emc_env_wep_equip_req_set at 0x291f70,
// 48 bytes. Stores the equip request when the controller is in the "weapon"
// environment.

int Emc_env_wep_equip_req_set(classEM_CONTROLLER* pCtrl, int req)
{
    if (*(signed char*)((char*)pCtrl + 0x63c) == 1)
        *(unsigned char*)(*(int*)((char*)pCtrl + 0x640) + 0x72f) = (unsigned char)req;
    return 0;
}

#endif
