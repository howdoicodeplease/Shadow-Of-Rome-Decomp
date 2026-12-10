// Recovered from c_game_task.cpp: task_move_init at 0x142750, 2248 bytes.
// group3 clean C

#ifndef RECOVERED_TASK_MOVE_INIT_CPP
#define RECOVERED_TASK_MOVE_INIT_CPP

// classGAME_TASK::task_move_init at 0x142750, 2248 bytes (c_game_task.cpp).

class classSAVEDATA { public: void Load_SaveData(); void Save_RestartData(); void Save_ContinueData(unsigned char); };
class classWORK_MAN { public: void work_clear(); };
class classQUEUE { public: void init(); };
class classHIT_MAN { public: void init(); };
class classLOCKON_MAN { public: void init(); void area_init(); };
class classAVOID_OBJ_MAN { public: void init(); };
class classEFC_SYS { public: void area_init(unsigned int); };
class classEVENT { public: void ev_scheduler_init(); };
class classRESOURCE {
public:
    char pad0[0x48];
    void *m48;
    char pad1[0xc8 - 0x4c];
    int mc8;
    void init(unsigned char);
    void area_init();
    void world_data_load(unsigned int);
    void player_data_load(unsigned char, unsigned char);
    void area_data_load(unsigned int);
    void etc_data_load(unsigned int, unsigned int);
    void res_effect_set();
};
class classADJ_SCR_MAN { public: void prepare(int); };
class classADJ_SCR_LINE { public: void init(classADJ_SCR_MAN *, void *); };
class classENEMY_MAN {
public:
    char pad0[0x14];
    short m14;
    char pad1[2];
    int m18;
    void init(); void em_flag_area_init(); void scene_init();
};
class classEM_SHARING_MAN { public: void init(); void scene_init(); };
class classENEMY_PLOT { public: void init(); };
class classEM_CTRLCODE_MAN { public: void area_init(); void world_init(); };
class classNOISE_SPOT_MAN { public: void init(); };
class classCOLOSSEUM { public: void init(); };
class classWEAPON_MAN { public: void init(); void area_init(); };
class classRACE_ROUTE { public: void init(); };
class classACT_ATR { public: int init(); };
class classPOS_INFO_MAN { public: void init(); };
class classIK_AREA { public: void init(); };
class classSALVO_CHECK { public: void area_init(); };
class classMDR_MAN { public: void init(); };
class classMIMESEQ_MAN { public: int init(); };
class classVRAM { public: void frame_free(unsigned char); void frame_init(unsigned char); };
class classMD_SYS { public: void tex_mover_init(); };
class classHEAP { public: void init(void *, unsigned int); };
class classWORLD_MAP { public: void init(); void map_entry_recalc(); };
class classAREA { public: int world_init(); void area_init(); };
class classFREE_MAN { public: void background_load(); };
class classSCENE { public: int mSet_ambience_screen_effect(unsigned short); };
class classCAMERA_DATA;
class classCAMERA { public: void init(); };
class classCAMERA_CTRL { public: void load_init(classCAMERA_DATA *); void init(classCAMERA *); };
class classSCR_BLOOD { public: void init(); };
class classBGM_TASK { public: void bgm_play_start(unsigned char, unsigned char, unsigned short, float, unsigned short, char *); };
class classWEAPON_SUPPLY { public: void weapon_supply_init(unsigned char); };
class classCOCKPIT { public: void area_init(); };
class classSCR { public: void set_scene_fog_wb(); };
class classFADE_TASK { public: int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int); };

