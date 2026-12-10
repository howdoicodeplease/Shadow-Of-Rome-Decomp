// Recovered from area056.cpp: area056_prog at 0x2ee9c0, 888 bytes.
// group3 clean C

#ifndef RECOVERED_AREA056_PROG_CPP
#define RECOVERED_AREA056_PROG_CPP

class classAREA {
public:
    unsigned char m0;               // +0x0
    unsigned char _pad_1[7];
    short m8;                       // +0x8
};

struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
};
extern GAME_FLAG DAT_00552230;
#define FLAG (DAT_00552230.mFlag)
#define DAT_00552504 (DAT_00552230.m2d4)
#define DAT_00552505 (DAT_00552230.m2d5)

struct WEP_SEARCH {
    unsigned char _pad_0[7];
    unsigned char m7;               // +0x7
    unsigned char _pad_8[4];
    void *mC;                       // +0xc
    unsigned char _pad_10[4];
    short m14;                      // +0x14
};

struct ENEMY_MAN {
    unsigned char _pad_0[0xe];
    short mE;                       // +0xe
};

extern short DAT_004be2e0;
extern int DAT_005558d0;
extern ENEMY_MAN DAT_004e7ce0;
extern unsigned char DAT_00478d30[];
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern WEP_SEARCH DAT_0055f8e0;
extern unsigned char DAT_004760f0[];
extern unsigned char DAT_00552212;
extern short DAT_004f5742;
extern unsigned int DAT_00552548;
extern unsigned char DAT_004e69e0[];

extern "C" void Torch_SE_Controler_056__Fi(int);
extern "C" void unit_set_area_by_file(void *, int, int, int);
extern "C" void enemy_set_by_file(void *, int);
extern "C" void append_info_entry(void *, void *);
extern "C" void NPC_Gauge_on(unsigned char);
extern "C" int search_weapon_count(void *);
extern "C" int work_num_get(void *, int, int);
extern "C" void append_set_reset(void *);

void area056_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        DAT_005558d0 = 1;
        switch (DAT_004be2e0) {
        case 0:
            unit_set_area_by_file(&DAT_004e7ce0, 0, -1, 1);
            Torch_SE_Controler_056__Fi(rno);
            break;
        case 2:
            enemy_set_by_file(&DAT_004e7ce0, 1);
            append_info_entry(&DAT_004e7ce0, DAT_00478d30);
            DAT_004e7ce0.mE = 60;
            DAT_004ea168 |= 0x4000000;
            NPC_Gauge_on(7);
            DAT_0055f8e0.m14 = 0;
            DAT_0055f8e0.mC = DAT_004760f0;
            DAT_0055f8e0.m7 = 0;
            if (DAT_00552505 == 18) {
                FLAG[1] |= 0x200000;
            }
            if (DAT_00552505 < 18) {
                DAT_00552505 = 18;
                DAT_00552504 = 2;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 18) {
                if (DAT_00552504 < 2) {
                    DAT_00552504 = 2;
                    FLAG[1] &= ~0x2000000;
                }
            }
            Torch_SE_Controler_056__Fi(rno);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            if (pArea->m0 == 0) {
                if (DAT_00552212 & 4) {
                    pArea->m0++;
                    pArea->m8 = 30;
                } else if (FLAG[10] & 0x20000) {
                    pArea->m0++;
                    pArea->m8 = 30;
                }
            } else if (pArea->m8 != 0) {
                pArea->m8--;
            } else if (DAT_004f5742 == 0) {
                DAT_004ea16c |= 0x8000;
            }
            Torch_SE_Controler_056__Fi(rno);
            break;
        case 2:
            DAT_00552548 &= ~1;
            if (search_weapon_count(&DAT_0055f8e0) < 5 && work_num_get(DAT_004e69e0, 2, 4) == 0) {
                append_set_reset(&DAT_004e7ce0);
                DAT_00552548 |= 1;
            }
            Torch_SE_Controler_056__Fi(rno);
            break;
        }
    }
}

#endif
