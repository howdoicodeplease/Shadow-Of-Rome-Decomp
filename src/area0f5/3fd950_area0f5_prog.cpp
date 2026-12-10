// Recovered from area0f5.cpp: area0f5_prog at 0x3fd950, 3168 bytes.
// area0f5_prog: colosseum 0f5 round script; flag_on inline, if-chain for sub mode

// area0f5_prog at 0x3fd950, 3168 bytes. Colosseum area 0f5 script.

#ifndef RECOVERED_AREA0F5_PROG_CPP
#define RECOVERED_AREA0F5_PROG_CPP

#include "include/vu0.h"

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classACT_ATR;
class classAUDIENCE;
class classCOLOSSEUM;
class classENEMY_MAN;
class classSAVEDATA;
class classWORK_MAN;
struct COLOSSEUM_INFO;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition;       // +0x30
};

class classAREA {
public:
    unsigned char mMode;            // +0x0
    unsigned char mSub;             // +0x1
    unsigned char _pad_2[8];
    short mTimer;                   // +0xa
    unsigned char _pad_c[4];
    unsigned char mCount;           // +0x10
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

extern BACKUP_TABLE DAT_004be200;
extern unsigned short DAT_004b2030 __attribute__((section(".sdata")));
extern classAUDIENCE DAT_004fe920;
extern classSAVEDATA DAT_00551c00;
extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_00494df0;
extern classENEMY_MAN DAT_004e7ce0;
extern classACT_ATR DAT_004e8080;
extern classWORK_MAN DAT_004e69e0;
extern unsigned int DAT_00552230[];
extern volatile unsigned int DAT_00552548;
extern unsigned int DAT_0053e304;
extern unsigned int DAT_004ea16c;
extern int DAT_005558d0;
extern unsigned char DAT_00551402;
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned char DAT_004be319;
extern unsigned char DAT_004be2fc;
extern int DAT_004be320;
extern int DAT_004be324;
extern short DAT_004be55a;
extern signed char DAT_0055f84a;
extern unsigned char DAT_00552656;
extern int DAT_00552660;
extern int DAT_00552664;

extern "C" int salvo_area_check(classAUDIENCE *, unsigned short, unsigned char);
extern "C" void pl_body_reset(classSAVEDATA *);
extern "C" void init(classCOLOSSEUM *);
extern "C" void area_init(classCOLOSSEUM *, COLOSSEUM_INFO *, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void Torch_SE_Controler_0F5(int);
extern "C" void RoundEdge_SE_Controler_0f5(int);
extern "C" void append_set_reset(classENEMY_MAN *);
extern "C" ACT_ATR_PARAM * data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" int move(classCOLOSSEUM *, int);
extern "C" void Colosseum_Ext_Cockpit(unsigned char, unsigned int, unsigned int, unsigned int);
extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int scene_kill_cnt_get(classENEMY_MAN *, int);
extern "C" int scene_die_cnt_get(classENEMY_MAN *, int);
extern "C" classOBJ_MODEL * file_set_no_work_get(classWORK_MAN *, int, int, unsigned int);
extern "C" void area0f5_event_check(classAREA *, int);
extern "C" unsigned char omake_rank_check(classAUDIENCE *, unsigned short, int);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);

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

static inline void flag_on(unsigned int no)
{
    DAT_00552230[no >> 5] |= 1 << (no & 0x1f);
}

void area0f5_prog(classAREA * pArea, int rno)
{
    int ret;
    sceVu0FVECTOR se_pos;
    int i;
    int j;
    ACT_ATR_PARAM * ptr;
    classOBJ_MODEL * pObj;
    PL_CMN_DATA * pCmn;
    int n;

    se_pos[0] = 8798.0f;
    se_pos[1] = 262.0f;
    se_pos[2] = 7280.0f;
    se_pos[3] = 1.0f;

    if (rno == 0) {
        DAT_005558d0 = 1;
        if (DAT_004be2e0 == 0) {
            if (DAT_00551402 == 2) {
                DAT_004be320 = salvo_area_check(&DAT_004fe920, DAT_004be2e8, 5) * 50;
            } else {
                DAT_004be320 = salvo_area_check(&DAT_004fe920, DAT_004be2e8, 5) * 60;
            }
            DAT_004be324 = 0;
        }
        switch (DAT_004be2e0) {
        case 0:
            DAT_00552230[0] &= ~0x2000000;
            pl_body_reset(&DAT_00551c00);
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
            init(&DAT_0055f830);
            area_init(&DAT_0055f830, &DAT_00494df0, 1);
            DAT_004b2030 = 0;
            DAT_00552548 |= 1;
            DAT_00552548 |= 2;
            se_call(0x500c00, 3920, 0, 0, 0, 0);
            Torch_SE_Controler_0F5(rno);
            RoundEdge_SE_Controler_0f5(rno);
            break;
        case 2:
        case 6:
        case 10:
        case 14:
            append_set_reset(&DAT_004e7ce0);
            break;
        case 4:
            append_set_reset(&DAT_004e7ce0);
            if (DAT_004b2030 & 1) {
                flag_on(70);
                DAT_004b2030 |= 1;
                if ((ptr = data_get(&DAT_004e8080, 2, 1, 1))) ptr->mFlag &= ~2;
            }
            break;
        case 8:
            append_set_reset(&DAT_004e7ce0);
            if (DAT_004b2030 & 2) {
                flag_on(71);
                DAT_004b2030 |= 2;
                if ((ptr = data_get(&DAT_004e8080, 2, 1, 2))) ptr->mFlag &= ~2;
            }
            break;
        case 12:
            append_set_reset(&DAT_004e7ce0);
            if (DAT_004b2030 & 4) {
                flag_on(72);
                DAT_004b2030 |= 4;
                if ((ptr = data_get(&DAT_004e8080, 2, 1, 3))) ptr->mFlag &= ~2;
            }
            break;
        case 16:
            append_set_reset(&DAT_004e7ce0);
            if (DAT_004b2030 & 8) {
                flag_on(73);
                DAT_004b2030 |= 8;
                if ((ptr = data_get(&DAT_004e8080, 2, 1, 4))) ptr->mFlag &= ~2;
            }
            se_call(0x8020c00, 3920, se_pos, 0, 0, 0);
            break;
        case 1:
            if ((ptr = data_get(&DAT_004e8080, 2, 1, 1))) ptr->mFlag |= 2;
            DAT_0053e304 |= 0x8000;
            RoundEdge_SE_Controler_0f5(rno);
            break;
        case 5:
            if ((ptr = data_get(&DAT_004e8080, 2, 1, 2))) ptr->mFlag |= 2;
            DAT_0053e304 |= 0x8000;
            RoundEdge_SE_Controler_0f5(rno);
            break;
        case 9:
            if ((ptr = data_get(&DAT_004e8080, 2, 1, 3))) ptr->mFlag |= 2;
            DAT_0053e304 |= 0x8000;
            RoundEdge_SE_Controler_0f5(rno);
            break;
        case 13:
            if ((ptr = data_get(&DAT_004e8080, 2, 1, 4))) ptr->mFlag |= 2;
            DAT_0053e304 |= 0x8000;
            RoundEdge_SE_Controler_0f5(rno);
            break;
        case 3:
        case 7:
        case 11:
        case 15:
            DAT_0053e304 |= 0x8000;
            RoundEdge_SE_Controler_0f5(rno);
            break;
        }
        pArea->mMode = 0;
        pArea->mSub = 0;
        pArea->mTimer = 0;
        return;
    }

    ret = move(&DAT_0055f830, 0);
    Colosseum_Ext_Cockpit(0, DAT_004be320, 3539, 0);
    if (pArea->mMode == 0) {
        if (DAT_004be320 == 0) {
            pArea->mMode++;
            pArea->mSub = 0;
            DAT_004be319 = 0;
            return;
        }
        if (act_atr_check(&DAT_004e8080, 0, 5, 4, 255)) {
            pArea->mMode++;
            pArea->mSub = 0;
            DAT_004be319 = 1;
            return;
        }
        switch (DAT_004be2e0) {
        case 1:
        case 5:
        case 9:
        case 13:
            if (pArea->mSub == 0) {
                if (++pArea->mTimer == 20) {
                    pArea->mSub++;
                    pArea->mTimer = 0;
                    flag_on((DAT_004be2e0 - 1) / 4 + 74);
                    DAT_0053e304 &= ~0x8000;
                }
            }
            Torch_SE_Controler_0F5(rno);
            RoundEdge_SE_Controler_0f5(rno);
            break;
        case 3:
        case 7:
        case 11:
        case 15:
            if (pArea->mSub == 0) {
                if (++pArea->mTimer == 50) {
                    pArea->mSub++;
                    pArea->mTimer = 0;
                    flag_on((DAT_004be2e0 - 3) / 4 + 148);
                    DAT_0053e304 &= ~0x8000;
                }
            }
            Torch_SE_Controler_0F5(rno);
            RoundEdge_SE_Controler_0f5(rno);
            break;
        case 2:
        case 4:
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
        case 16:
            if (!pArea->mSub) {
                pArea->mSub++;
            } else if (pArea->mSub == 1) {
                pArea->mSub++;
                pArea->mCount = scene_kill_cnt_get(&DAT_004e7ce0, 1);
            } else if (pArea->mSub == 2) {
                if (pArea->mCount != scene_die_cnt_get(&DAT_004e7ce0, 1)) {
                    DAT_004b2030 |= (unsigned short)(1 << ((DAT_004be2e0 - 2) / 4));
                    pArea->mSub++;
                    pArea->mTimer = 30;
                }
            } else if (pArea->mSub == 3) {
                if (pArea->mCount != scene_kill_cnt_get(&DAT_004e7ce0, 1)) {
                    if (--pArea->mTimer == 0) {
                        pArea->mSub++;
                        n = (DAT_004be2e0 - 2) / 4;
                        flag_on(n + 70);
                        if ((ptr = data_get(&DAT_004e8080, 2, 1, n + 1))) ptr->mFlag &= ~2;
                    }
                }
            }
            se_call(0x8020c00, 3920, se_pos, 4, 0, 0);
        case 0:
            if (!(DAT_004ea16c & 4)) {
                DAT_004be320--;
                DAT_004be324++;
                Torch_SE_Controler_0F5(rno);
                RoundEdge_SE_Controler_0f5(rno);
                if ((pObj = file_set_no_work_get(&DAT_004e69e0, 2, 1, 4)) && (pObj->mCondition & 0x400000000UL)) {
                    DAT_00552548 &= ~1;
                }
                if ((pObj = file_set_no_work_get(&DAT_004e69e0, 2, 1, 13)) && (pObj->mCondition & 0x400000000UL)) {
                    DAT_00552548 &= ~2;
                }
            }
            break;
        }
        if (!(DAT_004ea16c & 0x40000000)) {
            area0f5_event_check(pArea, 0);
            area0f5_event_check(pArea, 1);
            area0f5_event_check(pArea, 2);
            area0f5_event_check(pArea, 3);
        }
    } else if (pArea->mSub == 0) {
        pArea->mSub++;
        if (DAT_004be319 == 1) {
            DAT_0055f84a = 1;
        } else {
            DAT_0055f84a = -1;
        }
    } else if (ret) {
        if (DAT_004be319 == 1) {
            DAT_00552656 = omake_rank_check(&DAT_004fe920, DAT_004be2e8, DAT_004be320);
            DAT_00552660 = 0;
            DAT_00552664 = 0;
            area_jump_req_set(pArea, 4, 7, 37, 255);
        } else {
            DAT_004be2fa = 1;
            DAT_004be2f8 = 13;
            DAT_004ea16c |= 0x800;
            DAT_004be2f9 = 5;
        }
    }
}

#endif