struct EVENT_PRC_TBL {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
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
struct PL_INFO {
    unsigned char m0;
    char pad1[3];
    unsigned char m4;
    char pad2[0x88 - 5];
};
struct GAME_DATA {
    char pad0[0x138];
    PL_INFO mPl[4];
};

class classGAME_TASK {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char _pad_4[5];
    unsigned char m9;
    unsigned char _pad_a[6];
    union {
        classSCR mScr;              // +0x10
        int mScr_w;
        char _size[0x2220];
    } mScene[2];
    unsigned char _pad_4450[0x4498 - 0x4450];
    unsigned char m4498;
    unsigned char m4499;
    unsigned char m449a;
    unsigned char m449b;
    unsigned char m449c;
    unsigned char m449d;
    unsigned short m449e;
    unsigned char _pad_44a0[8];
    unsigned char m44a8;
    unsigned char m44a9;
    unsigned char m44aa;
    unsigned char m44ab;
    void task_move_init();
};

extern classSAVEDATA DAT_00551c00;
extern classSAVEDATA DAT_005542c0;
extern classWORK_MAN DAT_004e69e0;
extern classQUEUE DAT_004f57f0;
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));
extern classLOCKON_MAN DAT_004e7080;
extern classAVOID_OBJ_MAN DAT_00556c50;
extern classEFC_SYS DAT_004e7490;
extern classEVENT DAT_0053e080;
extern classRESOURCE DAT_004bf9c0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classADJ_SCR_LINE DAT_004bd8c0;
extern classADJ_SCR_LINE DAT_004bd960;
extern classENEMY_MAN DAT_004e7ce0;
extern classEM_SHARING_MAN DAT_00558540;
extern classENEMY_PLOT DAT_00556a10;
extern classEM_CTRLCODE_MAN DAT_00523bd0;
extern classNOISE_SPOT_MAN DAT_00503af0;
extern classNOISE_SPOT_MAN DAT_00503b00;
extern classCOLOSSEUM DAT_0055f830;
extern classWEAPON_MAN DAT_005558d0;
extern classRACE_ROUTE DAT_00545210;
extern classACT_ATR DAT_004e8080;
extern classPOS_INFO_MAN DAT_004b1d70 __attribute__((section(".sdata")));
extern classIK_AREA DAT_004b1f40 __attribute__((section(".sdata")));
extern classSALVO_CHECK DAT_0055fd00;
extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));
extern classMIMESEQ_MAN DAT_004b1e38 __attribute__((section(".sdata")));
extern classVRAM DAT_004ecd50;
extern classMD_SYS DAT_004d3b70;
extern classHEAP DAT_004bd6f0;
extern classWORLD_MAP DAT_00526f20;
extern classAREA DAT_004ea0d0;
extern classFREE_MAN DAT_00551140;
extern classSCENE DAT_004d3610;
extern classCAMERA DAT_004c8b40;
extern classCAMERA_CTRL DAT_00523230;
extern classSCR_BLOOD DAT_0055f960;
extern classBGM_TASK DAT_00555680;
extern classWEAPON_SUPPLY DAT_0055f8e0;
extern classCOCKPIT DAT_004ff610;
extern classFADE_TASK DAT_00503b40;

extern unsigned char DAT_004be2da;
extern short DAT_004be2de;
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be2ee;
extern unsigned short DAT_004be2f0;
extern unsigned char DAT_004be307;
extern unsigned short DAT_004be308;
extern unsigned char DAT_004be30a;
extern short DAT_004be354;
extern GAME_DATA DAT_004be200;
extern unsigned long DAT_00434570[];
extern signed char DAT_004e6e70;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ecd44;
extern unsigned int DAT_004ecd48;
extern float DAT_004e4818;
extern unsigned int DAT_004e4810;
extern unsigned int DAT_004f57e0;
extern unsigned int DAT_004f57e4;
extern short DAT_00552678;
extern short DAT_0055267a;
extern unsigned short DAT_00552680;
extern unsigned short DAT_00552682;
extern char DAT_00552250[];
extern char DAT_00552548[];
extern SCENE_BGM DAT_00460a90[];

extern "C" void ext_00125d58(void *, int, unsigned int);
void Adj_scr_man_init();
void Adj_scr_detail_model_regulate();
EVENT_PRC_TBL *Search_event_prc_tbl();
EVENT_PRC_TBL *Search_event_prc_tbl_d(short, short);
SCENE_INFO_TBL *Search_scene_info_tbl();

