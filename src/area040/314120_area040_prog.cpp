// Recovered from area040.cpp: area040_prog at 0x314120, 2132 bytes.
// area040_prog: area 040 script

// area040_prog at 0x314120, 2132 bytes. Area 040 script (template: area042_prog).

#ifndef RECOVERED_AREA040_PROG_CPP
#define RECOVERED_AREA040_PROG_CPP

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classACT_ATR;
class classMESSAGE;
class classCOLOSSEUM;
class classSCENARIO;
class classWORK_MAN;
class classPLAYER;

class classAREA {
public:
    unsigned char mMode;            // +0x0
    unsigned char _pad_1[0x3a];
    unsigned char mProg_on;         // +0x3b
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0xe];
    short mUnit;                    // +0xe
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x696];
    unsigned char mItem_no;         // +0x696
};

struct WORK_LIST {
    WORK_LIST *pNext;               // +0x0
    classCHARACTER *pWork;          // +0x4
};

extern "C" {
ACT_ATR_PARAM *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char,
                             unsigned char);
ACT_ATR_PARAM *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
int queue(classMESSAGE *, short, unsigned char, unsigned int);
void queue_update(classMESSAGE *, int, int);
void unit_call(classENEMY_MAN *, int, int, int);
void battle_ctrl_set(classCOLOSSEUM *, int);
void battle_ctrl(classCOLOSSEUM *);
int item_check(classSCENARIO *, int, unsigned int);
classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
int check_execute(classCHARACTER *, classPLAYER *, unsigned char, unsigned char, unsigned short);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_040(int);
void NPC_Gauge_on(unsigned char);
void NPC_Gauge_off(void);
signed char Get_Npc_situation(unsigned char, unsigned char, unsigned int, unsigned char);
void Item_mess_queue(unsigned int, int, int);
void Call_Keyopen_SE(void);
}

extern classAREA Area;
extern classACT_ATR DAT_004e8080;
extern classENEMY_MAN DAT_004e7ce0;
extern classCOLOSSEUM DAT_0055f830;
extern classWORK_MAN DAT_004e69e0;
extern classSCENARIO DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern short DAT_004be2e0;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned short DAT_004be338;
extern unsigned int DAT_004ea16c;
extern int Weapon_man;
extern unsigned int DAT_00552230;
extern volatile unsigned int DAT_00552234;
extern unsigned int DAT_00552244;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned char DAT_0055140f;
extern short DAT_004f5742;
extern WORK_LIST *DAT_004e6a00;
extern unsigned char DAT_004b1e14 __attribute__((section(".sdata")));

// The player character kind is bits 4..7 of the save word.
static inline int pl_item_lv(void)
{
    int kind = (DAT_004be338 >> 4) & 0xf;
    bool main = true;

    if (kind != 0 && kind != 3) {
        main = false;
    }
    return main ? 0 : (kind == 1 ? 1 : 2);
}

static inline int pl_item_lv2(void)
{
    bool main = true;
    int kind = (DAT_004be338 >> 4) & 0xf;

    if (kind != 0 && kind != 3) {
        main = false;
    }
    return main ? 0 : (kind == 1 ? 1 : 2);
}

