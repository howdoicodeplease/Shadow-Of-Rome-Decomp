// Recovered from area0c0.cpp: area0c0_prog at 0x3d9e40, 656 bytes.
// group3 clean C

#ifndef RECOVERED_AREA0C0_PROG_CPP
#define RECOVERED_AREA0C0_PROG_CPP

// area0c0_prog at 0x3d9e40, 656 bytes (area0c0.cpp).

class classAREA;
struct AREA_FIRE_TBL;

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
extern unsigned char DAT_004be2fc;
extern GAME_FLAG DAT_00552230;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern AREA_FIRE_TBL DAT_00485920;

void Pl_wep_set(unsigned char, unsigned char, unsigned char);
void Area_fire_set(AREA_FIRE_TBL *, unsigned int);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_0c0_49(int);

#define FLAG (DAT_00552230.mFlag)
#define VFLAG(n) (*(volatile unsigned int *)&DAT_00552230.mFlag[n])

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

void area0c0_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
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
        Area_fire_set(&DAT_00485920, 128);
        se_call(0x2f0c00, 0xc00, 0, 0, 0, 0);
        Torch_SE_Controler_0c0_49(rno);
        if (DAT_00552505 < 69) {
            DAT_00552504 = 0;
            DAT_00552505 = 69;
            VFLAG(1) &= ~0x100000;
            VFLAG(1) &= ~0x200000;
            VFLAG(1) &= ~0x400000;
            VFLAG(1) &= ~0x800000;
            VFLAG(1) &= ~0x1000000;
            VFLAG(1) &= ~0x2000000;
        } else if (DAT_00552505 == 69 && DAT_00552504 < 0) {
            DAT_00552504 = 0;
            FLAG[1] &= ~0x2000000;
        }
    } else {
        Torch_SE_Controler_0c0_49(rno);
    }
}

#endif
