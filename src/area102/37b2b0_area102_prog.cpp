// Recovered from area102.cpp: area102_prog at 0x37b2b0, 1792 bytes.
// group3 clean C

#ifndef RECOVERED_AREA102_PROG_CPP
#define RECOVERED_AREA102_PROG_CPP

// area102_prog at 0x37b2b0, 1792 bytes (area102.cpp).
// Area 102 (the colosseum). Entering the area blocks the escape route and,
// per scene, sets up the enemy objects, the battle and the NPC gauge. While
// running, scene 0 waits for the exit, scene 1 counts down to the gate,
// and scene 2 waits for the battle to end before opening the arena. In
// scenes 0 and 2 losing the NPC fails the area, and winning the battle
// clears every player's weapons and jumps to the next area.

class classAREA {
public:
    unsigned char m0;               // +0x0
    char _pad1[7];
    short m8;                       // +0x8
    char _padA[0x3b - 0xa];
    unsigned char m3b;              // +0x3b
    int area_jump_req_set(unsigned char type, unsigned short no, unsigned char pos,
                          unsigned char fade);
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
};

class classACT_ATR {
public:
    void *act_atr_check(unsigned char a0, unsigned char a1, unsigned char a2,
                        unsigned char a3);
};

class classWORLD_ROUTE {
public:
    void area_escape_disable(int no, unsigned char *tbl);
    void area_rect_suspend_set(int mode, int no, float *pMin, float *pMax);
};

class classENEMY_MAN {
public:
    void om_set_by_file(int no);
};

struct COLOSSEUM_INFO;

class classCOLOSSEUM {
public:
    void area_init(COLOSSEUM_INFO *pInfo, int mode);
    int all_die_check(int no);
    int move(int mode);
};

struct EMPLOT_INDICATE_AREA_WORK;

class classENEMY_PLOT {
public:
    EMPLOT_INDICATE_AREA_WORK *free_indicate_area_get(int a, int no);
    void *indicate_area_model_get(EMPLOT_INDICATE_AREA_WORK *pWork, int a, int b);
};

extern BACKUP_TABLE DAT_004be200;
extern GAME_FLAG DAT_00552230;
#define FLAG (DAT_00552230.mFlag)

extern classACT_ATR DAT_004e8080;
extern classWORLD_ROUTE DAT_00526f50;
extern classENEMY_MAN DAT_004e7ce0;
extern classCOLOSSEUM DAT_0055f830;
extern classENEMY_PLOT DAT_00556a10;
extern COLOSSEUM_INFO DAT_00473700;
extern unsigned char DAT_004b1698[] __attribute__((section(".sdata")));
extern float DAT_00473730[];
extern float DAT_00473740[];
extern float DAT_00473750[];
extern float DAT_00473760[];
extern float DAT_00473770[];
extern float DAT_00473780[];
extern float DAT_00473790[];
extern float DAT_004737a0[];
extern float DAT_004767f0[];
extern short DAT_004be2e0;
extern unsigned char DAT_004be2f5;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned char DAT_004be2fc;
extern short DAT_004be55a;
extern unsigned char DAT_004e7e9f;
extern unsigned char DAT_004e7ea0;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_00552548;
extern int DAT_005558d0;
extern unsigned char DAT_0055f8e7;
extern float *DAT_0055f8ec;
extern short DAT_0055f8f4;

void NPC_Gauge_on(unsigned char no);
void NPC_Gauge_off(void);
signed char Get_Npc_situation(unsigned char kind, unsigned char no, unsigned int dist,
                              unsigned char flag);
void RoundEdge_SE_Controler_102(int rno);
void Torch_SE_Controler_102(int rno);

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

