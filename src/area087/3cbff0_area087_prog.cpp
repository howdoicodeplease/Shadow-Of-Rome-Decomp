// Recovered from area087.cpp: area087_prog at 0x3cbff0, 968 bytes.
// clean C (volatile FLAG3 macro like area0c2_prog)

// area087_prog at 0x3cbff0 (area087.cpp)
// Colosseum battle area: sets up the arena and its kill floors on entry;
// when the battle ends it clears the backup weapon slots and jumps to the
// next area, ends the game if an ally is down, and reopens the route once
// the battle flag is set.

#ifndef RECOVERED_AREA087_PROG_CPP
#define RECOVERED_AREA087_PROG_CPP

struct COLOSSEUM_INFO;

class classAREA {
public:
    unsigned char m0;           // +0x0
    unsigned char m1;           // +0x1
    int area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};
class classLOCKON_MAN { public: void pl_check_model_set(int); };
class classWORLD_ROUTE {
public:
    void area_escape_disable(int, unsigned char *);
    void area_suspend(int, int);
    void area_resume(int, int);
};
class classCOLOSSEUM {
public:
    void area_init(COLOSSEUM_INFO *, int);
    signed char move(int);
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
    unsigned int mFlag[0xb5];
};

extern classLOCKON_MAN DAT_004e7080;
extern classWORLD_ROUTE DAT_00526f50;
extern classCOLOSSEUM DAT_0055f830;
extern GAME_FLAG DAT_00552230;
extern BACKUP_TABLE DAT_004be200;
extern unsigned char DAT_004850c0[];
extern COLOSSEUM_INFO DAT_00485070;
extern float DAT_004850a0[4];
extern float DAT_004850b0[4];
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned char DAT_004be2fc;
extern unsigned int DAT_004ea16c;

void *Kill_floor_set(float *, float *, int);
void NPC_Gauge_on(unsigned char);
signed char Get_Npc_situation(unsigned char, unsigned char, unsigned int, unsigned char);

#define FLAG3 (*(volatile unsigned int *)&DAT_00552230.mFlag[3])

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

void area087_prog(classAREA *pArea, int rno)
{
    signed char npc_state;
    signed char ret;
    int j;
    int i;

    if (rno == 0) {
        DAT_004e7080.pl_check_model_set(0);
        DAT_00526f50.area_escape_disable(-1, DAT_004850c0);
        DAT_00526f50.area_suspend(-1, 108);
        DAT_0055f830.area_init(&DAT_00485070, 1);
        Kill_floor_set(DAT_004850a0, DAT_004850b0, 1);
        NPC_Gauge_on(3);
        NPC_Gauge_on(4);
        NPC_Gauge_on(5);
        FLAG3 &= ~4;
        FLAG3 &= ~8;
        FLAG3 &= ~0x10;
        FLAG3 &= ~0x20;
        DAT_00552230.mFlag[5] &= ~8;
        pArea->m1 = 0;
    } else {
        ret = DAT_0055f830.move(0);
        if (ret) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 13; j++) {
                    DAT_004be200.slots[i].equip_wep[j].id = -1;
                    DAT_004be200.slots[i].equip_wep[j].kind = 0;
                    DAT_004be200.slots[i].equip_wep[j].life = 0xffff;
                }
                if (pl_item_lv(&DAT_004be200.slots[i]) == 1) {
                    DAT_004be200.slots[i].equip_wep[12].id = *(short *)&DAT_004be200.slots[4].kind;
                    DAT_004be200.slots[i].equip_wep[12].kind = 0;
                    DAT_004be200.slots[i].equip_wep[12].life = 0xffff;
                }
            }
            DAT_004be2fc = 0;
            pArea->area_jump_req_set(4, 7, 25, 255);
        }
        npc_state = Get_Npc_situation(1, 18, 500, 0);
        if (npc_state == -1) {
            DAT_004ea16c |= 0x800;
            DAT_004be2f8 = 2;
            DAT_004be2f9 = 14;
            DAT_004be2fa = 3;
        }
        npc_state = Get_Npc_situation(1, 18, 500, 1);
        if (npc_state == -1) {
            DAT_004ea16c |= 0x800;
            DAT_004be2f8 = 2;
            DAT_004be2f9 = 14;
            DAT_004be2fa = 3;
        }
        npc_state = Get_Npc_situation(1, 18, 500, 2);
        if (npc_state == -1) {
            DAT_004ea16c |= 0x800;
            DAT_004be2f8 = 2;
            DAT_004be2f9 = 14;
            DAT_004be2fa = 3;
        }
        if ((DAT_00552230.mFlag[5] & 8) && !pArea->m1) {
            pArea->m1 = 1;
            DAT_00526f50.area_resume(-1, 108);
        }
    }
}

#endif
