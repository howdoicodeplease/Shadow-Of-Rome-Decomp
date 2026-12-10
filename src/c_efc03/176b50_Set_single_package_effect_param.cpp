// Recovered from c_efc03.cpp: Set_single_package_effect_param at 0x176b50, 104 bytes.
// EE quadword copy through include/vu0.h

#ifndef RECOVERED_SET_SINGLE_PACKAGE_EFFECT_PARAM_CPP
#define RECOVERED_SET_SINGLE_PACKAGE_EFFECT_PARAM_CPP

#include "include/vu0.h"
struct EFC_SET_DATA;
struct EFC_SET_OPT_PARAM { sceVu0FVECTOR scale; short rot_x; short rot_y; };
class classEFFECT { public: char pad[72]; short rot_x; short rot_y; char pad2[80-76]; sceVu0FVECTOR scale; };
classEFFECT* Set_single_package_effect(EFC_SET_DATA* pData, unsigned int Attr);
classEFFECT* Set_single_package_effect_param(EFC_SET_DATA* pData, unsigned int Attr, EFC_SET_OPT_PARAM* pParam)
{
    classEFFECT* pEfc = Set_single_package_effect(pData, Attr);
    if (pEfc == 0) return 0;
    sceVu0CopyVector(pEfc->scale, pParam->scale);
    pEfc->rot_x += pParam->rot_x;
    pEfc->rot_y += pParam->rot_y;
    return pEfc;
}

#endif