void classGAME_TASK::task_move_init()
{
    EVENT_PRC_TBL *pEv;
    SCENE_INFO_TBL *pInfo;
    SCENE_BGM *pBgm;
    int i;

    m449e = 0;
    DAT_004be2da = 0;
    DAT_004be2de = -1;
    DAT_00551c00.Load_SaveData();
    DAT_004e69e0.work_clear();
    DAT_004e6e70 = (DAT_004be2e8 == 1) ? 4 : 1;
    DAT_004f57f0.init();
    DAT_004b1c08.init();
    DAT_004e7080.init();
    DAT_00556c50.init();
    if (m4498 == 0)
        DAT_004e7490.area_init(0);
    else
        DAT_004e7490.area_init(1);
    DAT_0053e080.ev_scheduler_init();
    if ((pEv = Search_event_prc_tbl()) != 0) {
        int c = pEv->m9;
        if (c) {
            if ((c & 0x80) == 0)
                DAT_00551c00.Save_ContinueData(c);
            else
                DAT_005542c0.Save_RestartData();
        }
        if (pEv->m8 == 1) {
            m1 = 1;
            m2 = 0xff;
            m3 = 0;
            return;
        }
    }
    if (m4498 == 0) {
        m4498 = 1;
        m44a9 = 0;
        m44aa = 0;
        m44ab = 0;
        m9 = 0;
        mScene[0].mScr_w = 0;
        mScene[1].mScr_w = 0;
        DAT_004be30a = 0;
        DAT_004be308 = DAT_004be2e8;
        *(volatile unsigned int *)&DAT_004ea16c &= ~8;
        *(volatile unsigned int *)&DAT_004ea16c &= ~4;
        *(volatile unsigned int *)&DAT_004ea16c &= ~1;
        DAT_004bf9c0.init(1);
        Adj_scr_man_init();
        DAT_004bd8c0.init(&DAT_004c8a60, 0);
        DAT_004bd960.init(&DAT_004c8ad0, 0);
        DAT_004e7ce0.init();
        DAT_00558540.init();
        DAT_00556a10.init();
        DAT_00523bd0.area_init();
        DAT_00503af0.init();
        DAT_00503b00.init();
        DAT_0055f830.init();
        DAT_005558d0.init();
        DAT_00545210.init();
        DAT_004e8080.init();
        DAT_004b1d70.init();
        DAT_004b1f40.init();
        DAT_0055fd00.area_init();
        DAT_004e7080.area_init();
        DAT_004b1bf8.init();
        DAT_004b1e38.init();
        DAT_004ecd50.frame_free(3);
        DAT_004ecd50.frame_init(3);
        DAT_004ea168 &= ~0x100000;
        DAT_004ecd50.frame_free(4);
        DAT_004ecd50.frame_init(4);
        DAT_004ea168 &= ~0x80000;
        DAT_004ecd50.frame_free(5);
        DAT_004ecd50.frame_init(5);
        DAT_004ea168 &= ~0x40000;
        DAT_004ecd50.frame_free(6);
        DAT_004ecd50.frame_init(6);
        DAT_004ea168 &= ~0x20000;
        DAT_004ecd50.frame_free(7);
        DAT_004ecd50.frame_init(7);
        DAT_004ea168 &= ~0x10000;
        DAT_004ecd50.frame_free(8);
        DAT_004ecd50.frame_init(8);
        DAT_004ea168 &= ~0x8000;
        DAT_004ecd50.frame_free(9);
        DAT_004ecd50.frame_init(9);
        DAT_004bf9c0.area_init();
        DAT_004d3b70.tex_mover_init();
        m44a8 = 0;
        if (DAT_004be2ee != DAT_004be2e8) {
            DAT_004be2f0 = DAT_004be2ee;
            if (DAT_00434570[DAT_004be354] & 0x0400000000000000UL)
                DAT_004be354 = -1;
        }
        if (m4499) {
            m4499 = 0;
            DAT_004bd6f0.init((void *)0xa90000, 0xa0000);
            DAT_00523bd0.world_init();
            DAT_00526f20.init();
            DAT_004bf9c0.world_data_load(DAT_004be2e8);
            DAT_00526f20.map_entry_recalc();
            DAT_004ea0d0.world_init();
            ext_00125d58(DAT_00552250, 0, 8);
            ext_00125d58(DAT_00552548, 0, 8);
        }
        DAT_004e7ce0.em_flag_area_init();
        {
            GAME_DATA *pGd;
            int j;
            j = 0;
            if (j < DAT_004e6e70) {
                pGd = &DAT_004be200;
                do {
                    DAT_004bf9c0.player_data_load(pGd->mPl[0].m0, pGd->mPl[0].m4);
                    j++;
                    pGd = (GAME_DATA *)((char *)pGd + 0x88);
                } while (j < DAT_004e6e70);
            }
        }
        DAT_00551140.background_load();
        DAT_004bf9c0.area_data_load(DAT_004be2e8);
        DAT_004bf9c0.etc_data_load(DAT_004be2e8, DAT_004be2e0);
        DAT_004d3610.mSet_ambience_screen_effect(DAT_004be2e8);
        DAT_00523230.load_init(DAT_004bf9c0.mc8 == 0 ? 0 : (classCAMERA_DATA *)DAT_004bf9c0.m48);
        DAT_004e7ce0.m14 = 0;
        DAT_004e7ce0.m18 = 0;
        m449d = 0;
        m449c = 0;
        m449b = 0;
        m449a = 0;
        DAT_0055f960.init();
    }
    pEv = Search_event_prc_tbl_d(DAT_004be2e8, DAT_004be2e0);
    if (!pEv || !(pEv->m8 & 3)) {
        DAT_00552678 = -1;
        DAT_0055267a = -1;
        pInfo = Search_scene_info_tbl();
        if (pInfo) {
            pBgm = &DAT_00460a90[pInfo->mc];
            if (pBgm->mNo0 >= 0) {
                DAT_00552678 = pBgm->mNo0;
                DAT_00552680 = pBgm->mVol0;
                DAT_00555680.bgm_play_start(0, 8, pBgm->mNo0, 0.0f, pBgm->mVol0, 0);
            }
            if (pBgm->mNo1 >= 0) {
                DAT_0055267a = pBgm->mNo1;
                DAT_00552682 = pBgm->mVol1;
                DAT_00555680.bgm_play_start(1, 8, pBgm->mNo1, 0.0f, pBgm->mVol1, 0);
            }
        }
    }
    DAT_00558540.scene_init();
    DAT_004e7ce0.scene_init();
    DAT_004f57e4 = 0;
    DAT_004f57e0 = 0;
    DAT_0055f8e0.weapon_supply_init(0);
    DAT_005558d0.area_init();
    DAT_004bf9c0.res_effect_set();
    DAT_004ea0d0.area_init();
    DAT_004c8b40.init();
    DAT_00523230.init(&DAT_004c8b40);
    Adj_scr_detail_model_regulate();
    DAT_004ff610.area_init();
    DAT_004bd8c0.init(&DAT_004c8a60, 0);
    DAT_004c8a60.prepare(0);
    DAT_004c8ad0.prepare(0);
    DAT_004e4818 = 1.0f;
    DAT_004e4810 = 0xffffff;
    for (i = 0; i < m9; i++)
        mScene[i].mScr.set_scene_fog_wb();
    m1 = 1;
    m3 = 0;
    m2 = 0;
    DAT_004be307 = 0;
    if ((DAT_004ea16c & 0x40000000) == 0)
        DAT_00503b40.fade_in(30, 0, 0, 0xff, 0xfffffd);
    DAT_004ecd48 = DAT_004ecd44;
}

#endif
