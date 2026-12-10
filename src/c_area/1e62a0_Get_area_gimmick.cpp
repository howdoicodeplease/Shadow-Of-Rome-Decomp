struct AREA_GIMMICK_TBL {
    short area_no;
    short type;
    unsigned int value;
};

extern AREA_GIMMICK_TBL DAT_0045fc60[];
extern short DAT_004be2e8;
extern short DAT_004be2e0;

unsigned int Get_area_gimmick()
{
    AREA_GIMMICK_TBL* pTbl = DAT_0045fc60;
    unsigned int ret = 0;
    short area = DAT_004be2e8;
    short scene = DAT_004be2e0;
    for (; pTbl->area_no >= 0; pTbl++) {
        if (area == pTbl->area_no) {
            if (pTbl->type < 0 || pTbl->type == scene) {
                ret = pTbl->value;
            }
        }
    }
    return ret;
}
