#include "include/recovered_types.h"
void classMODEL::parts_disp_left_hand(int no)
{
    mParts_disp_attr &= 0xffffff0f;
    if (no >= 0 && no < 0x10)
        mParts_disp_attr |= no << 4;
}
