#ifndef RECOVERED_C_EMNPC_CORE_HELMET_RELEASE_SET_CPP
#define RECOVERED_C_EMNPC_CORE_HELMET_RELEASE_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::helmet_release_set at
// 0x246e60, 48 bytes. Queues the helmet release on the attached record.

void classEMNPC_CORE::helmet_release_set()
{
    if (*((signed char*)this + 0x7d5) == 0) {
        unsigned char* p = *(unsigned char**)((char*)this + 0x544);
        if (p != 0) {
            *(unsigned char*)(p + 0x551) = 4;
            *(unsigned short*)(p + 0x552) = 0xb4;
        }
    }
}

#endif
