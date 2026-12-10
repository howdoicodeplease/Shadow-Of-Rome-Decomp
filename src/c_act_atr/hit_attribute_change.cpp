#ifndef RECOVERED_C_ACT_ATR_HIT_ATTRIBUTE_CHANGE_CPP
#define RECOVERED_C_ACT_ATR_HIT_ATTRIBUTE_CHANGE_CPP

#include "include/recovered_types.h"

// Recovered from c_act_atr.cpp: hit_attribute_change at 0x1d7dd0, 40 bytes, linkage hit_attribute_change__12classACT_ATRFP13ACT_ATR_PARAMUcUc, return int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 0; sb 1) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classACT_ATR,
// resolved through its base-class chain.

int classACT_ATR::hit_attribute_change(ACT_ATR_PARAM* p0, unsigned char p1, unsigned char p2)
{
    if ((p0 != 0)) {
        int value = (((unsigned int)(p0->Act_id) << 8) | (unsigned int)(p0->Act_type));
        p0->Act_id = p1;
        p0->Act_type = p2;
        return value;
    }
    return -1;
}

#endif
