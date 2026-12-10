#ifndef RECOVERED_C_MODEL_BASE_SET_MICRO_CODE_CPP
#define RECOVERED_C_MODEL_BASE_SET_MICRO_CODE_CPP

#include "include/recovered_types.h"

// Recovered from c_model_base.cpp: set_micro_code at 0x221330, 44 bytes, linkage set_micro_code__15classMODEL_BASEFP13MD_PARTS_WORKUi, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 0) ending in jr ra.
// Member names come from the DWARF record for classMODEL_BASE,
// resolved through its base-class chain.

void classMODEL_BASE::set_micro_code(MD_PARTS_WORK* p0, unsigned int p1)
{
    *(unsigned long*)((char *)p0->pTag_micro_wb[p1]) = *(unsigned long*)((char *)*(unsigned int*)((char *)(*(unsigned int*)&mVu_code_tbl + (p0->Vu_type << 2)) + 0) + 0);
}

#endif
