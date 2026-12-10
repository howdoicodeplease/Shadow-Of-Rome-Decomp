// Recovered from c_jump_map_task.cpp: chain_to_game at 0x30d9d0, 960 bytes.
// group3 clean C

#ifndef RECOVERED_CHAIN_TO_GAME_CPP
#define RECOVERED_CHAIN_TO_GAME_CPP

class classFADE_TASK {
public:
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_check();
};
class classBGM_TASK {
public:
    int bgm_play_ck_all();
    void bgm_play_end_all(unsigned char, float);
};
class classSAVEDATA {
public:
    void pl_change(unsigned char, unsigned char);
    void set_scene_no(unsigned short, unsigned short);
};
void sevol_clear();

struct JUMP_TBL {
    unsigned short m0;
    unsigned char m2;
    char pad3[3];
    unsigned char m6;
    signed char m7;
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

extern classFADE_TASK DAT_00503b40;
extern classBGM_TASK DAT_00555680;
extern classSAVEDATA DAT_00551c00;
extern GAME_DATA DAT_004be200;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be2ea;
extern unsigned short DAT_004be2ee;
extern unsigned short DAT_004be2f2;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f5;
extern unsigned char DAT_004be2f7;
extern unsigned char DAT_004be2fc;
extern unsigned short DAT_004be338;
extern unsigned char DAT_004be561;
extern int DAT_004ea170[5];
extern int DAT_004ea184[5];

static inline bool pl_kind_is_main(unsigned int k)
{
    bool b = true;
    if (k != 0 && k != 3) b = false;
    return b;
}

static inline unsigned char pl_item_lv(unsigned int k)
{
    bool b = pl_kind_is_main(k);
    return b ? (unsigned char)0
             : (k == 1 ? (unsigned char)1 : (unsigned char)2);
}

class classJUMP_MAP_TASK {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    char pad4[0x10 - 4];
    JUMP_TBL *m10;
    char pad14[0x1a - 0x14];
    short m1a;
    char pad1c[2];
    short m1e;
    void chain_to_game();
    void trans();
};

void classJUMP_MAP_TASK::chain_to_game()
{
    switch (m2) {
    case 0:
        m2 = 1;
        DAT_00503b40.fade_out(60, 0, 0x100000, 255, 0xfffffd);
        DAT_00555680.bgm_play_end_all(1, 1.0f);
        m1e = 90;
        sevol_clear();
    case 1:
    if ((DAT_00503b40.fade_check() == 0 && DAT_00555680.bgm_play_ck_all() == 0) ||
        m1e-- < 0) {
        m1e = 0;
        DAT_004be2f2 = 0xffff;
        DAT_004be2f7 = 255;
        DAT_004be2ee = 0xffff;
        DAT_004be2e8 = DAT_004be2ea = m10[m1a].m0;
        DAT_004be2f4 = DAT_004be2f5 = m10[m1a].m2;
        unsigned char k = m10[m1a].m6;
        if (DAT_004be338 != k) {
            if (pl_item_lv((k >> 4) & 0xf) == 1) {
                if (DAT_004be338 != 16 && DAT_004be338 != 22 && DAT_004be338 != 23) {
                    DAT_00551c00.pl_change(DAT_004be561, 0);
                }
            } else {
                DAT_00551c00.pl_change(k, 0);
            }
        }
        if (m10[m1a].m7 >= 0) {
            DAT_00551c00.set_scene_no(m10[m1a].m0, m10[m1a].m7);
        }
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
        DAT_004be2fc = 0;
        DAT_004ea184[0] = 0;
        DAT_004ea170[0] = 0;
        DAT_004ea184[1] = 0;
        DAT_004ea170[1] = 0;
        DAT_004ea184[2] = 0;
        DAT_004ea170[2] = 0;
        DAT_004ea184[3] = 0;
        DAT_004ea170[3] = 0;
        DAT_004ea184[4] = 0;
        DAT_004ea170[4] = 0;
        m0 = 2;
        m1 = 0;
        m2 = 0;
        m3 = 0;
    }
    if (DAT_00503b40.fade_check() == 1) {
        trans();
    }
    }
}

#endif
