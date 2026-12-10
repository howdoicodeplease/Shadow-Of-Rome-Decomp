// Recovered from area114.cpp: area114_prog at 0x39d6f0, 1136 bytes.
// big10 clean C

// area114_prog at 0x39d6f0, 1136 bytes.
// Colosseum area 114 (survival). The first frame sets up the arena, the
// time limit from the salvo level and the route node flags. Each later
// frame runs the arena; a win jumps to area 7/21 (clearing the equipped
// weapons), a loss sets the lose screen. The match ends when nobody is left
// or the timer runs out.

#ifndef RECOVERED_AREA114_PROG_CPP
#define RECOVERED_AREA114_PROG_CPP

class classLOCKON_MAN;
class classWORLD_ROUTE;
class classENEMY_MAN;
class classAUDIENCE;
class classCOLOSSEUM;
struct COLOSSEUM_INFO;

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
extern classAUDIENCE DAT_004fe920;
extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_00481db0;
extern classLOCKON_MAN DAT_004e7080;
extern classWORLD_ROUTE DAT_00526f50;
extern classENEMY_MAN DAT_004e7ce0;
struct ROUTE_NODE {
    unsigned char _pad_0[4];
    unsigned int mFlag;             // +0x4
    unsigned char _pad_8[0x180 - 8];
};

extern ROUTE_NODE *DAT_004c464c;
extern int DAT_00481d90[7];
extern unsigned char DAT_00481de0[];
extern int DAT_004b17c4 __attribute__((section(".sdata")));
extern unsigned char DAT_004b17c8 __attribute__((section(".sdata")));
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
extern "C" void area_escape_disable(classWORLD_ROUTE *, int, unsigned char *);
extern "C" int live_num_get(classENEMY_MAN *, int);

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

void area114_prog(classAREA * pArea, int rno)
{
    signed char ret;
    int live;
    int i;
    int j;
    ROUTE_NODE *pNode;

    if (rno == 0) {
        DAT_004ea16c |= 1;
        area_escape_disable(&DAT_00526f50, -1, DAT_00481de0);
        area_init(&DAT_0055f830, &DAT_00481db0, 1);
        if (DAT_00551402 == 2) {
            DAT_004b17c4 = salvo_area_check(&DAT_004fe920, DAT_004be2e8, 5) * 50;
        } else {
            DAT_004b17c4 = salvo_area_check(&DAT_004fe920, DAT_004be2e8, 5) * 60;
        }
        pNode = DAT_004c464c;
        pNode[DAT_00481d90[0]].mFlag |= 0x100000;
        pNode[DAT_00481d90[1]].mFlag |= 0x100000;
        pNode[DAT_00481d90[2]].mFlag |= 0x100000;
        pNode[DAT_00481d90[3]].mFlag |= 0x100000;
        pNode[DAT_00481d90[4]].mFlag |= 0x200000;
        pNode[DAT_00481d90[5]].mFlag |= 0x200000;
        pNode[DAT_00481d90[6]].mFlag |= 0x200000;
        DAT_004b17c8 = 1;
        return;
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
            area_jump_req_set(pArea, 4, 7, 21, 255);
        } else if (ret == -1) {
            if (DAT_004b17c4 == 0) {
                DAT_004ea16c |= 0x800;
                DAT_004be2f8 = 2;
                DAT_004be2f9 = 11;
                DAT_004be2fa = 2;
            } else {
                DAT_004ea16c |= 0x800;
                DAT_004be2fa = 1;
                DAT_004be2f8 = 2;
                DAT_004be2f9 = 16;
            }
        }
    }
    Colosseum_Ext_Cockpit(0, DAT_004b17c4, 3539, 0);
    live = live_num_get(&DAT_004e7ce0, 4);
    live_num_get(&DAT_004e7ce0, 5);
    Colosseum_Ext_Cockpit(4, 6, 0, 0);
    if (DAT_004b17c8 && DAT_0055f84b) {
        DAT_004b17c4--;
        if (live == 0) {
            DAT_004b17c8 = 0;
            DAT_0055f84a = -1;
        }
        if (DAT_004b17c4 == 0) {
            DAT_004b17c8 = 0;
            DAT_0055f84a = -1;
        }
    }
}

#endif
