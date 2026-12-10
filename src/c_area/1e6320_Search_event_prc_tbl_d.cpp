struct EVENT_SCRIPT_TBL {
    char pad0[12];
};

struct EVENT_PRC_TBL {
    short area_no;
    short pad;
    EVENT_SCRIPT_TBL* pScript;
};

extern EVENT_PRC_TBL DAT_0045fd80[];

EVENT_SCRIPT_TBL* Search_event_prc_tbl_d(short area_no, short sce_type)
{
    int cnt = 0;
    if (sce_type >= 0) {
        for (; DAT_0045fd80[cnt].area_no >= 0; cnt++) {
            if (DAT_0045fd80[cnt].area_no == area_no) {
                return &DAT_0045fd80[cnt].pScript[sce_type];
            }
        }
    }
    return 0;
}
