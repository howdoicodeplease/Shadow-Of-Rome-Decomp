// Recovered from c_game_task.cpp: bgm_clear_sub at 0x141b70, 924 bytes.
// tooling clean C

#ifndef RECOVERED_BGM_CLEAR_SUB_CPP
#define RECOVERED_BGM_CLEAR_SUB_CPP

// classGAME_TASK::bgm_clear_sub (0x141b70): stops the BGM channels that the
// next scene does not keep.

class EVENT_SCRIPT_TBL {
public:
    unsigned char _pad[6];
    short m6;
    unsigned char m8;
};

struct SCENE_INFO_TBL {
    char pad0[0xc];
    signed char mc;
};

struct SCENE_BGM {
    short mNo0;
    unsigned short mVol0;
    short mNo1;
    unsigned short mVol1;
};

class classBGM_TASK {
public:
    void bgm_play_end_all(unsigned char, float);
    void bgm_play_end(unsigned char, unsigned char, float);
};

class classSAVEDATA {
public:
    unsigned short get_scene_no(unsigned short);
};

class classGAME_TASK {
public:
    void bgm_clear_sub(void);
};

EVENT_SCRIPT_TBL *Search_event_prc_tbl_d(short, short);
SCENE_INFO_TBL *Search_scene_info_tbl_d(short, short, short);

extern classBGM_TASK DAT_00555680;
extern classSAVEDATA DAT_00551c00;
extern SCENE_BGM DAT_00460a90[];
extern short DAT_004be2de;
extern unsigned short DAT_004be2ea;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned int DAT_004ea16c;
extern unsigned short DAT_00552b30;
extern short DAT_00555698;
extern short DAT_0055569a;
extern unsigned char DAT_005556b0;
extern unsigned char DAT_005556b1;

static inline SCENE_INFO_TBL *scene_info(void)
{
    EVENT_SCRIPT_TBL *pTbl;
    short area;
    short scene_no;
    unsigned short lim;
    unsigned short lim2;
    lim = DAT_00552b30;
    lim2 = DAT_00552b30;
    scene_no = DAT_00551c00.get_scene_no(DAT_004be2ea);
    area = DAT_004be2ea;

    if (scene_no >= 0) {
        pTbl = Search_event_prc_tbl_d(area, scene_no);
        while (pTbl != 0) {
            if (pTbl->m6 < 0 || (short)lim2 < pTbl->m6)
                break;
            scene_no++;
            pTbl = Search_event_prc_tbl_d(area, scene_no);
        }
    }
    return Search_scene_info_tbl_d(DAT_004be2ea, lim, scene_no);
}

static inline EVENT_SCRIPT_TBL *event_info(void)
{
    EVENT_SCRIPT_TBL *pTbl;
    unsigned short lim;
    short area;
    short scene_no;
    lim = DAT_00552b30;
    scene_no = DAT_00551c00.get_scene_no(DAT_004be2ea);
    area = DAT_004be2ea;

    if (scene_no >= 0) {
        pTbl = Search_event_prc_tbl_d(area, scene_no);
        while (pTbl != 0) {
            if (pTbl->m6 < 0 || (short)lim < pTbl->m6)
                break;
            scene_no++;
            pTbl = Search_event_prc_tbl_d(area, scene_no);
        }
    }
    return Search_event_prc_tbl_d(DAT_004be2ea, scene_no);
}

void classGAME_TASK::bgm_clear_sub(void)
{
    int file_id;
    SCENE_INFO_TBL *tbl;
    EVENT_SCRIPT_TBL *pScr;

    if (DAT_004be2de >= 0) {
        DAT_00555680.bgm_play_end_all(1, 2.0f);
        return;
    }
    if ((DAT_004ea16c & 0x800) &&
        (DAT_004be2f8 == 2 || DAT_004be2f8 == 0 || DAT_004be2f8 == 13)) {
        DAT_00555680.bgm_play_end_all(1, 2.0f);
        return;
    }
    tbl = 0;
    if (DAT_004be2ea != 0xffff) {
        tbl = scene_info();
    }
    if (DAT_004ea16c & 0x800) {
        if (DAT_004be2f9 == 2)
            return;
        DAT_00555680.bgm_play_end_all(1, 2.0f);
        return;
    }
    if (!tbl) {
        DAT_00555680.bgm_play_end_all(1, 2.0f);
        return;
    }
    pScr = event_info();
    if (pScr && (pScr->m8 & 3)) {
        DAT_00555680.bgm_play_end(0, 1, 2.0f);
        DAT_00555680.bgm_play_end(1, 1, 2.0f);
        return;
    }
    if (DAT_00555698 >= 0 &&
        (DAT_00555698 != DAT_00460a90[tbl->mc].mNo0 || (short)DAT_005556b0 == 4))
        DAT_00555680.bgm_play_end(0, 1, 2.0f);
    if (DAT_0055569a >= 0 &&
        (DAT_0055569a != DAT_00460a90[tbl->mc].mNo1 || (short)DAT_005556b1 == 4))
        DAT_00555680.bgm_play_end(1, 1, 2.0f);
}

#endif
