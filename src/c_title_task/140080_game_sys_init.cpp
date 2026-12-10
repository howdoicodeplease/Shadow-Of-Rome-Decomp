// Recovered from c_title_task.cpp: game_sys_init at 0x140080, 956 bytes.
// flag sets 15..24 then clear 51 then 39cc/39ce, unsigned short 0xffff CSE, j before i

#ifndef RECOVERED_GAME_SYS_INIT_CPP
#define RECOVERED_GAME_SYS_INIT_CPP

// Recovered from c_title_task.cpp: classTITLE_TASK::game_sys_init at 0x140080, 956 bytes.

class classENEMY_MAN { public: void em_flag_init(); void world_init(); };
class classWORK_MAN { public: void init(); };
class classEFC_SYS { public: void game_init(); };
class classFREE_MAN { public: void free_man_init(); };
class classSAVEDATA { public: void reset(); void Load_SaveData(); };
class classCONFIGDATA { public: void config_update(); };
class classWEAPON_MAN { public: void world_init(); };

struct TITLE_AREA_JUMP_TBL {
    unsigned char _pad_0[14];
};

class classTITLE_TASK {
public:
    unsigned char mMode;            // +0x0
    unsigned char mStep;            // +0x1
    unsigned char m2;               // +0x2
    unsigned char m3;               // +0x3
    unsigned char _pad_4[0xc];
    TITLE_AREA_JUMP_TBL *mpJump;    // +0x10

    void start_info_set(TITLE_AREA_JUMP_TBL *pTbl);
    void game_sys_init(unsigned char mode);
};

struct PL_ENT {
    short m0;
    short m2;
    short m4;
    unsigned short m6;
};

struct PL_INFO {
    unsigned short m0;
    char pad0[0x1c - 2];
    PL_ENT mEnt[13];
    char pad1[0x88 - 0x1c - 13 * 8];
};

struct GAME_DATA {
    char pad0[0x138];
    PL_INFO mPl[4];
    char pad1[2];
    short m55a;
};

extern classENEMY_MAN DAT_004e7ce0;
extern classWORK_MAN DAT_004e69e0;
extern classEFC_SYS DAT_004e7490;
extern classFREE_MAN DAT_00551140;
extern classSAVEDATA DAT_00551c00;
extern classCONFIGDATA DAT_00551400;
extern classWEAPON_MAN DAT_005558d0;
extern TITLE_AREA_JUMP_TBL DAT_004282e0[];
extern TITLE_AREA_JUMP_TBL DAT_00428270[];
extern GAME_DATA DAT_004be200;
struct GAME_FLAG {
    unsigned int mFlag[(0x5539cc - 0x552230) / 4];
    short m39cc;
    short m39ce;
};
extern GAME_FLAG DAT_00552230;
extern unsigned short DAT_004be2ee;
extern unsigned char DAT_004be305;
extern unsigned char DAT_004be307;
extern unsigned char DAT_004c8a49;
extern unsigned int DAT_004be314;
extern unsigned char DAT_004be318;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2fc;
extern unsigned char DAT_005528c1;
extern short DAT_005539cc;
extern short DAT_005539ce;
extern unsigned int DAT_00552658;
extern char DAT_00552f60[];

extern "C" void FUN_00125ba0(void *, void *, unsigned int);

#define FLAG_SET(tbl, no) ((tbl)[(unsigned int)(no) >> 5] |= 1 << ((no) & 0x1f))
#define FLAG_CLR(tbl, no) ((tbl)[(unsigned int)(no) >> 5] &= ~(1 << ((no) & 0x1f)))

static inline unsigned char pl_group(unsigned char g)
{
    int ret;
    bool b = true;
    if (g != 0 && g != 3)
        b = false;
    ret = 1;
    if (b)
        ret = 0;
    else
        ret = (g == 1) ? ret : 2;
    return ret;
}

void classTITLE_TASK::game_sys_init(unsigned char mode)
{
    unsigned char costume_tmp;
    int j;
    int i;

    DAT_004e7ce0.em_flag_init();
    DAT_004e69e0.init();
    DAT_004e7490.game_init();
    DAT_00551140.free_man_init();
    DAT_004be2ee = 0xffff;
    if (!mode) {
        DAT_004be305 = 0;
        DAT_004be307 = 0;
        DAT_004c8a49 = 0;
        DAT_004be314 = 0;
        costume_tmp = DAT_005528c1;
        DAT_00551c00.reset();
        DAT_005528c1 = costume_tmp;
        FLAG_SET(DAT_00552230.mFlag, 15);
        FLAG_SET(DAT_00552230.mFlag, 16);
        FLAG_SET(DAT_00552230.mFlag, 17);
        FLAG_SET(DAT_00552230.mFlag, 18);
        FLAG_SET(DAT_00552230.mFlag, 19);
        FLAG_SET(DAT_00552230.mFlag, 20);
        FLAG_SET(DAT_00552230.mFlag, 21);
        FLAG_SET(DAT_00552230.mFlag, 22);
        FLAG_SET(DAT_00552230.mFlag, 23);
        FLAG_SET(DAT_00552230.mFlag, 24);
        FLAG_CLR(DAT_00552230.mFlag, 51);
        DAT_00552230.m39cc = -1;
        DAT_00552230.m39ce = -1;
        if (costume_tmp) {
            mpJump = &DAT_004282e0[DAT_004be318];
        } else {
            mpJump = &DAT_00428270[DAT_004be318];
        }
        start_info_set(mpJump);
    } else {
        DAT_004be305 = 1;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 13; j++) {
                DAT_004be200.mPl[i].mEnt[j].m0 = -1;
                DAT_004be200.mPl[i].mEnt[j].m2 = 0;
                DAT_004be200.mPl[i].mEnt[j].m6 = 0xffff;
            }
            if (pl_group((DAT_004be200.mPl[i].m0 >> 4) & 0xf) == 1) {
                DAT_004be200.mPl[i].mEnt[12].m0 = DAT_004be200.m55a;
                DAT_004be200.mPl[i].mEnt[12].m2 = 0;
                DAT_004be200.mPl[i].mEnt[12].m6 = 0xffff;
            }
        }
        DAT_004be2fc = 0;
        DAT_00551c00.Load_SaveData();
        FUN_00125ba0(DAT_00552f60, &DAT_00551c00, 0x1360);
        DAT_00551400.config_update();
        DAT_004e7ce0.world_init();
        DAT_005558d0.world_init();
        DAT_004be2f8 = 3;
        DAT_004be314 = DAT_00552658;
        mMode = 2;
        mStep = 0;
        m2 = 0;
        m3 = 0;
    }
}

#endif
