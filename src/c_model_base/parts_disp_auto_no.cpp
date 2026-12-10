#include "include/recovered_types.h"

void classMODEL_BASE::parts_disp_auto(int Parts_no)
{
    if (Parts_no < 0)
        return;
    unsigned int mask = ~(1 << (Parts_no & 0x1f));
    int idx = Parts_no >> 5;
    unsigned int* base = (unsigned int*)this;
    base[idx + 0x38] &= mask;
    base[idx + 0x3c] &= mask;
}