void area102_prog(classAREA *pArea, int rno)
{
    EMPLOT_INDICATE_AREA_WORK *pWork0;
    EMPLOT_INDICATE_AREA_WORK *pWork1;
    int i;
    int j;

    if (rno == 0) {
        pArea->m3b = 1;
        DAT_00526f50.area_escape_disable(-1, DAT_004b1698);
        DAT_005558d0 = 1;
        switch (DAT_004be2e0) {
        case 0:
            FLAG[2] &= ~0x400;
            FLAG[2] &= ~0x40;
            FLAG[3] &= ~0x4;
            FLAG[3] &= ~0x8;
            FLAG[3] &= ~0x10;
            FLAG[3] &= ~0x20;
            DAT_004e7ce0.om_set_by_file(1);
            DAT_004e7ce0.om_set_by_file(3);
            DAT_0055f830.area_init(&DAT_00473700, 1);
            DAT_0055f8f4 = 0;
            DAT_0055f8e7 = 0;
            DAT_004e7e9f = 2;
            DAT_004e7ea0 = 2;
            NPC_Gauge_on(2);
            RoundEdge_SE_Controler_102(rno);
            Torch_SE_Controler_102(rno);
            break;
        case 1:
            DAT_004e7ce0.om_set_by_file(1);
            pArea->m8 = 12;
            break;
        case 2:
            pArea->m8 = 600;
            DAT_00526f50.area_rect_suspend_set(1, -1, DAT_00473730, DAT_00473740);
            DAT_00526f50.area_rect_suspend_set(1, -1, DAT_00473750, DAT_00473760);
            DAT_00526f50.area_rect_suspend_set(0, -1, DAT_00473770, DAT_00473780);
            DAT_00526f50.area_rect_suspend_set(0, -1, DAT_00473790, DAT_004737a0);
            DAT_004e7ce0.om_set_by_file(2);
            DAT_00552548 |= 1;
            FLAG[2] &= ~0x400;
            NPC_Gauge_on(2);
            DAT_0055f8e7 = 0;
            DAT_0055f8ec = DAT_004767f0;
            DAT_0055f8f4 = 1;
            RoundEdge_SE_Controler_102(rno);
            Torch_SE_Controler_102(rno);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            if (DAT_004e8080.act_atr_check(0, 5, 0, 255) && (FLAG[3] & 4)) {
                DAT_004be2f5 = 255;
                DAT_004ea16c |= 0x8000;
                return;
            }
            RoundEdge_SE_Controler_102(rno);
            Torch_SE_Controler_102(rno);
            break;
        case 1:
            if (pArea->m0 == 0) {
                if (--pArea->m8 == 0) {
                    pArea->m0++;
                    FLAG[2] |= 0x400;
                }
            }
            break;
        case 2:
            if (pArea->m0 == 0) {
                if (DAT_0055f830.all_die_check(3) == 0) {
                    if (pArea->m8 != 0) {
                        pArea->m8--;
                    } else {
                        pWork0 = DAT_00556a10.free_indicate_area_get(0, 240);
                        pWork1 = DAT_00556a10.free_indicate_area_get(0, 241);
                        if (DAT_00556a10.indicate_area_model_get(pWork0, 2, -1) == 0 &&
                            DAT_00556a10.indicate_area_model_get(pWork1, 2, -1) == 0) {
                            goto open;
                        }
                    }
                } else {
                open:
                    pArea->m0++;
                    FLAG[2] |= 0x40;
                    DAT_00526f50.area_rect_suspend_set(0, -1, DAT_00473730, DAT_00473740);
                    DAT_00526f50.area_rect_suspend_set(0, -1, DAT_00473750, DAT_00473760);
                    DAT_0055f8f4 = 0;
                    DAT_0055f8ec = DAT_004767f0;
                    DAT_0055f8e7 = 0;
                }
            } else if (!(DAT_00552548 & 2) && DAT_004e8080.act_atr_check(0, 5, 1, 255)) {
                DAT_00552548 |= 2;
            }
            RoundEdge_SE_Controler_102(rno);
            Torch_SE_Controler_102(rno);
            break;
        }
        if (DAT_004be2e0 == 0 || DAT_004be2e0 == 2) {
            if (Get_Npc_situation(1, 17, 500, 255) == -1) {
                DAT_004ea16c |= 0x800;
                DAT_004be2f8 = 2;
                DAT_004be2f9 = 14;
                DAT_004be2fa = 3;
            } else if ((signed char)DAT_0055f830.move(0)) {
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
                pArea->area_jump_req_set(4, 7, 7, 255);
                NPC_Gauge_off();
            }
        }
    }
}

#endif
