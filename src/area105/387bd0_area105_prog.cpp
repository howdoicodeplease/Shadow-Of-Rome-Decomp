// Recovered from area105.cpp: area105_prog at 0x387bd0, 924 bytes.
// area104_prog shape plus timer; flag word OR'd before the byte stores

// Recovered from area105.cpp: area105_prog at 0x387bd0, 924 bytes.
// Colosseum area 105, a timed round: the entry sets up the colosseum, kill
// floor and route, and arms a time limit from the salvo rank; each update
// moves the colosseum (win: weapon slots reset and jump out, as in
// area104_prog; loss: game-over flags, "time up" when the timer ran out),
// shows the timer and counts it down while the round runs.

#ifndef RECOVERED_AREA105_PROG_CPP
#define RECOVERED_AREA105_PROG_CPP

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
extern COLOSSEUM_INFO DAT_0047a700;
extern classLOCKON_MAN DAT_004e7080;
extern classWORLD_ROUTE DAT_00526f50;
extern classENEMY_MAN DAT_004e7ce0;
extern float DAT_0047a730[];
extern float DAT_0047a740[];
extern unsigned char DAT_004b16f0[] __attribute__((section(".sdata")));
extern int DAT_004b16f8 __attribute__((section(".sdata")));
extern unsigned char DAT_004b16fc __attribute__((section(".sdata")));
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
void Kill_floor_set(float *pos, float *rad, int spike_flag);
void Torch_SE_Controler_105(int rno);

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

void area105_prog(classAREA * pArea, int rno)
{
    signed char ret;
    int live;
    int i;
    int j;

    Torch_SE_Controler_105(rno);
    if (rno == 0) {
        DAT_004ea16c |= 1;
        pl_check_model_set(&DAT_004e7080, 0);
        area_escape_disable(&DAT_00526f50, -1, DAT_004b16f0);
        area_init(&DAT_0055f830, &DAT_0047a700, 1);
        Kill_floor_set(DAT_0047a730, DAT_0047a740, 1);
        if (DAT_00551402 == 2) {
            DAT_004b16f8 = salvo_area_check(&DAT_004fe920, DAT_004be2e8, 5) * 50;
        } else {
            DAT_004b16f8 = salvo_area_check(&DAT_004fe920, DAT_004be2e8, 5) * 60;
        }
        DAT_004b16fc = 1;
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
            area_jump_req_set(pArea, 4, 7, 10, 255);
        } else if (ret == -1) {
            if (DAT_004b16f8 == 0) {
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
    Colosseum_Ext_Cockpit(0, DAT_004b16f8, 3539, 0);
    live = live_num_get(&DAT_004e7ce0, 4);
    live_num_get(&DAT_004e7ce0, 5);
    Colosseum_Ext_Cockpit(4, 8, 0, 0);
    if (DAT_004b16fc && DAT_0055f84b) {
        DAT_004b16f8--;
        if (live == 0) {
            DAT_004b16fc = 0;
            DAT_0055f84a = -1;
        }
        if (DAT_004b16f8 == 0) {
            DAT_004b16fc = 0;
            DAT_0055f84a = -1;
        }
    }
}

#endif
