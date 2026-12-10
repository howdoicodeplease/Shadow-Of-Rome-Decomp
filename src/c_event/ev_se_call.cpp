#ifndef RECOVERED_C_EVENT_EV_SE_CALL_CPP
#define RECOVERED_C_EVENT_EV_SE_CALL_CPP

#include "include/recovered_types.h"

// Handwritten: ev_se_call at 0x2a8570, 156 bytes, linkage
// ev_se_call__10classEVENTFv.
//
// The first two-byte value is read before the second pointer advance and used
// after the guarded block, so it must live in a local across the branch.

int classEVENT::ev_se_call()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    unsigned int start = (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 0) |
                          (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 1) << 8));
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 2);
    unsigned int req = (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 0) |
                        (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 1) << 8) |
                        (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 2) << 16) |
                        (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 3) << 24));
    if (((mStatus & 2050) == 0)) {
        mSe_req_no[mSe_req_cnt] = req;
        mSe_start_cnt[mSe_req_cnt++] = start;
    }
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 4);
    return 1;
}

#endif
