// Recovered from efctblset.cpp: Set_all_tbl_efc_dir at 0x3e8ac0, 248 bytes.
// every effect of a table entry with position and direction

#ifndef RECOVERED_SET_ALL_TBL_EFC_DIR_CPP
#define RECOVERED_SET_ALL_TBL_EFC_DIR_CPP

// Recovered from efctblset.cpp: Set_all_tbl_efc_dir at 0x3e8ac0, 248 bytes.
// Sets every effect of a table entry at a position and direction. Entries
// of kind 0x02000000 are skipped when bit 0 of config byte 3 is set.

#include "include/vu0.h"

class classEFFECT;
struct EFC_SET_DATA;

struct EFC_TBL_PARAM {
    EFC_SET_DATA** pEset; // +0
    unsigned int kind;    // +4
};

struct EFC_SET_OPT_PARAM {
    sceVu0FVECTOR pos; // +0x00
    short dir_x;       // +0x10
    short dir_y;       // +0x12
};

extern EFC_TBL_PARAM DAT_004935c0[];
extern unsigned char DAT_00551403;

classEFFECT * Set_single_package_effect_param(EFC_SET_DATA *, unsigned int, EFC_SET_OPT_PARAM *);
void set_color(EFC_TBL_PARAM *, classEFFECT *, unsigned short);

classEFFECT * Set_all_tbl_efc_dir(unsigned short id, unsigned int attr, float * pos, unsigned short dir_x, unsigned short dir_y)
{
    EFC_TBL_PARAM * pTbl;
    EFC_SET_DATA ** pEset;
    classEFFECT * pEfc;
    unsigned short type;
    EFC_SET_OPT_PARAM param;

    sceVu0CopyVector(param.pos, pos);
    param.dir_x = dir_x;
    param.dir_y = dir_y;
    pTbl = &DAT_004935c0[id];
    pEset = pTbl->pEset;
    if (pTbl->kind == 0x02000000 && (DAT_00551403 & 1)) {
        return 0;
    }
    for (type = 0; pEset[type]; type++) {
        if ((pEfc = Set_single_package_effect_param(pEset[type], attr, &param)) != 0) {
            set_color(pTbl, pEfc, type);
        }
    }
    return pEfc;
}

#endif
