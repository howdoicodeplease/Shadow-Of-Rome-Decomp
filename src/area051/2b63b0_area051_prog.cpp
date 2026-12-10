// Recovered from area051.cpp: area051_prog at 0x2b63b0, 3488 bytes.
// group3 clean C

#ifndef RECOVERED_AREA051_PROG_CPP
#define RECOVERED_AREA051_PROG_CPP

class classAREA {
public:
    unsigned char m0;               // +0x0
    unsigned char _pad_1[7];
    short m8;                       // +0x8
};

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

struct ROUTE_AREA_INFO {
    unsigned char _pad_0[6];
    unsigned char m6;               // +0x6
};

struct PARTS_TBL {
    unsigned char model;            // +0x0
    unsigned char parts;            // +0x1
    unsigned short flag;            // +0x2
    unsigned short min;             // +0x4
    unsigned short max;             // +0x6
    float val;                      // +0x8
};

struct PL_POS_WORK {
    unsigned char _pad_0[0x90];
    float pos[3];                   // +0x90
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
extern int DAT_005558d0;
extern unsigned char DAT_004be2fc;
extern unsigned char DAT_004e7ce0[];
extern unsigned char DAT_004e8080[];
extern float DAT_00547220[4];
extern unsigned char DAT_00526f20[];
extern unsigned char DAT_004f0830[];
extern unsigned char DAT_0055140f;
extern unsigned char DAT_004ea0d0;
extern short DAT_004be2ec;
extern unsigned char DAT_004be2f6;
extern short DAT_004be2e6;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004c45d0[];
extern unsigned char DAT_004c67f0[];
extern short DAT_004c8b62;
extern PL_POS_WORK *DAT_004e6e60;
extern PARTS_TBL DAT_00465670[];
extern int bgse_timer __attribute__((section(".sdata")));
extern int bgse_timer2 __attribute__((section(".sdata")));

static float kill_pos[4] = {14930.0f, -3200.0f, 12580.0f, 1.0f};
static float kill_size[4] = {15000.0f, 300.0f, 15000.0f, 0.0f};

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void Kill_floor_set__FPfPfi(float *, float *, int);
extern "C" void Pl_wep_set__FUcUcUc(unsigned char, unsigned char, unsigned char);
extern "C" void unit_set_area_by_file(void *, int, int, int);
extern "C" void Virtual_wall_set__Fifffsfffi(int, float, float, float, short, float, float, float, int);
extern "C" void *local_map_info_get(void *, int);
extern "C" ROUTE_AREA_INFO *local_route_area_info_get(void *, void *, unsigned int);
extern "C" void Torch_SE_Controler_051__Fi(int);
extern "C" ACT_ATR_PARAM *data_get(void *, unsigned char, unsigned char, unsigned char);
extern "C" void *act_atr_check(void *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int queue__12classMESSAGEFsUcUi(void *, short, unsigned char, unsigned int);
extern "C" int set__12classMESSAGEFsUcUi(void *, short, unsigned char, unsigned int);
extern "C" int scene_die_cnt_get__14classENEMY_MANFi(void *, int);
extern "C" int scene_set_num_get__14classENEMY_MANFi(void *, int);
extern "C" void enemy_set_by_file(void *, int);
extern "C" void Se_kill__FUiUi(unsigned int, unsigned int);
extern "C" void parts_disp_auto(void *);
extern "C" void parts_disp_off(void *, int);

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

static inline void water_se(unsigned int mode)
{
    DAT_00547220[0] = 15000.0f;
    DAT_00547220[1] = 3000.0f;
    DAT_00547220[2] = 7200.0f;
    DAT_00547220[3] = 1.0f;
    se_call(0x2050c00, 1301, DAT_00547220, mode, 0, 0);
}

static inline void bgse(int rno)
{
    if (bgse_timer == 0) {
        se_call(0x40c00, 1297, 0, 0, 0, 0);
        bgse_timer = 300;
    }
    bgse_timer--;
    if (bgse_timer2 == 0) {
        se_call(0x60c00, 1298, 0, 0, 0, 0);
        bgse_timer2 = 600;
    }
    bgse_timer2--;
    {
        float fire_pos[4] __attribute__((aligned(16))) = {13840.0f, 0.0f, 19200.0f, 1.0f};
        switch (rno) {
        case 0:
            se_call(0x100c00, 1296, fire_pos, 0, 0, 0);
            break;
        case 1:
            se_call(0x100c00, 1296, fire_pos, 4, 0, 0);
            break;
        }
    }
}

static inline void route_set(unsigned char on)
{
    void *pMap;
    ROUTE_AREA_INFO *pInfo;
    unsigned int no;

    pMap = local_map_info_get(DAT_00526f20, -1);
    if (pMap) {
        for (no = 24; (int)no < 105; no++) {
            pInfo = local_route_area_info_get(DAT_00526f20, pMap, no);
            if (pInfo) {
                pInfo->m6 = on;
            }
        }
    }
}

void area051_prog(classAREA *pArea, int rno)
{
    int i;
    int j;
    ACT_ATR_PARAM *ptr;

    if (rno == 0) {
        DAT_005558d0 = 1;
        Kill_floor_set__FPfPfi(kill_pos, kill_size, 0);
        switch (DAT_004be2e0) {
        case 2:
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
            unit_set_area_by_file(DAT_004e7ce0, 1, -1, 1);
            water_se(0);
            Virtual_wall_set__Fifffsfffi(2, 13550.0f, 0.0f, 18700.0f, 256, 200.0f, 1000.0f, 50.0f, 162);
            route_set(1);
            if (DAT_00552505 < 18) {
                DAT_00552504 = 0;
                DAT_00552505 = 18;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 18) {
                if (DAT_00552504 < 0) {
                    DAT_00552504 = 0;
                    FLAG[1] &= ~0x2000000;
                }
            }
            Torch_SE_Controler_051__Fi(rno);
            bgse(rno);
            break;
        case 3:
            break;
        case 4:
            if ((ptr = data_get(DAT_004e8080, 9, 2, 1))) ptr->mFlag |= 2;
            if ((ptr = data_get(DAT_004e8080, 9, 2, 2))) ptr->mFlag |= 2;
            unit_set_area_by_file(DAT_004e7ce0, 2, -1, 1);
            pArea->m8 = 45;
            water_se(0);
            Torch_SE_Controler_051__Fi(rno);
            bgse(rno);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 2:
            switch (DAT_004ea0d0) {
            case 0:
                if (act_atr_check(DAT_004e8080, 0, 5, 1, 255)) {
                    queue__12classMESSAGEFsUcUi(DAT_004f0830, 15, DAT_0055140f ? 4 : 1, 0);
                }
                if (scene_die_cnt_get__14classENEMY_MANFi(DAT_004e7ce0, 1) ==
                    scene_set_num_get__14classENEMY_MANFi(DAT_004e7ce0, 1)) {
                    if ((ptr = data_get(DAT_004e8080, 5, 1, 255))) ptr->mFlag |= 2;
                    FLAG[5] |= 4;
                    enemy_set_by_file(DAT_004e7ce0, 3);
                    route_set(0);
                    DAT_004ea0d0++;
                }
                break;
            case 1:
                if (act_atr_check(DAT_004e8080, 0, 5, 0, 255)) {
                    Se_kill__FUiUi(0x2050c00, 1301);
                    DAT_004ea0d0++;
                    DAT_004be2ec = 81;
                    DAT_004be2f6 = 2;
                    DAT_004be2e6 = 4;
                    DAT_004ea16c |= 0x8000;
                }
                break;
            }
            water_se(4);
            Torch_SE_Controler_051__Fi(rno);
            bgse(rno);
            break;
        case 4:
            if (pArea->m0 == 0) {
                if (--pArea->m8 == 0) {
                    if (!(FLAG[1] & 0x8000)) {
                        set__12classMESSAGEFsUcUi(DAT_004f0830, 6, 255, 0);
                        FLAG[1] |= 0x8000;
                    }
                    pArea->m0++;
                }
            }
            water_se(4);
            Torch_SE_Controler_051__Fi(rno);
            bgse(rno);
            break;
        }
    }
    {
        void *model[2];
        float x, y, z;
        unsigned short time;
        unsigned short no;
        PARTS_TBL *pTbl;

        model[0] = DAT_004c45d0;
        model[1] = DAT_004c67f0;
        time = DAT_004c8b62 & 0xfff;
        x = DAT_004e6e60->pos[0];
        y = DAT_004e6e60->pos[1];
        z = DAT_004e6e60->pos[2];
        parts_disp_auto(model[0]);
        parts_disp_auto(model[1]);
        pTbl = DAT_00465670;
        for (no = 0; no < 56; no++, pTbl++) {
            unsigned short flag = pTbl->flag & 0x3f00;

            if ((flag & 0x100) && !(z <= pTbl->val)) continue;
            if ((flag & 0x200) && z < pTbl->val) continue;
            if ((flag & 0x400) && !(y <= pTbl->val)) continue;
            if ((flag & 0x800) && y < pTbl->val) continue;
            if ((flag & 0x1000) && !(x <= pTbl->val)) continue;
            if ((flag & 0x2000) && x < pTbl->val) continue;
            if ((pTbl->flag & 3) == 1) {
                if (time < pTbl->min) continue;
                if (pTbl->max < time) continue;
            } else if ((pTbl->flag & 3) == 2) {
                if (pTbl->min < time && time < pTbl->max) continue;
            }
            parts_disp_off(model[pTbl->model], pTbl->parts);
        }
    }
}

#endif
