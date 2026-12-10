// Recovered from c_efc02.cpp: Set_obj_package_effect at 0x1909d0, 180 bytes.
// small thread clean C: chained ctr = num = 0

#ifndef RECOVERED_SET_OBJ_PACKAGE_EFFECT_CPP
#define RECOVERED_SET_OBJ_PACKAGE_EFFECT_CPP

// Set_obj_package_effect  0x1909d0  (180 bytes)  from c_efc02.cpp
// Sets every effect of a null-terminated table on pObj; returns how many
// were set.
// `ctr = num = 0` keeps retail's unfolded `sll v0,zero,2` index.

class classEFFECT;
class classOBJ_MODEL;
struct EFC_SET_DATA;

classEFFECT *Set_single_obj_package_effect(EFC_SET_DATA *pTbl, classOBJ_MODEL *pObj, float *Ofs, unsigned char Mat_no, unsigned char Calc_flag, unsigned int Attr);

unsigned int Set_obj_package_effect(EFC_SET_DATA **ppTbl, classOBJ_MODEL *pObj, float *Ofs, unsigned char Mat_no, unsigned char Calc_flag, unsigned int Attr)
{
    unsigned int ctr, num;

    for (ctr = num = 0; ppTbl[ctr]; ctr++) {
        if (Set_single_obj_package_effect(ppTbl[ctr], pObj, Ofs, Mat_no, Calc_flag, Attr))
            num++;
    }
    return num;
}

#endif
