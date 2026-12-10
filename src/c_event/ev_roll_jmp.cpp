#include "include/recovered_types.h"

int classEVENT::ev_roll_jmp()
{
    mpProc = mpProc + 1;
    mStatus |= 0x10000;
    return 2;
}
