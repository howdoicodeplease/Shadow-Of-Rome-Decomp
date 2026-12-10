#include "include/recovered_types.h"

int classCHARACTER::pause_able_check()
{
    if ((mCondition & 0x14000000000000UL) != 0)
        return -1;
    return -((mCondition2 & 0x1400000000UL) != 0);
}
