#include "include/recovered_types.h"

void classADJ_SCR_LINE::init_indirect(classADJ_SCR_MAN* pManager, float (*pPos0)[4],
                                      float (*pPos1)[4], void* pParent)
{
    int* p = (int*)this;
    p[0] = (int)pManager;
    p[2] = (int)pPos0;
    p[3] = (int)pPos1;
    *(unsigned char*)(p + 0x18) = 0;
    p[1] = (int)pParent;
    p[9] = 0;
    p[0x14] = 0;
    p[0x15] = 0;
    p[0x16] = 0;
    p[0x17] = 0;
}
