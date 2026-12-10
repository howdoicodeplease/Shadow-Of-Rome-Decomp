// Recovered from area024.cpp: area024_prog at 0x37a480, 1864 bytes.
// group3 clean C

#ifndef RECOVERED_AREA024_PROG_CPP
#define RECOVERED_AREA024_PROG_CPP

class classAREA;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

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

struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
};
extern GAME_FLAG DAT_00552230;
#define FLAG (DAT_00552230.mFlag)
#define DAT_00552504 (DAT_00552230.m2d4)
#define DAT_00552505 (DAT_00552230.m2d5)

extern BACKUP_TABLE DAT_004be200;
extern short DAT_004be2e0;
extern short DAT_004be2e4;
extern unsigned char DAT_004be304;
extern unsigned char DAT_004be2fc;
extern unsigned char DAT_004be2fa;
extern unsigned char DAT_004be2f8;
extern short DAT_004be55a;
extern short DAT_00555698;
extern unsigned char DAT_00552526;
extern unsigned char DAT_004e8080[];
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004b1690 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1eb8 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1ebc __attribute__((section(".sdata")));
extern unsigned char DAT_004b1ec0 __attribute__((section(".sdata")));

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" ACT_ATR_PARAM *data_get(void *, unsigned char, unsigned char, unsigned char);
extern "C" void *act_atr_check(void *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" void secall_clear__FUc(unsigned char);
extern "C" void Torch_SE_Controler_024__Fi(int);
extern "C" unsigned char Tabans_speech_control1__FUc(unsigned char);
extern "C" unsigned char Tabans_speech_control2__FUc(unsigned char);
extern "C" unsigned char Tabans_speech_control3__FUc(unsigned char);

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

void area024_prog(classAREA *pArea, int rno)
{
    float pos[4];
    ACT_ATR_PARAM *ptr;
    int i, j;

    pos[0] = 35.0f;
    pos[1] = 12.0f;
    pos[2] = -1547.0f;
    pos[3] = 1.0f;

    if (rno == 0) {
        if (DAT_004be304 != 3) {
            if ((ptr = data_get(DAT_004e8080, 9, 2, 1))) ptr->mFlag |= 2;
        }
        switch (DAT_004be2e0) {
        case 0:
            se_call(0x280c00, 576, 0, 0, 0, 0);
            se_call(0x100c00, 589, pos, 0, 0, 0);
            DAT_004b1690 = 0;
            if (DAT_00552505 < 37) {
                DAT_00552505 = 37;
                DAT_00552504 = 1;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 37) {
                if (DAT_00552504 < 1) {
                    DAT_00552504 = 1;
                    FLAG[1] &= ~0x2000000;
                }
            }
            if (DAT_00552505 == 37) {
                FLAG[1] |= 0x100000;
            }
            Torch_SE_Controler_024__Fi(1);
            break;
        case 1:
            se_call(0x280c00, 576, 0, 0, 0, 0);
            break;
        case 2:
            DAT_004b1eb8 = 0;
            DAT_004b1ebc = 0;
            DAT_004b1ec0 = 0;
            FLAG[1] &= ~0x200;
            Tabans_speech_control1__FUc(0);
            Tabans_speech_control2__FUc(0);
            Tabans_speech_control3__FUc(0);
            if ((ptr = data_get(DAT_004e8080, 5, 1, 255))) ptr->mFlag &= ~2;
            if ((ptr = data_get(DAT_004e8080, 5, 2, 255))) ptr->mFlag &= ~2;
            if ((ptr = data_get(DAT_004e8080, 5, 3, 255))) ptr->mFlag &= ~2;
            for (j = 0; j < 4; j++) {
                for (i = 0; i < 13; i++) {
                    DAT_004be200.slots[j].equip_wep[i].id = -1;
                    DAT_004be200.slots[j].equip_wep[i].kind = 0;
                    DAT_004be200.slots[j].equip_wep[i].life = 0xffff;
                }
                if (pl_item_lv(&DAT_004be200.slots[j]) == 1) {
                    DAT_004be200.slots[j].equip_wep[12].id = *(short *)&DAT_004be200.slots[4].kind;
                    DAT_004be200.slots[j].equip_wep[12].kind = 0;
                    DAT_004be200.slots[j].equip_wep[12].life = 0xffff;
                }
            }
            DAT_004be2fc = 0;
            if (DAT_004b1690) {
                se_call(0x280c00, 576, 0, 0, 0, 0);
                se_call(0x100c00, 589, pos, 0, 0, 0);
            }
            Torch_SE_Controler_024__Fi(1);
            break;
        case 5:
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            Torch_SE_Controler_024__Fi(rno);
            if (act_atr_check(DAT_004e8080, 0, 5, 4, 255)) {
                DAT_004be2e4 = 1;
                DAT_004ea16c |= 0x8000;
                secall_clear__FUc(3);
            }
            break;
        case 2:
            if (DAT_00552526) {
                DAT_004be2fa = 0;
                DAT_004be2f8 = 8;
                DAT_00555698 = 0;
                DAT_004ea16c |= 0x800;
                secall_clear__FUc(1);
                DAT_004b1690 = 1;
            } else if (act_atr_check(DAT_004e8080, 0, 5, 0, 255)) {
                DAT_004ea16c |= 0x8000;
                secall_clear__FUc(1);
            } else if (act_atr_check(DAT_004e8080, 0, 5, 1, 255)) {
                DAT_004b1eb8 = 1;
                if ((ptr = data_get(DAT_004e8080, 5, 1, 255))) ptr->mFlag |= 2;
            } else if (act_atr_check(DAT_004e8080, 0, 5, 2, 255)) {
                DAT_004b1ebc = 1;
                if ((ptr = data_get(DAT_004e8080, 5, 2, 255))) ptr->mFlag |= 2;
            } else if (act_atr_check(DAT_004e8080, 0, 5, 3, 255)) {
                DAT_004b1ec0 = 1;
                if ((ptr = data_get(DAT_004e8080, 5, 3, 255))) ptr->mFlag |= 2;
            } else {
                if (DAT_004b1eb8) DAT_004b1eb8 = Tabans_speech_control1__FUc(1);
                if (DAT_004b1ebc) DAT_004b1ebc = Tabans_speech_control2__FUc(1);
                if (DAT_004b1ec0) DAT_004b1ec0 = Tabans_speech_control3__FUc(1);
                se_call(0x100c00, 589, pos, 4, 0, 0);
                Torch_SE_Controler_024__Fi(rno);
            }
            break;
        case 5:
            break;
        }
    }
}

#endif
