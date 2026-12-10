#ifndef RECOVERED_C_EM_CONTROLLER_EQUIP_OM_OFS_SET_CPP
#define RECOVERED_C_EM_CONTROLLER_EQUIP_OM_OFS_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_em_controller.cpp: equip_om_ofs_set at 0x233b30, 28 bytes, linkage equip_om_ofs_set__18classEM_CONTROLLERFP7classOMfffsss, return void.
//
// Retail code: 6 store(s) through the object or
// a derived base (sw 1688; sw 1692; sw 1696; sh 1700; sh 1702; sh 1704) ending in jr ra.
// Member names come from the DWARF record for classEM_CONTROLLER,
// resolved through its base-class chain.

void classEM_CONTROLLER::equip_om_ofs_set(classOM* p0, float p1, float p2, float p3, short p4, short p5, short p6)
{
    p0->mJnt_offset_x = p1;
    p0->mJnt_offset_y = p2;
    p0->mJnt_offset_z = p3;
    p0->mJnt_rot_x = p4;
    p0->mJnt_rot_y = p5;
    p0->mJnt_rot_z = p6;
}

#endif
