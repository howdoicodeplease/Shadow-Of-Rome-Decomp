// Recovered from c_result_task.cpp: move_init at 0x3dd360, 624 bytes.
// globals near 0x4be200 as one GAME_WORK struct so stores alias; j declared before i

// classRESULT_TASK::move_init at 0x3dd360, 624 bytes.

#ifndef RECOVERED_MOVE_INIT_CPP
#define RECOVERED_MOVE_INIT_CPP

struct PL_ITEM {
    short id;
    short num;
    short m4;
    unsigned short m6;
};

struct PL_INFO {
    unsigned short id;              // +0x00
    unsigned char _pad_2[0x1a];
    PL_ITEM item[13];               // +0x1c
    unsigned char _pad_84[4];
};

struct GAME_WORK {
    unsigned char _pad_0[0xe8];
    unsigned short m2e8;            // +0xe8
    unsigned char _pad_ea[0xfc - 0xea];
    unsigned char m2fc;             // +0xfc
    unsigned char _pad_fd;
    unsigned char m2fe;             // +0xfe
    unsigned char _pad_ff[0x104 - 0xff];
    unsigned char m304;             // +0x104
    unsigned char _pad_105[3];
    unsigned short m308;            // +0x108
    unsigned char m30a;             // +0x10a
    unsigned char m30b;             // +0x10b
    unsigned char _pad_10c[0x138 - 0x10c];
    PL_INFO pl[4];                  // +0x138
    unsigned short m358;
    short m35a;                     // +0x35a
};

struct STAGE_TBL {
    short salvo_id;                 // +0x0
    unsigned short m2;              // +0x2
    unsigned char _pad_4[6];
};

struct BATTLE_REC {
    int Score;                      // +0x0
    unsigned char Rank;             // +0x4
    unsigned char Flag;             // +0x5
    unsigned char _pad_6[2];
};

struct CAREER {
    unsigned char _pad_0[0x20];
    BATTLE_REC Battle[(0x180 - 0x20) / 8];
};

class classRESULT_TASK {
public:
    unsigned char mMode;
    unsigned char mStep;            // +0x1
    unsigned char _pad_2[6];
    unsigned short m8;
    unsigned short mA;
    unsigned char _pad_c[0xc8 - 0xc];
    unsigned int mFlag;             // +0xc8
    void move_init();
};

extern GAME_WORK DAT_004be200;
extern STAGE_TBL DAT_004af044[];
extern unsigned int DAT_00551418[];
extern CAREER DAT_00551400[];
extern signed char DAT_00552656;
extern int DAT_00552660;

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

void classRESULT_TASK::move_init()
{
    int j;
    int i;

    mStep = 1;
    mA = 0;
    m8 = 0;
    if (DAT_004af044[DAT_004be200.m2fe].salvo_id >= 0 && !(mFlag & 0x40)) {
        DAT_00551418[(unsigned int)DAT_004af044[DAT_004be200.m2fe].salvo_id >> 5] |= 1 << (DAT_004af044[DAT_004be200.m2fe].salvo_id & 0x1f);
    }
    if (!(mFlag & 0x80)) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 13; j++) {
                DAT_004be200.pl[i].item[j].id = -1;
                DAT_004be200.pl[i].item[j].num = 0;
                DAT_004be200.pl[i].item[j].m6 = 0xffff;
            }
            if (pl_group((DAT_004be200.pl[i].id >> 4) & 0xf) == 1) {
                DAT_004be200.pl[i].item[12].id = DAT_004be200.m35a;
                DAT_004be200.pl[i].item[12].num = 0;
                DAT_004be200.pl[i].item[12].m6 = 0xffff;
            }
        }
        DAT_004be200.m2fc = 0;
    }
    DAT_004be200.m30b = DAT_004af044[DAT_004be200.m2fe].m2;
    DAT_004be200.m308 = DAT_004be200.m2e8;
    DAT_004be200.m30a = 0;
    DAT_00551400[DAT_004be200.m304].Battle[DAT_004be200.m2fe].Flag = 1;
    if (DAT_00552656 >= 0 && DAT_00552656 < 5 &&
        DAT_00551400[DAT_004be200.m304].Battle[DAT_004be200.m2fe].Rank < DAT_00552656) {
        DAT_00551400[DAT_004be200.m304].Battle[DAT_004be200.m2fe].Rank = DAT_00552656;
    }
    if (DAT_00551400[DAT_004be200.m304].Battle[DAT_004be200.m2fe].Score < DAT_00552660) {
        DAT_00551400[DAT_004be200.m304].Battle[DAT_004be200.m2fe].Score = DAT_00552660;
    }
}

#endif
