// Recovered from area0c5.cpp: area0c5_prog at 0x399750, 664 bytes.
// ship area prog; area0f5 slot reset

// Recovered from area0c5.cpp: area0c5_prog at 0x399750, 664 bytes.
// Ship area 0c5. In entry 1 the first update runs area0c5_init, later ones
// run the corvus check, the ship and the torch sounds, and once the third
// phase and its event flag are reached spawn the reinforcement set for the
// difficulty. Entry 0's first update resets the players' weapon slots (as
// in area0f5_prog) and arms player 0's weapon 45.

#ifndef RECOVERED_AREA0C5_PROG_CPP
#define RECOVERED_AREA0C5_PROG_CPP

class classENEMY_MAN;

struct AREA_WORK {
    unsigned char m0;
    unsigned char mPhase;           // +0x1
    unsigned char _pad_2[6];
    unsigned int mFlag;             // +0x8
};

class classAREA {
public:
    unsigned char _pad_0[0x10];
    AREA_WORK mWork;                // +0x10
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
extern classENEMY_MAN DAT_004e7ce0;
extern short DAT_004be2e0;
extern unsigned char DAT_004be2fc;
extern unsigned char DAT_004be304;
extern unsigned char DAT_004be307;
extern unsigned int DAT_0055223c;

void area0c5_init(classAREA *pArea, int rno);
void area0c5_corvus_break_ck(unsigned char act_sce_no, unsigned int eve_flag_id);
void area0c5_main_ship(classAREA *pArea);
void Torch_SE_Controler_0c5(int rno);
void Torch_SE_Controler_0c5_49(int rno);
void Pl_wep_set(unsigned char pl_no, unsigned char parts_no, unsigned char wep_id);
extern "C" void enemy_set_by_file(classENEMY_MAN *, int);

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

void area0c5_prog(classAREA * pArea, int rno)
{
    AREA_WORK * pWork = &pArea->mWork;
    int i;
    int j;

    if (DAT_004be2e0 == 1) {
        if (rno == 0) {
            area0c5_init(pArea, rno);
            return;
        }
        area0c5_corvus_break_ck(2, 122);
        area0c5_main_ship(pArea);
        switch (DAT_004be2e0) {
        case 1:
            Torch_SE_Controler_0c5(rno);
            Torch_SE_Controler_0c5_49(rno);
            break;
        }
        if (pWork->mPhase == 3 && !(pWork->mFlag & 0x80000000) &&
            (DAT_0055223c & 0x400000)) {
            switch (DAT_004be304) {
            case 3:
            case 0:
                enemy_set_by_file(&DAT_004e7ce0, 0);
                break;
            case 1:
                enemy_set_by_file(&DAT_004e7ce0, 16);
                break;
            case 2:
                enemy_set_by_file(&DAT_004e7ce0, 32);
                break;
            }
            pWork->mFlag |= 0x80000000;
        }
    } else if (DAT_004be2e0 == 0 && rno == 0 && DAT_004be307) {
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
}

#endif
