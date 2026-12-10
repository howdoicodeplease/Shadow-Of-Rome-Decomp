// Recovered from area112.cpp: area112_prog at 0x332060, 616 bytes.
// group3 clean C

#ifndef RECOVERED_AREA112_PROG_CPP
#define RECOVERED_AREA112_PROG_CPP

// area112_prog at 0x332060, 616 bytes (area112.cpp).
// Colosseum area 112: the entry runs the colosseum setup, sets the area
// flag, places the three sand traps and disables the area escapes. Each
// update moves the colosseum; on a win it resets the four players' weapon
// slots (as in area104_prog) and jumps out, on a loss it sets the game-over
// flags. The cockpit display runs every update.

class classCHARACTER;
struct COLOSSEUM_INFO;

class classAREA {
public:
    void area_jump_req_set(unsigned char area, unsigned short pos, unsigned char rno, unsigned char wipe);
};

class classAUDIENCE {
public:
    unsigned int salvo_area_check(unsigned short area, unsigned char mode);
};

class classCOLOSSEUM {
public:
    void area_init(COLOSSEUM_INFO *pInfo, int mode);
    int move(int mode);
};

class classWORLD_ROUTE {
public:
    void area_escape_disable(int no, unsigned char *pTbl);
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

struct SAND_TRAP {
    float pos[4];
};

extern BACKUP_TABLE DAT_004be200;
extern classAUDIENCE DAT_004fe920;
extern classCOLOSSEUM DAT_0055f830;
extern classWORLD_ROUTE DAT_00526f50;
extern COLOSSEUM_INFO DAT_0046ec10;
extern SAND_TRAP DAT_0046ebe0[3];
extern unsigned char DAT_004b1578[] __attribute__((section(".sdata")));
extern unsigned char DAT_004e7eac;
extern unsigned int DAT_004ea16c;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned char DAT_004be2fc;

void Sand_trap_set(float *pPos, float r);
void Colosseum_Ext_Cockpit(unsigned char mode, unsigned int salvo, unsigned int a, unsigned int b);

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

void area112_prog(classAREA *pArea, int rno)
{
    unsigned int salvo;
    signed char ret;
    int i;
    int j;
    int k;

    salvo = DAT_004fe920.salvo_area_check(DAT_004be2e8, 1);
    if (rno == 0) {
        DAT_0055f830.area_init(&DAT_0046ec10, 1);
        DAT_004e7eac = 1;
        for (k = 0; k < 3; k++) {
            Sand_trap_set(DAT_0046ebe0[k].pos, 5.0f);
        }
        DAT_00526f50.area_escape_disable(-1, DAT_004b1578);
        return;
    }
    ret = DAT_0055f830.move(0);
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
        pArea->area_jump_req_set(4, 7, 19, 255);
    } else if (ret == -1) {
        DAT_004be2fa = 1;
        DAT_004be2f8 = 2;
        DAT_004be2f9 = 12;
        DAT_004ea16c |= 0x800;
    }
    Colosseum_Ext_Cockpit(1, salvo, 0, 0);
}

#endif
