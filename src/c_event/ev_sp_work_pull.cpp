#ifndef RECOVERED_C_EVENT_EV_SP_WORK_PULL_CPP
#define RECOVERED_C_EVENT_EV_SP_WORK_PULL_CPP

#include "include/recovered_types.h"

extern void func_ev_work_pull(classEVENT*);

// Recovered from c_event.cpp: classEVENT::ev_sp_work_pull at 0x2aa7a0,
// 88 bytes.

int classEVENT::ev_sp_work_pull()
{
    func_ev_work_pull(this);
    if (mpCurrent_work != 0) {
        *(unsigned char*)((char*)mpCurrent_work + 0x6a6) = *mpProc;
        *(unsigned char*)((char*)mpCurrent_work + 0x18) = 1;
    }
    mpProc++;
    return 1;
}

#endif
