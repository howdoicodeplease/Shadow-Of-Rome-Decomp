// Recovered from c_area.cpp: Pl_anteroom_init at 0x1e60c0, 356 bytes.
// Pl_anteroom_init (pl_item_lv inlines as in area0c5_init)

#ifndef RECOVERED_PL_ANTEROOM_INIT_CPP
#define RECOVERED_PL_ANTEROOM_INIT_CPP

// Pl_anteroom_init  0x1e60c0  (356 bytes)
// Anteroom entry: marks the anteroom flag, resets the player bodies and
// every player's weapon slots (the item player keeps player 4's id in slot
// 12, as in area0c5_init), then re-equips the extra armour unless the
// stage is 49.

class classSAVEDATA;
class classWP_CHANGE {
public:
    void equip_ex_armor();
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
extern unsigned int DAT_004ea16c;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2fc;
extern classSAVEDATA DAT_00551c00;
extern classWP_CHANGE DAT_00556a40;

extern "C" void pl_body_reset__13classSAVEDATAFv(classSAVEDATA *);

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

void Pl_anteroom_init()
{
    int i;
    int j;

    DAT_004ea16c |= 8;
    pl_body_reset__13classSAVEDATAFv(&DAT_00551c00);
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
    if (DAT_004be2e8 != 49)
        DAT_00556a40.equip_ex_armor();
}

#endif
