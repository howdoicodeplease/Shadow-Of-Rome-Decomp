// Recovered from area074.cpp: area074_main at 0x36eca0, 352 bytes.
// exact; area037 loop + colosseum move

#ifndef RECOVERED_AREA074_MAIN_CPP
#define RECOVERED_AREA074_MAIN_CPP

struct COLOSSEUM_INFO;

class classCOLOSSEUM {
public:
    signed char move(int);
};

class classAREA {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad4[0x3b - 4];
    unsigned char m3b;
    void area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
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
    unsigned char _pad_0[0x138];
    PL_DATA pl[4];
    short m358;
    short m35a;
};

extern GAME_DATA DAT_004be200;
extern unsigned char DAT_004be2fc;
extern classCOLOSSEUM DAT_0055f830;

void Pl_wep_set(unsigned char, unsigned char, unsigned char);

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

void area074_main(classAREA *pArea)
{
    signed char ret;
    int j;
    int i;

    ret = DAT_0055f830.move(0);
    if (ret) {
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
        pArea->area_jump_req_set(4, 7, 3, 255);
    }
}

#endif
