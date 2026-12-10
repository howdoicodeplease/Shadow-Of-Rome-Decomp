// Recovered from area0f4.cpp: area0f4_prog at 0x3ff520, 1512 bytes.
// group3 clean C

#ifndef RECOVERED_AREA0F4_PROG_CPP
#define RECOVERED_AREA0F4_PROG_CPP

// area0f4_prog at 0x3ff520, 1512 bytes (area0f4.cpp).

class classOBJ_MODEL;
struct COLOSSEUM_INFO;

class classAREA {
public:
    unsigned char mMode;            // +0x0
    unsigned char mSub;             // +0x1
    unsigned char _pad_2[6];
    short mTimer;                   // +0x8
    short mA;                       // +0xa
    int area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};

class classWEAPON {
public:
    int throw_param_set(int, classOBJ_MODEL *);
};
class classSAVEDATA {
public:
    void Save_RestartData(void);
    void pl_body_reset(void);
};
class classCOLOSSEUM {
public:
    void init(void);
    void area_init(COLOSSEUM_INFO *, int);
    int move(int);
};
class classAUDIENCE {
public:
    int salvo_area_check(unsigned short, unsigned char);
    int omake_rank_check(unsigned short, int);
};

struct PL_ENT {
    short m0;
    short m2;
    short m4;
    unsigned short m6;
};

struct PL_INFO {
    unsigned short m0;
    char pad0[0x1c - 2];
    PL_ENT mEnt[13];
    char pad1[0x88 - 0x1c - 13 * 8];
};

struct GAME_DATA {
    char pad0[0x138];
    PL_INFO mPl[4];
    char pad1[2];
    short m55a;
};

struct GAME_FLAG {
    unsigned int mFlag[0xb5];
};

extern GAME_DATA DAT_004be200;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2fc;
extern unsigned char DAT_004be319;
extern int DAT_004be32c;
extern GAME_FLAG DAT_00552230;
extern classSAVEDATA DAT_005542c0;
extern classSAVEDATA DAT_00551c00;
extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_00495570;
extern classAUDIENCE DAT_004fe920;
extern unsigned char DAT_00551402;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern signed char DAT_0055f84a;
extern unsigned char DAT_00552656;
extern int DAT_00552660;
extern int DAT_00552664;
extern float DAT_00495670[];
extern float DAT_00495680[];
extern float DAT_00495690[];
extern float DAT_004956a0[];
extern float DAT_004956b0[];
extern int DAT_004b2058 __attribute__((section(".sdata")));
extern int DAT_004b205c __attribute__((section(".sdata")));
extern int DAT_004b2064 __attribute__((section(".sdata")));
extern int DAT_004b2068 __attribute__((section(".sdata")));
extern int DAT_004b206c __attribute__((section(".sdata")));
extern int DAT_004b2070 __attribute__((section(".sdata")));
extern int DAT_004b2074 __attribute__((section(".sdata")));
extern int DAT_004b2078 __attribute__((section(".sdata")));
extern int DAT_004b207c __attribute__((section(".sdata")));

void Pl_wep_set(unsigned char, unsigned char, unsigned char);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Colosseum_Ext_Cockpit(unsigned char, unsigned int, unsigned int, unsigned int);
classWEAPON *Weapon_set(int, int, int, float *, int, int);
int a0f4_duck_num_disp(classAREA *);
void a0f4_duck_cheer_voice(classAREA *);
int a0f4_duck_ganerator(classAREA *);

#define FLAG (DAT_00552230.mFlag)

static inline bool pl_kind_is_main(unsigned int k)
{
    bool b = true;
    if (k != 0 && k != 3) b = false;
    return b;
}

static inline unsigned char pl_item_lv(unsigned int k)
{
    return pl_kind_is_main(k) ? (unsigned char)0
                              : (k == 1 ? (unsigned char)1 : (unsigned char)2);
}

