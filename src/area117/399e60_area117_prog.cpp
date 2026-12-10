// Recovered from area117.cpp: area117_prog at 0x399e60, 452 bytes.
// group2: area117_prog (area116_prog template, if/else not return)

// area117_prog at 0x399e60, 452 bytes.

#ifndef RECOVERED_AREA117_PROG_CPP
#define RECOVERED_AREA117_PROG_CPP

struct COLOSSEUM_INFO;

class classCOLOSSEUM {
public:
    void area_init(COLOSSEUM_INFO *, int);
    int move(int);
};

class classWORLD_ROUTE {
public:
    void area_escape_disable(int, unsigned char *);
};

class classAREA {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad4[0x3b - 4];
    unsigned char m3b;

    int area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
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
extern COLOSSEUM_INFO DAT_00481a20;
extern short DAT_004be2e0;
extern unsigned int DAT_004ea16c;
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

void area117_prog(classAREA *pArea, int rno)
{
    signed char ret;
    int j;
    int i;

    if (rno == 0) {
        switch (DAT_004be2e0) {
        case 1:
            DAT_0055f830.area_init(&DAT_00481a20, 1);
            NPC_Gauge_on(15);
            NPC_Gauge_on(17);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 1:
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
                DAT_004ea16c |= 0x8000;
            }
            break;
        }
    }
}

#endif
