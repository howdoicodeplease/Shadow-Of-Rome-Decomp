struct EVENT_SCRIPT_TBL {
    char pad0[12];
};

struct EVENT_PRC_TBL {
    short area_no;
    short pad;
    EVENT_SCRIPT_TBL* pScript;
};

extern EVENT_PRC_TBL DAT_0045fd80[];
extern short DAT_004be2e0;
extern short DAT_004be2e8;
EVENT_SCRIPT_TBL* Search_event_prc_tbl()
{
    short area_no = DAT_004be2e8;
    int cnt = 0;
    if (DAT_004be2e0 >= 0) {
        for (; DAT_0045fd80[cnt].area_no >= 0; cnt++) {
            if (DAT_0045fd80[cnt].area_no == area_no) {
                return &DAT_0045fd80[cnt].pScript[DAT_004be2e0];
            }
        }
    }
    return 0;
}
