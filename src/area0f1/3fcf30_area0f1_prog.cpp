// Recovered from area0f1.cpp: area0f1_prog at 0x3fcf30, 436 bytes.
// exact; area037 loop body + area0f0 colosseum calls

#ifndef RECOVERED_AREA0F1_PROG_CPP
#define RECOVERED_AREA0F1_PROG_CPP

struct COLOSSEUM_INFO;

class classCOLOSSEUM {
public:
    void init();
    void area_init(COLOSSEUM_INFO *, int);
};

class classAREA {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad4[0x10 - 4];
    int m10;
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
extern COLOSSEUM_INFO DAT_00494d90;
extern int DAT_004be31c;
extern short DAT_004be2e0;
extern unsigned int DAT_00552230;
extern unsigned char DAT_0055f8e7;
extern short DAT_0055f8f4;
void Survival_move(classAREA *, unsigned short, unsigned short);
void Colosseum_Ext_Cockpit(unsigned char, unsigned int, unsigned int, unsigned int);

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

void area0f1_prog(classAREA *pArea, int rno)
{
    int j;
    int i;

    if (rno == 0) {
        DAT_00552230 |= 0x2000000;
        pArea->m10 = DAT_004be31c;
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
        DAT_0055f830.init();
        DAT_0055f830.area_init(&DAT_00494d90, 0);
        DAT_0055f8e7 = 0;
        DAT_0055f8f4 = DAT_004be2e0;
    } else {
        Survival_move(pArea, 0, 5);
        Colosseum_Ext_Cockpit(9, DAT_004be31c, 0, 0);
    }
}

#endif
