// Recovered from c_colosseum.cpp: area_init at 0x36e950, 520 bytes.
// classCOLOSSEUM::area_init: COLOSSEUM_INFO copy-in (DWARF layouts), pSw points at the classSCR inside a 0x2220 set

#ifndef RECOVERED_AREA_INIT_CPP
#define RECOVERED_AREA_INIT_CPP

class classCHARACTER;
class classMODEL_BASE;
struct TEX_ANM_INIT_TBL;
struct EM_APPEND_INFO;
struct WEAPON_SUPPLY_TBL;

class classTEX_ANM {
public:
    void *init(classMODEL_BASE *, int);
    void *init(classMODEL_BASE *, TEX_ANM_INIT_TBL *);
};

class classSCR {
public:
    classMODEL_BASE *mpModel;
};

struct SCR_SET {
    char pad0[0x10];
    classSCR mScr;
    char pad14[0x2220 - 0x14];
};

class classENEMY_MAN {
public:
    void append_info_entry(EM_APPEND_INFO *);
};

class classSALVO_CHECK {
public:
    void init(void);
};

class classAUDIENCE {
public:
    void init(int);
};

class COLOSSEUM_INFO {
public:
    signed char type;
    signed char ctrl_type;
    signed char start_demo_type;
    signed char end_demo_type;
    int free0;
    int free1;
    int free2;
    int free3;
    short erase_time;
    signed char equip_enable_limit;
    signed char reserved0[1];
    TEX_ANM_INIT_TBL *(pTex_anm_tbl[2]);
    int flat_floor_flag;
    float floor_height;
    EM_APPEND_INFO *pAppend_set;
    WEAPON_SUPPLY_TBL *pWep_supply;
};

class classCOLOSSEUM {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    int mFree0;
    int mFree1;
    int mFree2;
    int mFree3;
    short mTimer0;
    short mTimer1;
    signed char mStart_demo_type;
    signed char mEnd_demo_type;
    signed char mEnd_req_flag;
    signed char mColosseum_game_flag;
    void *mpProg_adr;
    classCHARACTER *mpTarget;
    unsigned char mBattle_demo_type;
    signed char mBattle_ctrl_type;
    signed char mBattle_result;
    signed char reserved1[1];
    void *mpBattle_ctrl_prog_adr;
    signed char mBattle_ctrl_free[64];
    void battle_ctrl_set(int);
    void area_init(COLOSSEUM_INFO *pInfo, int res_flag);
};

extern void *DAT_004730d0[];
extern classTEX_ANM DAT_00550100;
extern SCR_SET DAT_004c45b0[];
extern short DAT_004e7cee;
extern signed char DAT_004e7f26;
extern unsigned char DAT_004ea10b;
extern classENEMY_MAN DAT_004e7ce0;
extern WEAPON_SUPPLY_TBL *DAT_0055f8ec;
extern classSALVO_CHECK DAT_0055fd00;
extern unsigned char DAT_004c8a58;
extern int DAT_004c8a54;
extern classAUDIENCE DAT_004fe920;

void Adj_scr_man_vertual_floor_set(float);

void classCOLOSSEUM::area_init(COLOSSEUM_INFO *pInfo, int res_flag)
{
    classSCR *pSw;
    int i;

    mRno0 = 0;
    mRno1 = 0;
    mRno2 = 0;
    mRno3 = 0;
    mFree0 = 0;
    mFree1 = 0;
    mFree2 = 0;
    mFree3 = 0;
    mColosseum_game_flag = 0;
    mBattle_demo_type = 0;
    mBattle_ctrl_type = 0;
    mBattle_result = 0;
    mpProg_adr = 0;
    mpTarget = 0;
    mpBattle_ctrl_prog_adr = 0;
    mpProg_adr = DAT_004730d0[pInfo->type];
    mFree0 = pInfo->free0;
    mFree1 = pInfo->free1;
    mFree2 = pInfo->free2;
    mFree3 = pInfo->free3;
    mStart_demo_type = pInfo->start_demo_type;
    mEnd_demo_type = pInfo->end_demo_type;
    mEnd_req_flag = 0;
    battle_ctrl_set(pInfo->ctrl_type);
    DAT_00550100.init((classMODEL_BASE *)0, 0);
    for (i = 0; i < 2; i++) {
        pSw = &DAT_004c45b0[i].mScr;
        if (pInfo->pTex_anm_tbl[i])
            DAT_00550100.init(pSw->mpModel, pInfo->pTex_anm_tbl[i]);
    }
    if (pInfo->erase_time != -1)
        DAT_004e7cee = pInfo->erase_time;
    if (pInfo->equip_enable_limit >= 0) {
        if (pInfo->equip_enable_limit != 0)
            DAT_004e7f26 = pInfo->equip_enable_limit;
        else
            DAT_004e7f26 = 16;
    }
    if (pInfo->flat_floor_flag) {
        DAT_004ea10b = 1;
        Adj_scr_man_vertual_floor_set(pInfo->floor_height);
    }
    if (pInfo->pAppend_set)
        DAT_004e7ce0.append_info_entry(pInfo->pAppend_set);
    if (pInfo->pWep_supply)
        DAT_0055f8ec = pInfo->pWep_supply;
    if (res_flag) {
        DAT_0055fd00.init();
        DAT_004c8a58 = 0;
        DAT_004c8a54 = 0;
        DAT_004fe920.init(0);
    } else {
        DAT_004fe920.init(1);
    }
}

#endif
