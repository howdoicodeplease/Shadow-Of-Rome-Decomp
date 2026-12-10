#ifndef RECOVERED_C_LOCKON_MAN_PL_CHECK_MODEL_SET_CPP
#define RECOVERED_C_LOCKON_MAN_PL_CHECK_MODEL_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_lockon_man.cpp: classLOCKON_MAN::pl_check_model_set at
// 0x176750, 32 bytes. Stores the model record pointer for the given model id.

extern unsigned char g_lockon_model_table[];

void classLOCKON_MAN::pl_check_model_set(int model)
{
    *((unsigned int*)((char*)this + 0x408)) =
        (unsigned int)&g_lockon_model_table[model * 112];
}

#endif
