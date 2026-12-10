// Recovered from area036.cpp: area036_init at 0x3ac150, 384 bytes.
// exact; area034_init sibling in a one-case switch

// Recovered from area034.cpp: area036_init at 0x3eac90, 368 bytes.
// area036_init: clone of area030_init

#ifndef RECOVERED_AREA036_INIT_CPP
#define RECOVERED_AREA036_INIT_CPP

struct COLOSSEUM_INFO;

class classCOLOSSEUM {
public:
    void area_init(COLOSSEUM_INFO *, int);
};

class classAREA {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad4[0x3b - 4];
    unsigned char m3b;
};

struct EQUIP_SLOT {
    short no;
    short num;
    short _pad_4;
    unsigned short flag;
};

struct PL_DATA {
    unsigned short kind;
    unsigned char _pad_2[0x1c - 2];
    EQUIP_SLOT slot[13];
    unsigned char _pad_84[4];
};

struct GAME_DATA {
    unsigned char _pad_0[0xe0];
    short me0;
    unsigned char _pad_e2[0x138 - 0xe2];
    PL_DATA pl[4];
    short m358;
    short m35a;
};

extern GAME_DATA DAT_004be200;
extern unsigned char DAT_004be2fc;
extern unsigned char DAT_004be2fb;
extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_004842a0;

void Pl_wep_set(unsigned char, unsigned char, unsigned char);
void NPC_Gauge_on(unsigned char);

static inline unsigned char item_lv(int g)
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

void area036_init(classAREA *pArea)
{
    int j;
    int i;

    switch (DAT_004be200.me0) {
    case 1:
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 13; j++) {
            DAT_004be200.pl[i].slot[j].no = -1;
            DAT_004be200.pl[i].slot[j].num = 0;
            DAT_004be200.pl[i].slot[j].flag = 0xffff;
        }
        if (item_lv((DAT_004be200.pl[i].kind >> 4) & 0xf) == 1) {
            DAT_004be200.pl[i].slot[12].no = DAT_004be200.m35a;
            DAT_004be200.pl[i].slot[12].num = 0;
            DAT_004be200.pl[i].slot[12].flag = 0xffff;
        }
    }
    DAT_004be2fc = 0;
    Pl_wep_set(0, 0, 19);
    NPC_Gauge_on(14);
    pArea->m3b = 1;
    DAT_0055f830.area_init(&DAT_004842a0, 1);
    DAT_004be2fb = 0;
        break;
    }
}

#endif
