// Recovered from c_area.cpp: Search_scene_info_tbl_d at 0x1e6430, 200 bytes.
// group1 clean C

#ifndef RECOVERED_SEARCH_SCENE_INFO_TBL_D_CPP
#define RECOVERED_SEARCH_SCENE_INFO_TBL_D_CPP

// Recovered from c_area.cpp: Search_scene_info_tbl_d at 0x1e6430, 200 bytes.
// Finds the scene-info entry for an area whose scenario range holds the
// scenario (a negative bound is open) and whose scene matches or is any.

struct SCENE_INFO_TBL {
    short mArea_no;                // +0x00
    short mScenario_min;           // +0x02
    short mScenario_max;           // +0x04
    signed char mScene_no;         // +0x06
    unsigned char _pad_7[0x12 - 0x7];
};

extern SCENE_INFO_TBL DAT_00460bd0[];

SCENE_INFO_TBL *Search_scene_info_tbl_d(short area_no, short scenario_no, short scene_no)
{
    SCENE_INFO_TBL *pTbl;
    SCENE_INFO_TBL *pRet;

    pRet = 0;
    pTbl = DAT_00460bd0;

    if (scene_no >= 0) {
        while (pTbl->mArea_no >= 0) {
            if (area_no == pTbl->mArea_no) {
                short min = pTbl->mScenario_min;
                short max = pTbl->mScenario_max;
                if ((min <= scenario_no && scenario_no <= max)
                    || (min < 0 && scenario_no <= max)
                    || (min <= scenario_no && max < 0)) {
                    if (pTbl->mScene_no == scene_no || pTbl->mScene_no < 0) {
                        pRet = pTbl;
                        break;
                    }
                }
            }
            pTbl++;
        }
    }
    return pRet;
}

#endif
