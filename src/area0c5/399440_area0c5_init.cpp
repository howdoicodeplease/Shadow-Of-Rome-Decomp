// Recovered from area0c5.cpp: area0c5_init at 0x399440, 780 bytes.
// ship area setup; stage 70

// Recovered from area0c5.cpp: area0c5_init at 0x399440, 780 bytes.
// Ship area 0c5 setup: raises the corvus fence once its flag is set, resets
// the players' weapon slots when coming from area 207 (as in area0f5_prog),
// places the fires, the ship and the kill floor, advances the story stage
// to 70, and in entry 1 starts the torch sounds and the objects.

#ifndef RECOVERED_AREA0C5_INIT_CPP
#define RECOVERED_AREA0C5_INIT_CPP

class classAREA;
class classENEMY_MAN;
class classSAVEDATA;
struct AREA_FIRE_TBL;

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
extern classENEMY_MAN DAT_004e7ce0;
extern classSAVEDATA DAT_00551c00;
extern AREA_FIRE_TBL DAT_004810d0[];
extern float DAT_00481190[];
extern float DAT_004811a0[];
extern short DAT_004be2e0;
extern unsigned short DAT_004be2ee;
extern unsigned char DAT_004be2fc;
extern unsigned int DAT_0055223c;
extern volatile unsigned int DAT_00552234;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;

void corvus_fence_set(unsigned char kind);
extern "C" void pl_body_reset(classSAVEDATA *);
void Area_fire_set(AREA_FIRE_TBL *pTbl, unsigned int cnt);
void area0c5_init_ship(classAREA *pArea, int rno);
void Kill_floor_set(float *pos, float *rad, int spike_flag);
void Torch_SE_Controler_0c5(int rno);
void Torch_SE_Controler_0c5_49(int rno);
void Pl_wep_set(unsigned char pl_no, unsigned char parts_no, unsigned char wep_id);
extern "C" void om_set_by_file(classENEMY_MAN *, int);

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

void area0c5_init(classAREA * pArea, int rno)
{
    int i;
    int j;

    if (DAT_0055223c & 0x4000000) {
        corvus_fence_set(0);
    }
    if (DAT_004be2ee == 207) {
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
        Pl_wep_set(0, 0, 45);
    }
    Area_fire_set(DAT_004810d0, 192);
    area0c5_init_ship(pArea, rno);
    Kill_floor_set(DAT_00481190, DAT_004811a0, 0);
    if (DAT_00552505 < 70) {
        DAT_00552504 = 0;
        DAT_00552505 = 70;
        DAT_00552234 &= ~0x100000;
        DAT_00552234 &= ~0x200000;
        DAT_00552234 &= ~0x400000;
        DAT_00552234 &= ~0x800000;
        DAT_00552234 &= ~0x1000000;
        DAT_00552234 &= ~0x2000000;
    } else if (DAT_00552505 == 70) {
        if (DAT_00552504 < 0) {
            DAT_00552504 = 0;
            DAT_00552234 &= ~0x2000000;
        }
    }
    switch (DAT_004be2e0) {
    case 1:
        Torch_SE_Controler_0c5(rno);
        Torch_SE_Controler_0c5_49(rno);
        om_set_by_file(&DAT_004e7ce0, 1);
        break;
    }
}

#endif
