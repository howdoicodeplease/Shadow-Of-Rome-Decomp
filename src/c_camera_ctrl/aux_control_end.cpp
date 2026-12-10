#ifndef RECOVERED_C_CAMERA_CTRL_AUX_CONTROL_END_CPP
#define RECOVERED_C_CAMERA_CTRL_AUX_CONTROL_END_CPP

#include "include/recovered_types.h"

// Recovered from c_camera_ctrl.cpp: aux_control_end at 0x269240, 48 bytes, linkage aux_control_end__16classCAMERA_CTRLFv, return int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 386) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classCAMERA_CTRL,
// resolved through its base-class chain.

int classCAMERA_CTRL::aux_control_end()
{
    if (((mStatus_flg & 4) != 0)) {
        mStatus_flg = ((unsigned int)(mStatus_flg) & 227);
        return 1;
    }
    else {
        return 0;
    }
}

#endif