void area040_prog(classAREA *pArea, int rno)
{
    ACT_ATR_PARAM *ptr;
    signed char npc_state;
    classPLAYER *pPl;
    WORK_LIST *pList;

    if (rno == 0) {
        pArea->mProg_on = 1;
        switch (DAT_004be2e0) {
        case 2:
            DAT_00552230 |= 0x2000000;
            if ((ptr = data_get(&DAT_004e8080, 5, 4, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            if (DAT_00552244 & 0x20) {
                if ((ptr = data_get(&DAT_004e8080, 5, 2, 255)) != 0) {
                    ptr->mFlag |= 2;
                }
            }
            if (DAT_00552505 < 21) {
                DAT_00552504 = 0;
                DAT_00552505 = 21;
                DAT_00552234 &= ~0x00100000;
                DAT_00552234 &= ~0x00200000;
                DAT_00552234 &= ~0x00400000;
                DAT_00552234 &= ~0x00800000;
                DAT_00552234 &= ~0x01000000;
                DAT_00552234 &= ~0x02000000;
            } else if (DAT_00552505 == 21 && DAT_00552504 < 0) {
                DAT_00552504 = 0;
                DAT_00552234 &= ~0x02000000;
            }
            se_call(0x220c00, 1025, 0, 0, 0, 0);
            Torch_SE_Controler_040(rno);
            DAT_004b1e14 = 1;
            break;
        case 3:
            NPC_Gauge_on(1);
            if ((ptr = data_get(&DAT_004e8080, 9, 0, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            if ((ptr = data_get(&DAT_004e8080, 5, 2, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            switch (DAT_004be2f4) {
            case 1:
                unit_call(&DAT_004e7ce0, 4, 65, 0);
                break;
            }
            battle_ctrl_set(&DAT_0055f830, 6);
            DAT_004e7ce0.mUnit = -1;
            Weapon_man = 1;
            se_call(0x220c00, 1025, 0, 0, 0, 0);
            Torch_SE_Controler_040(rno);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            break;
        case 2:
            switch (Area.mMode) {
            case 0:
                if (DAT_00552244 & 0x40) {
                    Area.mMode = 4;
                } else {
                    Area.mMode = 1;
                }
                break;
            case 1:
                if (item_check(&DAT_00551c00, pl_item_lv(), 21) != 0) {
                    Area.mMode = 2;
                }
                if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255) != 0) {
                    queue_update(&DAT_004f0830, -1, 255);
                    queue(&DAT_004f0830, 726, DAT_0055140f ? 3 : 0, 2);
                    queue(&DAT_004f0830, 21, DAT_0055140f ? 3 : 0, 2);
                    queue(&DAT_004f0830, 727, DAT_0055140f ? 3 : 0, 0);
                }
                break;
            case 2:
                if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255) != 0) {
                    DAT_00552244 |= 0x40;
                    queue_update(&DAT_004f0830, -1, 255);
                    Item_mess_queue(21, 1, 1);
                    Call_Keyopen_SE();
                    Area.mMode = 3;
                }
                break;
            case 3:
                if (DAT_004f5742 == 0) {
                    area_jump_req_set(&Area, 1, 65, 0, 255);
                    Area.mMode = 4;
                }
                break;
            case 4:
            default:
                if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255) != 0) {
                    area_jump_req_set(&Area, 1, 65, 0, 255);
                }
                break;
            }
            if (act_atr_check(&DAT_004e8080, 0, 5, 2, 255) != 0) {
                queue(&DAT_004f0830, 13, DAT_0055140f ? 4 : 1, 0);
                if ((ptr = data_get(&DAT_004e8080, 5, 2, 255)) != 0) {
                    ptr->mFlag |= 2;
                }
                DAT_00552244 |= 0x20;
            }
            Torch_SE_Controler_040(rno);
            if (DAT_004b1e14) {
                if (item_check(&DAT_00551c00, pl_item_lv2(), 21) != 0) {
                    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
                    for (pList = DAT_004e6a00; pList != 0; pList = pList->pNext) {
                        if (pList->pWork->mItem_no == 21) {
                            check_execute(pList->pWork, pPl, 2, 1, 0);
                            DAT_004b1e14 = 0;
                            break;
                        }
                    }
                }
            }
            break;
        case 3:
            battle_ctrl(&DAT_0055f830);
            npc_state = Get_Npc_situation(2, 245, 500, 255);
            if (npc_state == -1) {
                DAT_004ea16c |= 0x800;
                DAT_004be2f8 = 2;
                DAT_004be2f9 = 6;
                DAT_004be2fa = 3;
            }
            if (act_atr_check(&DAT_004e8080, 0, 5, 4, 255) != 0) {
                if (npc_state == 1) {
                    area_jump_req_set(&Area, 1, 69, 0, 255);
                    NPC_Gauge_off();
                } else {
                    queue(&DAT_004f0830, 15, 255, 0);
                }
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255) != 0) {
                area_jump_req_set(&Area, 1, 65, 0, 255);
            }
            Torch_SE_Controler_040(rno);
            break;
        }
    }
}

#endif
