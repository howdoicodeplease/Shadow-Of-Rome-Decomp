#ifndef RECOVERED_EFCTBLSET_SET_ALL_TBL_EFC_OBJ_CPP
#define RECOVERED_EFCTBLSET_SET_ALL_TBL_EFC_OBJ_CPP

// Recovered from efctblset.cpp: Set_all_tbl_efc_obj at 0x3e8bc0, 280 bytes.
// Object variant of Set_all_tbl_efc_pos: looks up EFC_TBL_PARAM[id] (8-byte
// records at 0x4935c0), skips the age gate (col_type 0x02000000 with
// Configdata.mAge_limit bit 0), then walks the eset pointer array.  Each
// non-null Set_single_obj_package_effect result is passed to set_color with
// the entry index; the last call result returns.
//
// eset must be loaded before the age test and the call must use the
// assignment-in-condition form, exactly as in the pos variant.

class EFC_SET_DATA;
class classOBJ_MODEL;
class classEFFECT;

struct EFC_TBL_PARAM {
    EFC_SET_DATA **eset;
    unsigned int col_type;
};

struct classCONFIGDATA {
    char pad0[3];
    unsigned char mAge_limit;
};

extern classCONFIGDATA Configdata;
extern EFC_TBL_PARAM DAT_004935c0[];

classEFFECT *Set_single_obj_package_effect(EFC_SET_DATA *pData,
                                           classOBJ_MODEL *pObj, float *Ofs,
                                           unsigned char Mat_no,
                                           unsigned char Calc_flag,
                                           unsigned int Attr);
void set_color(EFC_TBL_PARAM *pTbl, classEFFECT *pEfc, unsigned short type);

classEFFECT *Set_all_tbl_efc_obj(unsigned short id, classOBJ_MODEL *pObj,
                                 float *ofs, unsigned char mat_no,
                                 unsigned char calc_flag, unsigned int attr)
{
    EFC_TBL_PARAM *pTbl = &DAT_004935c0[id];
    EFC_SET_DATA **pEset;
    classEFFECT *pEfc;
    unsigned short type;

    pEset = pTbl->eset;
    if (pTbl->col_type == 0x02000000 && (Configdata.mAge_limit & 1) != 0)
        return 0;
    for (type = 0; pEset[type] != 0; type++) {
        if ((pEfc = Set_single_obj_package_effect(pEset[type], pObj, ofs,
                                                  mat_no, calc_flag,
                                                  attr)) != 0)
            set_color(pTbl, pEfc, type);
    }
    return pEfc;
}

#endif
