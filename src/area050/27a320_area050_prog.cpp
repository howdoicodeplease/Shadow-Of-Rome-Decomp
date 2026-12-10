// Recovered from area050.cpp: area050_prog at 0x27a320, 4676 bytes.

#ifndef RECOVERED_AREA050_PROG_CPP
#define RECOVERED_AREA050_PROG_CPP

// area050_prog at 0x27a320, 4676 bytes. Area 050 script: background and fire
// sounds every frame, plus per-stage setup (rno 0) and per-stage logic.

#include "include/vu0.h"

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classAREA {
public:
    unsigned char m0;               // +0x0
    unsigned char _pad_1[7];
    short m8;                       // +0x8
    short mA;                       // +0xa
};

class PL_EQIP_WEP {
public:
    short id;
    unsigned short kind;
    unsigned short padding;
    unsigned short life;
};

class PL_CMN_DATA {
public:
    unsigned short id;
    unsigned short kind;
    unsigned short type;
    unsigned char _pad1_2[2];
    unsigned long condition;
    short life;
    short life_max;
    short vital;
    short vital_max;
    signed char carry_flag;
    signed char torch_flag;
    signed char arrow_flag;
    signed char muteki_flag;
    PL_EQIP_WEP equip_wep[13];
    unsigned char _pad2_4[4];
};

struct BACKUP_TABLE {
    char pad[0x138];
    PL_CMN_DATA slots[16];
};

struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
};

extern GAME_FLAG DAT_00552230;
#define FLAG (DAT_00552230.mFlag)
#define DAT_00552504 (DAT_00552230.m2d4)
#define DAT_00552505 (DAT_00552230.m2d5)

extern BACKUP_TABLE DAT_004be200;
extern short DAT_004be2e0;
extern short DAT_004be2e4;
extern short DAT_004be2ea;
extern unsigned char DAT_004be2f5;
extern unsigned char DAT_004be2fc;
extern int DAT_005558d0;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004e8080[];
extern unsigned char DAT_004e7ce0[];
extern signed char DAT_004e7cec;
extern unsigned char DAT_00526f50[];
extern unsigned char DAT_00555680[];
extern unsigned char DAT_00551c00[];
extern unsigned char DAT_004f0830[];
extern unsigned char DAT_00504cc0[];
extern short DAT_004f573e;
extern short DAT_004f5742;
extern float DAT_00523ee0[4];
extern int bgse_timer __attribute__((section(".sdata")));
extern int bgse_timer2 __attribute__((section(".sdata")));

static float rect0[4] = {38900.0f, -100.0f, 38052.0f, 1.0f};
static float rect1[4] = {44450.0f, 900.0f, 45500.0f, 1.0f};
static float kill_pos[4] = {38184.0f, 0.0f, 40487.0f, 1.0f};
static float kill_size[4] = {550.0f, 50.0f, 550.0f, 0.0f};

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" ACT_ATR_PARAM *data_get(void *, unsigned char, unsigned char, unsigned char);
extern "C" void enemy_set_by_file(void *, int);
extern "C" void Pl_wep_set__FUcUcUc(unsigned char, unsigned char, unsigned char);
extern "C" void Virtual_wall_set__Fifffsfffi(int, float, float, float, short, float, float, float, int);
extern "C" void area_rect_suspend_set(void *, int, int, float *, float *);
extern "C" void unit_set_area_by_file(void *, int, int, int);
extern "C" void bgm_play_start(void *, int, int, int, int, int, float);
extern "C" void Kill_floor_set__FPfPfi(float *, float *, int);
extern "C" void se_kill__11classSNDDRVFUiUi(void *, unsigned int, unsigned int);
extern "C" int msg_set(void *, short, unsigned char, unsigned int);
extern "C" int scene_kill_cnt_get__14classENEMY_MANFi(void *, int);
extern "C" int scene_set_num_get__14classENEMY_MANFi(void *, int);
extern "C" int item_check__13classSCENARIOFUcUi(void *, unsigned char, unsigned int);