void area0f4_prog(classAREA *pArea, int rno)
{
    classWEAPON *pWep;

    if (rno == 0) {
        DAT_004be32c = 0;
        DAT_005542c0.Save_RestartData();
        FLAG[0] &= ~0x2000000;
        DAT_00551c00.pl_body_reset();
        int j, i;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 13; j++) {
                DAT_004be200.mPl[i].mEnt[j].m0 = -1;
                DAT_004be200.mPl[i].mEnt[j].m2 = 0;
                DAT_004be200.mPl[i].mEnt[j].m6 = 0xffff;
            }
            if (pl_item_lv((DAT_004be200.mPl[i].m0 >> 4) & 0xf) == 1) {
                DAT_004be200.mPl[i].mEnt[12].m0 = DAT_004be200.m55a;
                DAT_004be200.mPl[i].mEnt[12].m2 = 0;
                DAT_004be200.mPl[i].mEnt[12].m6 = 0xffff;
            }
        }
        DAT_004be2fc = 0;
        Pl_wep_set(0, 0, 45);
        DAT_0055f830.init();
        DAT_0055f830.area_init(&DAT_00495570, 1);
        pArea->mMode = 0;
        pArea->mSub = 0;
        if (DAT_00551402 == 2) {
            pArea->mTimer = DAT_004fe920.salvo_area_check(DAT_004be2e8, 5) * 50;
        } else {
            pArea->mTimer = DAT_004fe920.salvo_area_check(DAT_004be2e8, 5) * 60;
        }
        pArea->mA = 0;
        DAT_004b2058 = 1;
        DAT_004b2068 = 4;
        DAT_004b205c = 0;
        DAT_004b2064 = 0;
        DAT_004b2070 = 0;
        DAT_004b2074 = 0;
        DAT_004b2078 = 0;
        DAT_004b206c = DAT_004be32c;
        DAT_004b207c = 0;
        DAT_0055f830.move(0);
        DAT_004ea168 |= 0x800;
    } else {
        switch (pArea->mMode) {
        case 0:
            DAT_0055f830.move(1);
            if (!(DAT_004ea16c & 4)) {
                DAT_004ea168 &= ~0x800;
                pArea->mMode = 1;
            }
            break;
        case 1:
            a0f4_duck_ganerator(pArea);
            switch (pArea->mTimer) {
            case 7200:
                if ((pWep = Weapon_set(146, 0, 0, DAT_00495670, 0, 6)) != 0) {
                    pWep->throw_param_set(5, 0);
                }
                if ((pWep = Weapon_set(6, 0, 0, DAT_00495680, 0, 6)) != 0) {
                    pWep->throw_param_set(5, 0);
                }
                se_call(0x44000c00, 244, 0, 0, 0, 0);
                break;
            case 1800:
                if ((pWep = Weapon_set(214, 0, 0, DAT_00495690, 0, 6)) != 0) {
                    pWep->throw_param_set(5, 0);
                }
                if ((pWep = Weapon_set(226, 0, 0, DAT_004956a0, 0, 6)) != 0) {
                    pWep->throw_param_set(5, 0);
                }
                if ((pWep = Weapon_set(215, 0, 0, DAT_004956b0, 0, 6)) != 0) {
                    pWep->throw_param_set(5, 0);
                }
                se_call(0x44000c00, 244, 0, 0, 0, 0);
                se_call(0x10000c00, 244, 0, 0, 0, 0);
                break;
            }
            if (DAT_00551402 == 2) {
                Colosseum_Ext_Cockpit(0, pArea->mTimer * 6 / 5, 599, 0);
            } else {
                Colosseum_Ext_Cockpit(0, pArea->mTimer, 599, 0);
            }
            if (pArea->mTimer <= 0) {
                DAT_004ea168 |= 0x800;
                DAT_0055f84a = 1;
                DAT_004be319 = 1;
                pArea->mMode = 2;
            } else {
                pArea->mTimer--;
                DAT_0055f830.move(1);
            }
            break;
        case 2:
            Colosseum_Ext_Cockpit(8, 0, 0, 0);
            if (DAT_0055f830.move(1)) {
                DAT_00552656 = DAT_004fe920.omake_rank_check(DAT_004be2e8, DAT_004be32c);
                DAT_00552660 = 0;
                DAT_00552664 = 0;
                pArea->area_jump_req_set(4, 7, 36, 255);
            }
            break;
        }
    }
    a0f4_duck_cheer_voice(pArea);
    a0f4_duck_num_disp(pArea);
}

#endif
