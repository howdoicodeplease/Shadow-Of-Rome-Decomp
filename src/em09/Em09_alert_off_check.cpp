#ifndef RECOVERED_EM09_EM09_ALERT_OFF_CHECK_CPP
#define RECOVERED_EM09_EM09_ALERT_OFF_CHECK_CPP

#include "include/recovered_types.h"

// Recovered from em09.cpp: Em09_alert_off_check at 0x300180, 48 bytes, linkage Em09_alert_off_check__FP13classEMNPC_EX, return int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 1887; sh 1986) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEMNPC_EX,
// resolved through its base-class chain.

int Em09_alert_off_check(classEMNPC_EX* p0)
{
    if ((*(unsigned char*)((char *)0x4E7CFF + 0) != 0)) {
        p0->mSuspicion_level = 0;
        p0->mSuspicion_timer = 0;
        return 1;
    }
    else {
        return 0;
    }
}

#endif
