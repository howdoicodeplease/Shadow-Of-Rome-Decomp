#ifndef RECOVERED_EFCTBLSET_SET_ALL_TBL_EFC_POS_CPP
#define RECOVERED_EFCTBLSET_SET_ALL_TBL_EFC_POS_CPP

// Recovered from efctblset.cpp: Set_all_tbl_efc_pos at 0x3e8da0, 228 bytes.
// Looks up EFC_TBL_PARAM[id] (8-byte records at 0x4935c0) and skips the age
// gate (col_type 0x02000000 with Configdata.mAge_limit bit 0) before walking
// the eset pointer array.  Each non-null Set_single_package_effect_pos result
// is passed to set_color with the entry index; the last call result returns.
//
// eset must be loaded before the age test and the call must use the
// assignment-in-condition form so move s1,v0 fills the branch delay.

class EFC_SET_DATA;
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

classEFFECT *Set_single_package_effect_pos(EFC_SET_DATA *pData,
                                           unsigned int Attr, float *Pos);
void set_color(EFC_TBL_PARAM *pTbl, classEFFECT *pEfc, unsigned short type);

classEFFECT *Set_all_tbl_efc_pos(unsigned short id, unsigned int attr,
                                 float *pos)
{
    EFC_TBL_PARAM *pTbl = &DAT_004935c0[id];
    EFC_SET_DATA **pEset;
    classEFFECT *pEfc;
    unsigned short type;

    pEset = pTbl->eset;
    if (pTbl->col_type == 0x02000000 && (Configdata.mAge_limit & 1) != 0)
        return 0;
    for (type = 0; pEset[type] != 0; type++) {
        if ((pEfc = Set_single_package_effect_pos(pEset[type], attr, pos))
            != 0)
            set_color(pTbl, pEfc, type);
    }
    return pEfc;
}

#endif
