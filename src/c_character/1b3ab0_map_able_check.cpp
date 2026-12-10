#include "include/recovered_types.h"

int classCHARACTER::map_able_check()
{
if ((mCondition & 0x00340000421DC020ULL) != 0) return -1; if ((mCondition2 & 0x14000004FEULL) != 0) return -1; return 0;
}

