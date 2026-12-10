#ifndef RECOVERED_C_EM_CONTROLLER_SENSOR_SUSPEND_CPP
#define RECOVERED_C_EM_CONTROLLER_SENSOR_SUSPEND_CPP

#include "include/recovered_types.h"

// Recovered from c_em_controller.cpp: sensor_suspend at 0x233ad0, 12 bytes, linkage sensor_suspend__18classEM_CONTROLLERFv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1689) ending in jr ra.
// Member names come from the DWARF record for classEM_CONTROLLER,
// resolved through its base-class chain.

void classEM_CONTROLLER::sensor_suspend()
{
    mSensor_status = 1;
}

#endif
