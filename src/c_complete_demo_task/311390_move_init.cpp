// Recovered from c_complete_demo_task.cpp: move_init at 0x311390, 872 bytes.
// tooling: SAVE2 count read into a local first, += update

#ifndef RECOVERED_MOVE_INIT_CPP
#define RECOVERED_MOVE_INIT_CPP

// Recovered from c_complete_demo_task.cpp: classCOMPLETE_DEMO_TASK::move_init
// at 0x311390, 872 bytes.
// After the ending of a cleared game (area 13) the save data is carried
// over into a new game: careers, money (capped at 99999), item counts
// (capped at 9999) and the owned items are added back, then the game is
// saved.

#ifndef RECOVERED_COMPLETE_DEMO_MOVE_INIT_CPP
#define RECOVERED_COMPLETE_DEMO_MOVE_INIT_CPP

class classSCENARIO;
class classTITLE_TASK;

struct SAVE_NUM {
    unsigned short num : 15;
    unsigned short flag : 1;
};

struct SAVE_CAREER {
    unsigned int num : 31;
    unsigned int flag : 1;
};

class classSAVEDATA {
public:
    unsigned int mMoney[4];             // +0x000
    unsigned char _pad_10[0x410 - 0x10];
    SAVE_NUM mNum[256];                 // +0x410
    unsigned char _pad_610[0xcc2 - 0x610];
    unsigned char mClear_cnt;           // +0xcc2
    unsigned char mClear_flag;          // +0xcc3
    unsigned char _pad_cc4[0x1134 - 0xcc4];
    SAVE_CAREER mCareer[138];           // +0x1134
    int career_flag_get(int no) { return mCareer[no].flag; }
    void career_flag_set(int no) { mCareer[no].flag = 1; }
    unsigned char _pad_135c[0x1360 - 0x135c];
};

class classCOMPLETE_DEMO_TASK {
public:
    unsigned char mRno0;                // +0x0
    unsigned char mRno1;                // +0x1
    unsigned char _pad_2[6];
    short m8;                           // +0x8
    short ma;                           // +0xa
    void move_init(void);
};

extern classSAVEDATA DAT_00551c00;
extern classSAVEDATA DAT_00552f60;
extern unsigned char DAT_00552010[];
extern char DAT_004c4570;
extern signed char DAT_004be2ff;
extern int DAT_004be314;
extern int DAT_005539c4;
extern unsigned char DAT_004be30a;
extern unsigned char DAT_004be30b;
extern short DAT_004be308;
extern unsigned short DAT_004be2ea;

extern "C" void FUN_00125ba0(void *, void *, unsigned int);
extern "C" void FUN_00125d58(void *, int, unsigned int);
extern "C" void game_sys_init(classTITLE_TASK *, unsigned char);
extern "C" int get_career(classSAVEDATA *, unsigned int);
extern "C" void gain_career(classSAVEDATA *, unsigned int, int);
extern "C" void set_career(classSAVEDATA *, unsigned int, int);
extern "C" unsigned char item_check(classSCENARIO *, unsigned char, unsigned int);
extern "C" void item_add(classSCENARIO *, unsigned char, unsigned int, unsigned char);
extern "C" void Save_SaveData(classSAVEDATA *);

static inline void num_add(SAVE_NUM *pd, SAVE_NUM *ps)
{
    if (pd->num < 9999 - ps->num) {
        pd->num = pd->num + ps->num;
    } else {
        pd->num = 9999;
    }
    if (ps->flag) {
        pd->flag = 1;
    }
}

#define SAVE  (&DAT_00551c00)
#define SAVE2 (&DAT_00552f60)

void classCOMPLETE_DEMO_TASK::move_init(void)
{
    unsigned char save_name_id_tbl[49] = {
        0, 1, 2, 3, 4, 11, 16, 20, 24, 27, 36, 37, 43, 47, 8, 12, 21, 0, 28, 32,
        38, 5, 6, 7, 9, 10, 13, 14, 15, 17, 18, 19, 22, 23, 25, 26, 29, 30, 31, 33,
        34, 35, 39, 40, 41, 42, 44, 45, 46
    };
    unsigned int cnt;
    unsigned int admn;
    int play_time;

    mRno1 = 1;
    ma = 0;
    m8 = 0;
    if (DAT_004be2ff == 13) {
        FUN_00125ba0(SAVE2, SAVE, sizeof(classSAVEDATA));
        play_time = DAT_004be314;
        game_sys_init((classTITLE_TASK *)&DAT_004c4570, 0);
        SAVE->mClear_flag = 1;
        if ((SAVE->mClear_cnt += (unsigned char)(SAVE2->mClear_cnt + 1)) >= 100) {
            SAVE->mClear_cnt = 99;
        }
        for (cnt = 0; cnt < 138; cnt++) {
            gain_career(SAVE, cnt, get_career(SAVE2, cnt));
            if (SAVE2->career_flag_get(cnt)) {
                SAVE->career_flag_set(cnt);
            }
        }
        gain_career(SAVE, 1, play_time);
        gain_career(SAVE, 3, DAT_005539c4);
        set_career(SAVE, 99, 0);
        for (cnt = 0; cnt < 4; cnt++) {
            unsigned char no = cnt;
            if (SAVE->mMoney[no] < 99999 - SAVE2->mMoney[no]) {
                SAVE->mMoney[no] = SAVE->mMoney[no] + SAVE2->mMoney[no];
            } else {
                SAVE->mMoney[no] = 99999;
            }
        }
        FUN_00125d58(DAT_00552010, 0, 512);
        for (cnt = 0; cnt < 256; cnt++) {
            unsigned char no = cnt;
            unsigned short n2 = SAVE2->mNum[no].num;
            SAVE_NUM *pd = &SAVE->mNum[no];
            if (pd->num < 9999 - n2) {
                pd->num += n2;
            } else {
                pd->num = 9999;
            }
            if (SAVE2->mNum[no].flag) {
                SAVE->mNum[no].flag = 1;
            }
        }
        for (admn = 0; admn < 4; admn++) {
            for (cnt = 146; cnt <= 175; cnt++) {
                item_add((classSCENARIO *)SAVE, admn, cnt, item_check((classSCENARIO *)SAVE2, admn, cnt));
            }
        }
    }
    DAT_004be30a = 0;
    DAT_004be308 = DAT_004be2ea;
    DAT_004be30b = save_name_id_tbl[DAT_004be2ff];
    Save_SaveData(SAVE);
}

#endif

#endif
