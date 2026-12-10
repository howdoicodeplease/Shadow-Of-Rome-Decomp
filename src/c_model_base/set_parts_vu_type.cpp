#ifndef RECOVERED_C_MODEL_BASE_SET_PARTS_VU_TYPE_CPP
#define RECOVERED_C_MODEL_BASE_SET_PARTS_VU_TYPE_CPP

#include "include/recovered_types.h"

// Recovered from c_model_base.cpp: set_parts_vu_type at 0x221830, 28 bytes, linkage set_parts_vu_type__15classMODEL_BASEFUiUi, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 2) ending in jr ra.
// Member names come from the DWARF record for classMODEL_BASE,
// resolved through its base-class chain.

void classMODEL_BASE::set_parts_vu_type(unsigned int p0, unsigned int p1)
{
    mpParts[p0].Vu_type = p1;
}

#endif
