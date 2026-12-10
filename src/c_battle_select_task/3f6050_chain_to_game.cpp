// Recovered from c_battle_select_task.cpp: chain_to_game at 0x3f6050, 1228 bytes.
// group3 clean C

#ifndef RECOVERED_CHAIN_TO_GAME_CPP
#define RECOVERED_CHAIN_TO_GAME_CPP

// classBATTLE_SELECT_TASK::chain_to_game at 0x3f6050, 1228 bytes (c_battle_select_task.cpp).

class classFADE_TASK {
public:
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_check();
};
class classBGM_TASK {
public:
    void bgm_play_end(unsigned char, unsigned char, float);
};
class classSAVEDATA {
public:
    void Save_SaveData();
    void set_scene_no(unsigned short, unsigned short);
};
class classTITLE_TASK {
public:
    void game_sys_init(unsigned char);
};

struct _BATTLE_SELECT_TBL {
    unsigned char _pad_0[8];
    unsigned short m8;
    unsigned char ma;
    unsigned char mb;
    unsigned short mc;
    unsigned char me;
    unsigned char mf;
};

struct BATTLE_SEL {
    _BATTLE_SELECT_TBL *pBtbl;     // +0x0
    unsigned char _pad_4[8];
};

class classBATTLE_SELECT_TASK {
public:
    unsigned char mMode;           // +0x0
    unsigned char mStep;           // +0x1
    unsigned char m2;              // +0x2
    unsigned char m3;              // +0x3
    unsigned char _pad_4[4];
    void *mpSpr;                   // +0x8
    signed char mTop;              // +0xc
    signed char mCursor;           // +0xd
    unsigned char _pad_e[0x1c - 0xe];
    BATTLE_SEL mSel[1];            // +0x1c

    void trans(unsigned char flag);
    void chain_to_game();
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

struct GAME_FLAG {
    unsigned int mFlag[0xb5];
    unsigned char m2d4;
    unsigned char m2d5;
};

extern classFADE_TASK DAT_00503b40;
extern classBGM_TASK DAT_00555680;
extern classSAVEDATA DAT_00551c00;
extern classTITLE_TASK DAT_004c4570;
extern GAME_DATA DAT_004be200;
extern GAME_FLAG DAT_00552230;
extern unsigned short DAT_004be2e0;
extern short DAT_004be2e6;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be2ea;
extern unsigned short DAT_004be2ec;
extern unsigned short DAT_004be2ee;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f5;
extern unsigned char DAT_004be2f6;
extern unsigned char DAT_004be2f7;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2fc;
extern signed char DAT_004be2ff;
extern unsigned char DAT_004be318;
extern short DAT_004be338;
extern short DAT_004be33a;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned char DAT_005528c1;
extern unsigned int DAT_0055141c;
extern unsigned short DAT_00552b30;

#define FLAG (DAT_00552230.mFlag)
#define VFLAG(n) (*(volatile unsigned int *)&DAT_00552230.mFlag[n])

static inline bool pl_kind_is_main(unsigned int k)
{
    bool b = true;
    if (k != 0 && k != 3) b = false;
    return b;
}

static inline unsigned char pl_item_lv(unsigned int k)
{
    return pl_kind_is_main(k) ? (unsigned char)0
                              : (k == 1 ? (unsigned char)1 : (unsigned char)2);
}

void classBATTLE_SELECT_TASK::chain_to_game()
{
    _BATTLE_SELECT_TBL *e;
    unsigned char f;

    switch (m2) {
    case 0:
        m2 = 1;
        DAT_004c4570.game_sys_init(0);
        e = mSel[mCursor].pBtbl;
        FLAG[4] |= 0x2000000;
        DAT_004be318 = 6;
        *(volatile unsigned char *)&DAT_00552504 = 0;
        *(volatile unsigned char *)&DAT_00552505 = 0;
        f = e->mf;
        if (DAT_00552505 < e->me) {
            DAT_00552505 = e->me;
            DAT_00552504 = f;
            VFLAG(1) &= ~0x100000;
            VFLAG(1) &= ~0x200000;
            VFLAG(1) &= ~0x400000;
            VFLAG(1) &= ~0x800000;
            VFLAG(1) &= ~0x1000000;
            VFLAG(1) &= ~0x2000000;
        } else if (DAT_00552505 == e->me && DAT_00552504 < f) {
            DAT_00552504 = f;
            FLAG[1] &= ~0x2000000;
        }
        DAT_004be2f7 = 0;
        DAT_004be2ee = 0xffff;
        if (DAT_005528c1 != 0) {
            DAT_004be338 = 6;
        } else if (DAT_0055141c & 0x1000000) {
            DAT_004be338 = 5;
            FLAG[3] |= 0x10000;
        } else if (DAT_0055141c & 0x800000) {
            DAT_004be338 = 4;
            FLAG[3] |= 0x4000;
        } else {
            DAT_004be338 = 0;
        }
        DAT_004be33a = 0;
        DAT_004be2e8 = e->m8;
        DAT_004be2ea = e->m8;
        DAT_004be2f4 = e->ma & 7;
        DAT_004be2f5 = e->ma & 7;
        DAT_004be2e0 = e->mb;
        DAT_004be2ff = -1;
        DAT_00551c00.Save_SaveData();
        DAT_00552b30 = e->mc;
        {
            int j, i;
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 13; j++) {
                    DAT_004be200.mPl[i].mEnt[j].m0 = -1;
                    DAT_004be200.mPl[i].mEnt[j].m2 = 0;
                    DAT_004be200.mPl[i].mEnt[j].m6 = 0xffff;
                }
                if (pl_item_lv((DAT_004be200.mPl[i].m0 >> 4) & 0xf) == 1) {
                    DAT_004be200.mPl[i].mEnt[12].m0 = DAT_004be200.m55a;
                    DAT_004be200.mPl[i].mEnt[12].m2 = 0;
                    DAT_004be200.mPl[i].mEnt[12].m6 = 0xffff;
                }
            }
        }
        {
            unsigned short sc = *(volatile unsigned short *)&DAT_004be2e0;
            DAT_004be2fc = 1;
            DAT_00551c00.set_scene_no(*(volatile unsigned short *)&DAT_004be2e8, sc);
        }
        DAT_004be2f6 = 0;
        DAT_004be2ec = 0xffff;
        DAT_004be2e6 = 0;
        FLAG[0] |= 0x2000000;
        DAT_00503b40.fade_out(240, 0, 0x100000, 0, 0xfffffd);
        DAT_00555680.bgm_play_end(0, 1, 0.5f);
    case 1:
        if (DAT_00503b40.fade_check() == 0) {
            DAT_004be2f8 = 3;
            mMode = 2;
            mStep = 0;
            m2 = 0;
            m3 = 0;
        } else {
            trans(0);
        }
        break;
    }
}

#endif