static inline bool pl_kind_is_main(PL_CMN_DATA *p)
{
    return ((p->id >> 4) & 0xf) == 0 || ((p->id >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(PL_CMN_DATA *p)
{
    unsigned char lv;

    if (pl_kind_is_main(p)) {
        return 0;
    }
    if (((p->id >> 4) & 0xf) == 1) {
        lv = 1;
    } else {
        lv = 2;
    }
    return lv;
}

static inline void bgse(int rno)
{
    if (bgse_timer == 0) {
        se_call(0x40c00, 1281, 0, 0, 0, 0);
        bgse_timer = 300;
    } else {
        se_call(0x40c00, 1281, 0, 4, 0, 0);
    }
    bgse_timer--;
    if (bgse_timer2 == 0) {
        se_call(0x60c00, 1280, 0, 0, 0, 0);
        bgse_timer2 = 600;
    } else {
        se_call(0x60c00, 1280, 0, 4, 0, 0);
    }
    bgse_timer2--;
    {
        float fire_pos[4] __attribute__((aligned(16))) = {42151.0f, 0.0f, 40653.0f, 1.0f};
        switch (rno) {
        case 0:
            se_call(0x90c00, 1282, fire_pos, 0, 0, 0);
            break;
        case 1:
            se_call(0x90c00, 1282, fire_pos, 4, 0, 0);
            break;
        }
    }
    {
        float fire_pos[4] __attribute__((aligned(16))) = {40664.0f, 0.0f, 42331.0f, 1.0f};
        switch (rno) {
        case 0:
            se_call(0x100c00, 1283, fire_pos, 0, 0, 0);
            break;
        case 1:
            se_call(0x100c00, 1283, fire_pos, 4, 0, 0);
            break;
        }
    }
}

void area050_prog(classAREA *pArea, int rno)
{
    int i;
    int j;
    ACT_ATR_PARAM *ptr;

    if (rno == 0) {
        DAT_005558d0 = 1;
        switch (DAT_004be2e0) {
        case 1:
            FLAG[0] |= 0x2000000;
            bgse(rno);
            if ((ptr = data_get(DAT_004e8080, 5, 0, 255))) ptr->mFlag &= ~2;
            enemy_set_by_file(DAT_004e7ce0, 1);
            DAT_00523ee0[0] = 40663.24f;
            DAT_00523ee0[1] = 10.0f;
            DAT_00523ee0[2] = 42290.34f;
            DAT_00523ee0[3] = 1.0f;
            for (j = 0; j < 4; j++) {
                for (i = 0; i < 13; i++) {
                    DAT_004be200.slots[j].equip_wep[i].id = -1;
                    DAT_004be200.slots[j].equip_wep[i].kind = 0;
                    DAT_004be200.slots[j].equip_wep[i].life = 0xffff;
                }
                if (pl_item_lv(&DAT_004be200.slots[j]) == 1) {
                    DAT_004be200.slots[j].equip_wep[12].id = *(short *)&DAT_004be200.slots[4].kind;
                    DAT_004be200.slots[j].equip_wep[12].kind = 0;
                    DAT_004be200.slots[j].equip_wep[12].life = 0xffff;
                }
            }
            DAT_004be2fc = 0;
            Pl_wep_set__FUcUcUc(0, 0, 0);
            Pl_wep_set__FUcUcUc(0, 10, 115);
            if (DAT_00552505 < 16) {
                DAT_00552504 = 0;
                DAT_00552505 = 16;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 16) {
                if (DAT_00552504 < 0) {
                    DAT_00552504 = 0;
                    FLAG[1] &= ~0x2000000;
                }
            }
            break;
        case 3:
            if ((ptr = data_get(DAT_004e8080, 5, 0, 255))) ptr->mFlag |= 2;
            Virtual_wall_set__Fifffsfffi(0, 38322.0f, 599.0f, 39863.0f, 1680, 500.0f, 180.0f, 30.0f, 0);
            area_rect_suspend_set(DAT_00526f50, 1, -1, rect0, rect1);
            unit_set_area_by_file(DAT_004e7ce0, 2, -1, 1);
            enemy_set_by_file(DAT_004e7ce0, 4);
            DAT_004e7cec |= 4;
            bgm_play_start(DAT_00555680, 0, 8, 236, 0xda00, 0, 0.0f);
            if (DAT_00552505 == 16) {
                FLAG[1] |= 0x100000;
            }
            if (DAT_00552505 < 16) {
                DAT_00552505 = 16;
                DAT_00552504 = 1;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 16) {
                if (DAT_00552504 <= 0) {
                    DAT_00552504 = 1;
                    FLAG[1] &= ~0x2000000;
                }
            }
            bgse(rno);
            Kill_floor_set__FPfPfi(kill_pos, kill_size, 0);
            break;
        case 5:
            Virtual_wall_set__Fifffsfffi(0, 38515.0f, 519.0f, 39644.0f, 1424, 500.0f, 180.0f, 30.0f, 0);
            if ((ptr = data_get(DAT_004e8080, 5, 0, 255))) ptr->mFlag |= 2;
            enemy_set_by_file(DAT_004e7ce0, 3);
            bgse(rno);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 1:
            se_call(0x10b00, 80, DAT_00523ee0, 4, 0, 0);
            if (DAT_004f573e == 29) {
                se_kill__11classSNDDRVFUiUi(DAT_00504cc0, 0x10b00, 1283);
                DAT_004ea16c |= 0x8000;
            }
            bgse(rno);
            break;
        case 3:
            if (!pArea->m0) {
                pArea->m0++;
                pArea->mA = 3;
            } else if (pArea->mA != 0) {
                if (--pArea->mA == 0) {
                    msg_set(DAT_004f0830, 35, 255, 0);
                }
            }
            if (scene_kill_cnt_get__14classENEMY_MANFi(DAT_004e7ce0, 1) ==
                scene_set_num_get__14classENEMY_MANFi(DAT_004e7ce0, 1)) {
                DAT_004be2f5 = 0;
                DAT_004be2ea = 80;
                DAT_004be2e4 = 6;
                DAT_004ea16c |= 0x8000;
            }
            bgse(rno);
            break;
        case 5:
            if (!pArea->m0) {
                if (item_check__13classSCENARIOFUcUi(DAT_00551c00, pl_item_lv(&DAT_004be200.slots[0]), 16)) {
                    pArea->m0++;
                    pArea->m8 = 30;
                }
            } else if (DAT_004f5742 == 0) {
                DAT_004ea16c |= 0x8000;
            }
            bgse(rno);
            break;
        }
    }
}

#endif
