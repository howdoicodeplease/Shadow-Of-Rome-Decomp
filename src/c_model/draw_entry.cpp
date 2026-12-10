#ifndef RECOVERED_C_MODEL_DRAW_ENTRY_CPP
#define RECOVERED_C_MODEL_DRAW_ENTRY_CPP

#include "include/recovered_types.h"

// Recovered from c_model.cpp: classMODEL::draw_entry at 0x1526f0, 52 bytes.

void classMODEL::draw_entry(QWORD* pTag_addr)
{
    draw_entry_main(pTag_addr);
    mAttribute &= 0xfffffd7f;
}

#endif
