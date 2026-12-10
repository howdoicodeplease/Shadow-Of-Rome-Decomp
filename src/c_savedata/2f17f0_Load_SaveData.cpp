// Recovered from c_savedata.cpp: Load_SaveData at 0x2f17f0, 460 bytes.
// inline_miner clean C

#ifndef RECOVERED_LOAD_SAVEDATA_CPP
#define RECOVERED_LOAD_SAVEDATA_CPP

// classSAVEDATA::Load_SaveData (0x2f17f0): copies the saved player state
// back: id/kind/type, area and door, the player kind's equipment slots and
// life/vital/flags; slot 12 comes from the save's own value (255 = none).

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

class classSAVEDATA {
public:
    unsigned char _pad_0[0xa68];
    unsigned char mPl_id;           // +0xa68
    unsigned char mPl_kind;         // +0xa69
    unsigned char mPl_type;         // +0xa6a
    unsigned char _pad_a6b;
    short mArea;                    // +0xa6c
    short mDoor;                    // +0xa6e
    unsigned char _pad_a70[0xa90 - 0xa70];
    PL_CMN_DATA mPl[3];             // +0xa90
    unsigned char _pad_c28[0xcb8 - 0xc28];
    unsigned char mCb8[4];          // +0xcb8
    unsigned char mCbc[4];          // +0xcbc
    void Load_SaveData();
};

struct BACKUP_TABLE {
    char pad[0x138];
    PL_CMN_DATA slots[16];
};

extern BACKUP_TABLE DAT_004be200;
extern short DAT_004be2e8;
extern short DAT_004be2ea;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f5;
extern unsigned char DAT_004be561;
extern short DAT_004be55a;

static inline unsigned char pl_group(unsigned char g)
{
    int ret;
    bool b = true;
    if (g != 0 && g != 3)
        b = false;
    ret = 1;
    if (b)
        ret = 0;
    else
        ret = (g == 1) ? ret : 2;
    return ret;
}

void classSAVEDATA::Load_SaveData()
{
    PL_CMN_DATA *pPl;
    PL_CMN_DATA *pPl_data;
    int i;

    pPl = &DAT_004be200.slots[0];
    pPl->id = mPl_id;
    pPl->kind = mPl_kind;
    pPl->type = mPl_type;
    pPl_data = &mPl[pl_group((DAT_004be200.slots[0].id >> 4) & 0xf)];
    DAT_004be2e8 = mArea;
    DAT_004be2ea = mArea;
    DAT_004be2f4 = mDoor;
    DAT_004be2f5 = mDoor;
    DAT_004be561 = mCb8[1];
    if (mCbc[1] != 255) {
        DAT_004be55a = mCbc[1];
    } else {
        DAT_004be55a = -1;
    }
    for (i = 0; i < 13; i++) {
        pPl->equip_wep[i].id = pPl_data->equip_wep[i].id;
        pPl->equip_wep[i].life = pPl_data->equip_wep[i].life;
    }
    pPl->life = pPl_data->life;
    pPl->life_max = pPl_data->life_max;
    pPl->vital = pPl_data->vital;
    pPl->vital_max = pPl_data->vital_max;
    pPl->carry_flag = pPl_data->carry_flag;
    pPl->torch_flag = pPl_data->torch_flag;
    pPl->arrow_flag = pPl_data->arrow_flag;
    pPl->muteki_flag = pPl_data->muteki_flag;
}

#endif
