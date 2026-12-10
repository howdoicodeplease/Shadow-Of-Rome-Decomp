#ifndef RECOVERED_C_MODEL_PARTS_DISP_RIGHT_HAND_CPP
#define RECOVERED_C_MODEL_PARTS_DISP_RIGHT_HAND_CPP

#include "include/recovered_types.h"

// Recovered from c_model.cpp: classMODEL::parts_disp_right_hand at 0x14deb0,
// 56 bytes. Stores the right-hand part number in bits 0..3 of the state word.

void classMODEL::parts_disp_right_hand(int no)
{
    *(unsigned int*)((char*)this + 0x128) &= 0xfffffff0;
    if (no >= 0 && no < 0x10)
        *(unsigned int*)((char*)this + 0x128) |= no;
}

#endif
