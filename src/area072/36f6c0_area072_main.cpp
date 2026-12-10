// Recovered from area072.cpp: area072_main at 0x36f6c0, 480 bytes.
// inline_miner donor clone + climb

#ifndef RECOVERED_AREA072_MAIN_CPP
#define RECOVERED_AREA072_MAIN_CPP

// Sibling clone of area104_prog (0x3892a0) onto area072_main (0x36f6c0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from area104.cpp: area072_main at 0x3892a0, 560 bytes.
// area0f5_prog slot reset; (signed char) recast of ret for the double sign-extend

// Recovered from area104.cpp: area072_main at 0x3892a0, 560 bytes.
// Colosseum area 104: the entry runs the colosseum setup; each update moves
// the colosseum, and on a win resets the four players' weapon slots (as in
// area0f5_prog) and jumps out, on a loss sets the game-over flags; the
// cockpit display runs every update.

#ifndef RECOVERED_AREA104_PROG_CPP
#define RECOVERED_AREA104_PROG_CPP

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
extern COLOSSEUM_INFO DAT_0047a8a0;
extern unsigned int DAT_004ea16c;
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
void Torch_SE_Controler_104(int rno);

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

void area072_main(classAREA * pArea)
{
    int salvo;
    signed char ret;
    int i;
    int j;

    salvo = salvo_area_check(&DAT_004fe920, DAT_004be2e8, 1);
    ret = move(&DAT_0055f830, 0);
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
            area_jump_req_set(pArea, 4, 7, 1, 255);
        } else if (ret == -1) {
            DAT_004be2fa = 1;
            DAT_004be2f8 = 2;
            DAT_004be2f9 = 12;
            DAT_004ea16c |= 0x800;
    if ((signed char)ret) {
        }
    }
    Colosseum_Ext_Cockpit(1, salvo, 0, 0);
}

#endif

#endif
