#ifndef RECOVERED_EMC_ENV_FUNC_EMC_ENV_VIEW_CAMERA_FLAG_SET_CPP
#define RECOVERED_EMC_ENV_FUNC_EMC_ENV_VIEW_CAMERA_FLAG_SET_CPP

#include "include/recovered_types.h"

// Recovered from emc_env_func.cpp: Emc_env_view_camera_flag_set at 0x2928b0, 48 bytes, linkage Emc_env_view_camera_flag_set__FP18classEM_CONTROLLERi, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1870) ending in jr ra.
// Member names come from the DWARF record for classEM_CONTROLLER,
// resolved through its base-class chain.

void Emc_env_view_camera_flag_set(classEM_CONTROLLER* p0, int p1)
{
    switch (p0->mCtrl_env_type) {
    case 0:
        break;
    case 1:
        *(unsigned char*)((char *)p0->mpCtrl_env_class + 1870) = p1;
        break;
    }
}

#endif
