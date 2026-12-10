// Recovered from c_efc02.cpp: Set_mat_package_effect at 0x1908c0, 268 bytes.

// Recovered from c_efc02.cpp: Set_mat_package_effect at 0x1908c0, 268 bytes.
// Spawns one package effect for each entry of a null-terminated table, at
// the entry's offset (plus Ofs when given, with w forced to 1.0). Returns
// how many were created.

#ifndef RECOVERED_SET_MAT_PACKAGE_EFFECT_CPP
#define RECOVERED_SET_MAT_PACKAGE_EFFECT_CPP

#include "include/vu0.h"

class classEFFECT;
class classOBJ_MODEL;

struct EFC_SET_DATA {
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR mOfs;         // +0x10
};

classEFFECT *Set_single_obj_package_effect(EFC_SET_DATA *, classOBJ_MODEL *, float *,
                                           unsigned char, unsigned char, unsigned int);

unsigned int Set_mat_package_effect(EFC_SET_DATA **ppTbl, void *pMat, float *Ofs,
                                    unsigned char Calc_flag, unsigned int Attr)
{
    unsigned int ctr;
    unsigned int num;
    sceVu0FVECTOR pos;

    for (ctr = 0, num = 0; ppTbl[ctr] != 0; ctr++) {
        EFC_SET_DATA *pTbl = ppTbl[ctr];
        if (Ofs != 0) {
            Vu0AddVector(pos, pTbl->mOfs, Ofs);
            pos[3] = 1.0f;
        } else {
            Vu0CopyVectorMove(pos, pTbl->mOfs);
        }
        if (Set_single_obj_package_effect(pTbl, (classOBJ_MODEL *)pMat, pos, 0,
                                          Calc_flag, Attr)) {
            num++;
        }
    }
    return num;
}

#endif
