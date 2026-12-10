#include "include/recovered_types.h"

int classCHARACTER::aux_control_shift_check()
{
if ((mCondition & 0x40000000UL) != 0) return -1; if ((mCondition & 0x0200005FUL) != 0) return 1; return 0;
}

