#ifndef RECOVERED_C_EM_CTRLCODE_PRESET_FUNC_ENTRY_CPP
#define RECOVERED_C_EM_CTRLCODE_PRESET_FUNC_ENTRY_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode.cpp: preset_func_entry at 0x2318a0, 8 bytes, linkage preset_func_entry__16classEM_CTRLCODEFPv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 16) ending in jr ra.
// Member names come from the DWARF record for classEM_CTRLCODE,
// resolved through its base-class chain.

void classEM_CTRLCODE::preset_func_entry(void* p0)
{
    mpPreset_func_prog_adr = p0;
}

#endif
