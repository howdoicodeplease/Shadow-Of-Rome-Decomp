#ifndef RECOVERED_C_EVENT_EV_CAP_MOT_SET_CPP
#define RECOVERED_C_EVENT_EV_CAP_MOT_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: classEVENT::ev_cap_mot_set at 0x2a9d90,
// 164 bytes.

int classEVENT::ev_cap_mot_set()
{
    mpProc++;
    mCurrent_id = *mpProc++;
    mpCurrent_work = ((classOBJ_MODEL**)((char*)this + 0x2c0))[mCurrent_id];
    if ((mStatus & 0x802) == 0) {
        if (mScript_version < 2) {
            unsigned short v = *(unsigned short*)((char*)mpCurrent_work + 6);
            v |= 2;
            *(unsigned short*)((char*)mpCurrent_work + 6) = v;
        }
        *(unsigned char*)((char*)mpCurrent_work + 0x18) = 0;
        *(unsigned char*)((char*)mpCurrent_work + 0x19) = *mpProc;
        *(unsigned char*)((char*)mpCurrent_work + 0x6a7) = 1;
    }
    mpProc++;
    return 1;
}

#endif
