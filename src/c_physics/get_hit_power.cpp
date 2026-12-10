#ifndef RECOVERED_C_PHYSICS_GET_HIT_POWER_CPP
#define RECOVERED_C_PHYSICS_GET_HIT_POWER_CPP

#include "include/recovered_types.h"

// Recovered from c_physics.cpp: get_hit_power at 0x32c2a0, 28 bytes, linkage get_hit_power__12classPHYSICSFUi, return float.
//
// Retail code: 0 store(s) through the object or
// a derived base () ending in jr ra.
// Member names come from the DWARF record for classPHYSICS,
// resolved through its base-class chain.

float classPHYSICS::get_hit_power(unsigned int p0)
{
    classRIGIDBODY* pRigid = &mpRigid[p0];
    return pRigid->mImpulse_max;
}

#endif
