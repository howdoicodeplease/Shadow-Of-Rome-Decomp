#ifndef RECOVERED_EMC_ENV_FUNC_EMC_ENV_TOTAL_DAMAGE_INIT_TIME_SET_CPP
#define RECOVERED_EMC_ENV_FUNC_EMC_ENV_TOTAL_DAMAGE_INIT_TIME_SET_CPP

#include "include/recovered_types.h"

// Recovered from emc_env_func.cpp: Emc_env_total_damage_init_time_set at 0x293130, 48 bytes, linkage Emc_env_total_damage_init_time_set__FP18classEM_CONTROLLERi, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sh 1834) ending in jr ra.
// Member names come from the DWARF record for classEM_CONTROLLER,
// resolved through its base-class chain.

void Emc_env_total_damage_init_time_set(classEM_CONTROLLER* p0, int p1)
{
    switch (p0->mCtrl_env_type) {
    case 0:
        break;
    case 1:
        *(unsigned short*)((char *)p0->mpCtrl_env_class + 1834) = p1;
        break;
    }
}

#endif
