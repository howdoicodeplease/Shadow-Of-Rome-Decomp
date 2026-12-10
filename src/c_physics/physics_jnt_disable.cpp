#ifndef RECOVERED_C_PHYSICS_PHYSICS_JNT_DISABLE_CPP
#define RECOVERED_C_PHYSICS_PHYSICS_JNT_DISABLE_CPP

#include "include/recovered_types.h"

// Recovered from c_physics.cpp: physics_jnt_disable at 0x32c310, 40 bytes, linkage physics_jnt_disable__12classPHYSICSFUi, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 0; sw 124; sh 144; sh 146) ending in jr ra.
// Member names come from the DWARF record for classPHYSICS,
// resolved through its base-class chain.

void classPHYSICS::physics_jnt_disable(unsigned int p0)
{
    PHYSICS_JNT* pJnt = &mpJnt[p0];
    pJnt->active = 0;
    pJnt->hit_count = 0;
    pJnt->hit_status = 0;
    pJnt->hit_trg = 0;
}

#endif
