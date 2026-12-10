#ifndef RECOVERED_C_ANM_SPR_TEX_DATA_SET_CPP
#define RECOVERED_C_ANM_SPR_TEX_DATA_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_anm_spr.cpp: tex_data_set at 0x335950, 24 bytes, linkage tex_data_set__12classANM_SPRFP15classTEX_HANDLE, return int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 8) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classANM_SPR,
// resolved through its base-class chain.

int classANM_SPR::tex_data_set(classTEX_HANDLE* p0)
{
    if ((p0 != 0)) {
        mpAnm_tex_handle = p0;
        return 1;
    }
    return 0;
}

#endif
