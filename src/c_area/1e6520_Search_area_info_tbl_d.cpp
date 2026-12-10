struct AREA_INFO_TBL {
    int id;
    char pad0[8];
};

extern AREA_INFO_TBL DAT_004648f0[];

AREA_INFO_TBL* Search_area_info_tbl_d(unsigned short area_no)
{
    AREA_INFO_TBL* pTbl = DAT_004648f0;
    for (; pTbl->id >= 0; pTbl++) {
        if (area_no == pTbl->id) {
            return pTbl;
        }
    }
    return 0;
}
