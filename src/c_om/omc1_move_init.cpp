#include "include/recovered_types.h"

void omc1_move_init(classOM* pOm)
{
    int* pDst = (int*)((char*)pOm + 0x780);
    *(unsigned char*)((char*)pOm + 0x14) = 1;
    *(unsigned char*)((char*)pOm + 0x15) = 1;
    *(unsigned char*)((char*)pOm + 0x16) = 0;
    *(unsigned char*)((char*)pOm + 0x17) = 0;
    *(unsigned short*)((char*)pOm + 0x270) = 0;
    *(short*)((char*)pOm + 0xb0) = -0x400;
    if (*(int*)((char*)pOm + 0x76c) != 0)
        *pDst = *(int*)((char*)pOm + 0x76c);
}
