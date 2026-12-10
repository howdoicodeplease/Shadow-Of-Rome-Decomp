#ifndef RECOVERED_C_MODEL_BASE_PARTS_DISP_AUTO_CPP
#define RECOVERED_C_MODEL_BASE_PARTS_DISP_AUTO_CPP

#include "include/recovered_types.h"

// Recovered from c_model_base.cpp: classMODEL_BASE::parts_disp_auto at
// 0x221b00, 12 bytes. Clears the two 16-byte part-dispatch vectors.

void classMODEL_BASE::parts_disp_auto()
{
    *(__int128*)((char*)this + 0xe0) = 0;
    *(__int128*)((char*)this + 0xf0) = 0;
}

#endif
