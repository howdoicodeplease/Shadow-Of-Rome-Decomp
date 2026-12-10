// Recovered from c_omake_task.cpp: chain_to_game at 0x3fb920, 1000 bytes.
// clean C, rodata 0x4af2f0; DAT_00552234/DAT_00552504/DAT_00552505 declared volatile

// classOMAKE_TASK::chain_to_game at 0x3fb920 (c_omake_task.cpp)
// Starts the mini game picked on the extras menu: resets the game state,
// unlocks the game's stages, fades out, loads the player and stage files
// and hands over to the game task once the fades are done.

#ifndef RECOVERED_CHAIN_TO_GAME_CPP
#define RECOVERED_CHAIN_TO_GAME_CPP

struct CMS_BGM_STREAM;

struct MINIGAME_TBL {
    unsigned char _pad_0[4];
    unsigned char m4;           // +0x4
    unsigned char m5;           // +0x5
    unsigned char _pad_6[2];
};

class classTITLE_TASK { public: void game_sys_init(unsigned char); };
class classFADE_TASK {
public:
    void fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_check(void);
};
class classBGM_TASK {
public:
    void bgm_play_end_all(unsigned char, float);
    int bgm_fade_ck_all(void);
};
class classFREE_MAN {
public:
    void free_man_sort(unsigned char *, unsigned int, unsigned short, unsigned short);
    int free_mem_load(int, char *, unsigned char);
};

int Dvd_load_sub_end_check(CMS_BGM_STREAM *);
int Get_player_fileid(unsigned char, unsigned char);
int Get_stage_fileid(unsigned short);

class classOMAKE_TASK {
public:
    unsigned char m0;           // +0x0
    unsigned char m1;           // +0x1
    unsigned char m2;           // +0x2
    unsigned char m3;           // +0x3
    unsigned char _pad_4[0xfbc - 4];
    signed char mSelect;        // +0xfbc
    void chain_to_game(void);
    void trans_game(void);
};

extern MINIGAME_TBL DAT_00494be0[];
extern short DAT_004be338;
extern signed char DAT_004be318;
extern unsigned char DAT_004be319;
extern unsigned short DAT_004be31a;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f7;
extern unsigned char DAT_004be2f8;
extern CMS_BGM_STREAM *DAT_004be2d0;
extern unsigned char DAT_005528c1;
extern volatile unsigned char DAT_00552504;
extern volatile unsigned char DAT_00552505;
extern volatile unsigned int DAT_00552234;
extern unsigned char *DAT_004ecd44;
extern classTITLE_TASK DAT_004c4570;
extern classFADE_TASK DAT_00503b40;
extern classBGM_TASK DAT_00555680;
extern classFREE_MAN DAT_00551140;

static inline int file_load(int fid)
{
    int ret = -1;

    if (fid >= 0) {
        DAT_00551140.free_man_sort(DAT_004ecd44, fid, 1, 1);
        if (DAT_00551140.free_mem_load(fid, 0, 0)) {
            ret = 0;
        }
    }
    return ret;
}

void classOMAKE_TASK::chain_to_game(void)
{
    MINIGAME_TBL *pTbl = &DAT_00494be0[mSelect - 1];
    short id = DAT_004be338;

    switch (m2) {
    case 0:
        DAT_004be318 = mSelect;
        DAT_004be319 = 0;
        DAT_005528c1 = 0;
        DAT_004c4570.game_sys_init(0);
        if (DAT_004be2e8 == 240) {
            DAT_004be31a = 0;
        }
        DAT_00552504 = 0;
        DAT_00552505 = 0;
        unsigned char sub = pTbl->m5;
        unsigned char top = pTbl->m4;
        unsigned char stage = DAT_00552505;
        if (stage < top) {
            DAT_00552505 = top;
            DAT_00552504 = sub;
            DAT_00552234 &= ~0x100000;
            DAT_00552234 &= ~0x200000;
            DAT_00552234 &= ~0x400000;
            DAT_00552234 &= ~0x800000;
            DAT_00552234 &= ~0x1000000;
            DAT_00552234 &= ~0x2000000;
        } else if (stage == top && DAT_00552504 < sub) {
            DAT_00552504 = sub;
            DAT_00552234 &= ~0x2000000;
        }
        m2 = 1;
        DAT_00503b40.fade_out(240, 0, 0, 255, 0xfffffd);
        DAT_00555680.bgm_play_end_all(1, 4.0f);
        m2 = 5;
        break;
    case 1:
        if (!Dvd_load_sub_end_check(DAT_004be2d0)) {
            break;
        }
        m2 = 2;
        if (file_load(Get_player_fileid(id, 0)) >= 0) {
    case 2:
            if (!Dvd_load_sub_end_check(DAT_004be2d0)) {
                break;
            }
        }
        m2 = 3;
        goto load_stage;
    case 3:
        if (!Dvd_load_sub_end_check(DAT_004be2d0)) {
            break;
        }
    load_stage:
        m2 = 4;
        if (file_load(Get_stage_fileid(DAT_004be2e8 >> 4)) >= 0) {
    case 4:
            if (!Dvd_load_sub_end_check(DAT_004be2d0)) {
                break;
            }
        }
        m2 = 5;
    case 5:
        if (!DAT_00555680.bgm_fade_ck_all() && !DAT_00503b40.fade_check()) {
            DAT_004be2f8 = 3;
            m0 = 2;
            m1 = 0;
            m2 = 0;
            m3 = 0;
            DAT_004be2f7 = DAT_004be2f4;
            return;
        }
        break;
    }
    trans_game();
}

#endif
