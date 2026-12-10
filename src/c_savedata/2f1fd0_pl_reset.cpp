// Recovered from c_savedata.cpp: pl_reset at 0x2f1fd0, 436 bytes.
// group2: classSAVEDATA::pl_reset (pl_item_lv inline, u16 kind -> short id hoists)

// classSAVEDATA::pl_reset at 0x2f1fd0, 436 bytes.

#ifndef RECOVERED_PL_RESET_CPP
#define RECOVERED_PL_RESET_CPP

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

class classSAVEDATA {
public:
    unsigned char _pad_0[0xa90];
    PL_CMN_DATA mPl[4];                 // +0xa90
    void pl_reset(void);
    void pl_reset_sub(void);
};

extern BACKUP_TABLE DAT_004be200;
extern classSAVEDATA DAT_00551c00;
extern unsigned char DAT_004be2fc;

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

void classSAVEDATA::pl_reset(void)
{
    int i;
    int j;

    mPl[pl_item_lv(&DAT_004be200.slots[0])].id = DAT_004be200.slots[0].id;
    mPl[pl_item_lv(&DAT_004be200.slots[0])].kind = DAT_004be200.slots[0].kind;
    pl_reset_sub();
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 13; i++) {
            DAT_00551c00.mPl[j].equip_wep[i].id = -1;
            DAT_00551c00.mPl[j].equip_wep[i].kind = 0;
            DAT_00551c00.mPl[j].equip_wep[i].life = 0xffff;
        }
        if (j == 1) {
            DAT_00551c00.mPl[j].equip_wep[12].id = DAT_004be200.slots[4].kind;
            DAT_00551c00.mPl[j].equip_wep[i].kind = 0;
            DAT_00551c00.mPl[j].equip_wep[12].life = 0xffff;
        }
    }
    DAT_004be2fc = 0;
}

#endif
