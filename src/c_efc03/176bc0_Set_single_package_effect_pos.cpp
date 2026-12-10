// Recovered from c_efc03.cpp: Set_single_package_effect_pos at 0x176bc0,
// Clean C: creates the effect, then copies Pos into it at +0x50 (sceVu0CopyVector).

#include "include/vu0.h"
extern "C" void* retail_Set_single_package_effect__FP12EFC_SET_DATAUi(void*, int);
typedef struct EFC_SET_DATA EFC_SET_DATA;
class classEFFECT;

classEFFECT* Set_single_package_effect_pos(EFC_SET_DATA* pData, unsigned int Attr, float* Pos)
{
    void* p = retail_Set_single_package_effect__FP12EFC_SET_DATAUi((void*)pData, (int)Attr);
    if (p == 0) return (classEFFECT*)0;
    sceVu0CopyVector((float*)((char*)p + 80), Pos);
    return (classEFFECT*)p;
}
