// Recovered from area089.cpp: area089_prog at 0x3ce370, 1208 bytes.
// big10 clean C

// area089_prog at 0x3ce370, 1208 bytes.
// Colosseum area 089. The first frame sets up the arena and the time limit.
// Mode 0 waits for the enemy holding the target weapon and drops weapon 34
// at its feet; mode 1 waits until the player picks it up (or carries it into
// the marked area). A win clears the equipped weapons and jumps to area
// 7/30, a loss sets the lose screen; the timer counts down while the arena
// runs.

#ifndef RECOVERED_AREA089_PROG_CPP
#define RECOVERED_AREA089_PROG_CPP

class classLOCKON_MAN;
class classAUDIENCE;
class classCOLOSSEUM;
class classWORK_MAN;
class classACT_ATR;
struct COLOSSEUM_INFO;

class classAREA {
public:
    unsigned char mMode;            // +0x0
    unsigned char _pad_1[0x3a];
    unsigned char m3b;              // +0x3b
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition;       // +0x30
    unsigned char _pad_38[0x58];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
};

class classWEAPON {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1;
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x8d];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x2f7];
    signed char m397;               // +0x397
};

class classPLAYER {
public:
    unsigned char _pad_0[0x51c];
    classWEAPON *mpWeapon;          // +0x51c
};

struct AREA089_FREE {
    classWEAPON *pWep;
};

struct AREA089_TBL {
    unsigned char _pad_0[4];
    unsigned char mNo[1];
};

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
};

class classENEMY_PLOT {
public:
    int indicate_area_check(float *, int, int);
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
extern classAUDIENCE DAT_004fe920;
extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_00485290;
extern classLOCKON_MAN DAT_004e7080;
extern classWORK_MAN DAT_004e69e0;
extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classENEMY_PLOT DAT_00556a10;
extern classPLAYER *DAT_004e6e60;
extern AREA089_TBL *DAT_004852b8;
extern unsigned char DAT_004be304;
extern unsigned char DAT_0055140f;
extern int limit_timer __attribute__((section(".sdata")));
extern unsigned char wait_check __attribute__((section(".sdata")));
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00551402;
extern signed char DAT_0055f84a;
extern signed char DAT_0055f84b;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned char DAT_004be2fc;

extern "C" int salvo_area_check(classAUDIENCE *, unsigned short, unsigned char);
extern "C" void area_init(classCOLOSSEUM *, COLOSSEUM_INFO *, int);
extern "C" int move(classCOLOSSEUM *, int);
extern "C" void Colosseum_Ext_Cockpit(unsigned char, unsigned int, unsigned int, unsigned int);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" void pl_check_model_set(classLOCKON_MAN *, int);
extern "C" classEMNPC_CORE *file_set_no_work_get(classWORK_MAN *, int, int, unsigned int);
extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
classWEAPON *Weapon_set(int, int, int, float *, int, int);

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

void area089_prog(classAREA *pArea, int rno)
{
    classEMNPC_CORE *pEm;
    AREA089_FREE *pFree;
    classWEAPON *pWep;
    int flag;
    signed char ret;
    int i;
    int j;

    pFree = (AREA089_FREE *)((unsigned char *)pArea + 16);
    if (rno == 0) {
        pArea->m3b = 1;
        pl_check_model_set(&DAT_004e7080, 0);
        area_init(&DAT_0055f830, &DAT_00485290, 1);
        pFree->pWep = 0;
        if (DAT_00551402 == 2) {
            limit_timer = salvo_area_check(&DAT_004fe920, DAT_004be2e8, 5) * 50;
        } else {
            limit_timer = salvo_area_check(&DAT_004fe920, DAT_004be2e8, 5) * 60;
        }
        wait_check = 1;
        return;
    }
    switch (pArea->mMode) {
    case 0:
        pEm = file_set_no_work_get(&DAT_004e69e0, 2, DAT_004852b8->mNo[DAT_004be304], 7);
        if (pEm && (pEm->mCondition & 0x1000000000)) {
            pFree->pWep = Weapon_set(34, 0, 0, pEm->mPos, pEm->mDir_y, 0);
            if (pFree->pWep) {
                pArea->mMode = 1;
            }
        }
    case 1:
        flag = 0;
        if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
            pWep = DAT_004e6e60->mpWeapon;
            if (pWep && pWep->mId == 34) {
                flag = 1;
            }
            if (!flag) {
                DAT_004f0830.set(1, DAT_0055140f ? 4 : 1, 0);
            }
        }
        if (pFree->pWep && !pFree->pWep->m397) {
            if (DAT_00556a10.indicate_area_check(pFree->pWep->mPos, 0, 16)) {
                flag = 1;
            }
        }
        if (flag) {
            DAT_0055f84a = 1;
            pArea->mMode++;
        }
        if (pFree->pWep && (pFree->pWep->mFlag & 8)) {
            DAT_0055f84a = -1;
        }
        break;
    }
    ret = move(&DAT_0055f830, 0);
    if ((signed char)ret) {
        if (ret == 1) {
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
            area_jump_req_set(pArea, 4, 7, 30, 255);
        } else if (ret == -1) {
            if (limit_timer == 0) {
                DAT_004ea16c |= 0x800;
                DAT_004be2f8 = 2;
                DAT_004be2f9 = 11;
                DAT_004be2fa = 2;
            } else {
                DAT_004be2fa = 1;
                DAT_004ea16c |= 0x800;
                DAT_004be2f8 = 2;
                DAT_004be2f9 = 17;
            }
        }
    }
    Colosseum_Ext_Cockpit(0, limit_timer, 3539, 0);
    if (wait_check && DAT_0055f84b) {
        limit_timer--;
        if (limit_timer == 0) {
            wait_check = 0;
            DAT_0055f84a = -1;
        }
    }
}

#endif
