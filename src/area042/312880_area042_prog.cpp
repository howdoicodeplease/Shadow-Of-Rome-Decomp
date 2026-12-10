// Recovered from area042.cpp: area042_prog at 0x312880, 1476 bytes.
// area 042 script

// Recovered from area042.cpp: area042_prog at 0x312880, 1476 bytes.
// Area 042 script (the prison). Starting the area sets the area mode, opens
// or closes the cell door action and enables the exit, plays sound 1056 and
// starts the torch sounds. In the second scenario it also shows the NPC
// gauge, calls the guard unit (by route), starts battle mode 6 and drops item
// 26 by its holder when the player does not have it yet. Each frame the
// three exits jump to areas 067/065; in the second scenario they only open
// once the NPC is with the player (otherwise message 15), and the area's
// flags are set when the NPC is lost.

#ifndef RECOVERED_AREA042_PROG_CPP
#define RECOVERED_AREA042_PROG_CPP

#include "include/vu0.h"

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *act_atr_check(unsigned char a0, unsigned char a1, unsigned char a2,
                                 unsigned char a3);
    ACT_ATR_PARAM *data_get(unsigned char a0, unsigned char a1, unsigned char a2);
};

class classAREA {
public:
    unsigned char mMode;            // +0x0
    int area_jump_req_set(unsigned char type, unsigned short no, unsigned char pos,
                          unsigned char fade);
};

class classMESSAGE {
public:
    int queue(short no, unsigned char pri, unsigned int flag);
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0xe];
    short mUnit;                    // +0xe
    void unit_call(int type, int no, int route);
};

class classCOLOSSEUM {
public:
    void battle_ctrl_set(int mode);
    void battle_ctrl(void);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x382];
    short mLife;                    // +0x382
    unsigned char _pad_384[0xc];
    sceVu0FVECTOR mPos;             // +0x390
};

class classWORK_MAN {
public:
    classOBJ_MODEL *set_no_work_get(int type, unsigned int no);
};

class classSCENARIO {
public:
    int item_check(unsigned char lv, unsigned int no);
};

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
extern int DAT_005558d0;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg,
             signed char Par0, unsigned char Par1);
void Torch_SE_Controler_042(int rno);
void Prisoner_voice_control(void);
void NPC_Gauge_on(unsigned char no);
signed char Get_Npc_situation(unsigned char kind, unsigned char no, unsigned int dist,
                              unsigned char flag);
classOBJ_MODEL *Item_obj_set(unsigned int no, float *pos, int flag);

// The player character kind is bits 4..7 of the save word.
static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(void)
{
    int lv;

    if (pl_kind_is_main()) {
        return 0;
    }
    if (((DAT_004be338 >> 4) & 0xf) == 1) {
        lv = 1;
    } else {
        lv = 2;
    }
    return lv;
}

void area042_prog(classAREA *pArea, int rno)
{
    ACT_ATR_PARAM *test_ptr;
    ACT_ATR_PARAM *ptr;
    signed char npc_state;
    classOBJ_MODEL *pObj;
    sceVu0FVECTOR pos;

    test_ptr = DAT_004e8080.data_get(3, 1, 255);
    if (rno == 0) {
        switch (DAT_004be2e0) {
        case 0:
            Area.mMode = 3;
            if ((ptr = DAT_004e8080.data_get(3, 1, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            if ((ptr = DAT_004e8080.data_get(5, 0, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            se_call(0x220c00, 1056, 0, 0, 0, 0);
            Torch_SE_Controler_042(rno);
            break;
        case 1:
            Area.mMode = 3;
            if ((ptr = DAT_004e8080.data_get(3, 1, 255)) != 0) {
                ptr->mFlag &= ~2;
            }
            if ((ptr = DAT_004e8080.data_get(5, 0, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            NPC_Gauge_on(1);
            switch (DAT_004be2f4) {
            case 0:
                DAT_004e7ce0.unit_call(4, 65, 1);
                break;
            case 1:
                DAT_004e7ce0.unit_call(4, 67, 0);
                break;
            }
            DAT_0055f830.battle_ctrl_set(6);
            DAT_004e7ce0.mUnit = -1;
            DAT_005558d0 = 1;
            pObj = DAT_004e69e0.set_no_work_get(2, 8);
            if (pObj != 0) {
                if (DAT_00551c00.item_check(pl_item_lv(), 26) == 0) {
                    if (pObj->mLife < 0) {
                        sceVu0CopyVector(pos, pObj->mPos);
                        pos[1] += 10.0f;
                        Item_obj_set(26, pos, 0);
                    }
                }
            }
            se_call(0x220c00, 1056, 0, 0, 0, 0);
            Torch_SE_Controler_042(rno);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            if (DAT_004e8080.act_atr_check(0, 5, 5, 255) != 0) {
                Area.area_jump_req_set(1, 67, 1, 255);
            }
            if (DAT_004e8080.act_atr_check(0, 5, 6, 255) != 0) {
                Area.area_jump_req_set(1, 67, 0, 255);
            }
            if (DAT_004e8080.act_atr_check(0, 5, 7, 255) != 0) {
                Area.area_jump_req_set(1, 65, 1, 255);
            }
            Prisoner_voice_control();
            Torch_SE_Controler_042(rno);
            break;
        case 1:
            DAT_0055f830.battle_ctrl();
            npc_state = Get_Npc_situation(2, 245, 500, 255);
            if (npc_state == -1) {
                DAT_004ea16c |= 0x800;
                DAT_004be2f8 = 2;
                DAT_004be2f9 = 6;
                DAT_004be2fa = 3;
            }
            if (DAT_004e8080.act_atr_check(0, 5, 5, 255) != 0) {
                if (npc_state == 1) {
                    Area.area_jump_req_set(1, 67, 1, 255);
                } else {
                    DAT_004f0830.queue(15, 255, 0);
                }
            }
            if (DAT_004e8080.act_atr_check(0, 5, 6, 255) != 0) {
                if (npc_state == 1) {
                    Area.area_jump_req_set(1, 67, 0, 255);
                } else {
                    DAT_004f0830.queue(15, 255, 0);
                }
            }
            if (DAT_004e8080.act_atr_check(0, 5, 7, 255) != 0) {
                if (npc_state == 1) {
                    Area.area_jump_req_set(1, 65, 1, 255);
                } else {
                    DAT_004f0830.queue(15, 255, 0);
                }
            }
            Torch_SE_Controler_042(rno);
            break;
        }
    }
}

#endif
