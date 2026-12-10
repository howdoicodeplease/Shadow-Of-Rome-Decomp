#ifndef RECOVERED_EM_HUMAN_FUNC_HUMAN_TALK_PL_CTRL_CPP
#define RECOVERED_EM_HUMAN_FUNC_HUMAN_TALK_PL_CTRL_CPP

#include "include/recovered_types.h"

// Recovered from em_human_func.cpp: Human_talk_pl_ctrl at 0x24fda0,
// 48 bytes. Ends the auxiliary control when the talk flag is clear.

extern "C" void Human_aux_control_end(classPLAYER* pPl, int mode);

unsigned int Human_talk_pl_ctrl(classPLAYER* pPl)
{
    if (*(signed char*)(*(char**)((char*)pPl + 0x584) + 0x755) == 0)
        Human_aux_control_end(pPl, 0);
    return 0;
}

#endif
