// Recovered from area0b7.cpp: area0b7_init at 0x351920, 1424 bytes.
// area0b7_init

#ifndef RECOVERED_AREA0B7_INIT_CPP
#define RECOVERED_AREA0B7_INIT_CPP

// area0b7_init at 0x351920, 1424 bytes (area0b7.cpp). Sets up area 0b7 by
// scene: the opening scenes start the ambient sound, open a door and start
// the torch sounds; scene 3 creates the area's effect, clears its flags and
// advances the story stage; scene 2 turns on four lights; scene 4 resets
// every player's equipment slots (except slot 10, and gives the item-level-1
// characters their slot-12 item), then opens one of two doors by item 138.
// Every scene ends by closing door (3,4) and setting the virtual wall.

#include "include/vu0.h"

class classSAVEDATA;
class classSCENARIO;
class classACT_ATR;
class classLIGHT;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short Flags;          // +0x04
};

class classAREA {
public:
    unsigned char _pad_0[0x10];
    void * mpEfc;                  // +0x10
    unsigned char mCol[4];         // +0x14
};

struct EQUIP_SLOT {
    short no;                      // +0x0
    short num;                     // +0x2
    short _pad_4;
    unsigned short flag;           // +0x6
};

struct PL_DATA {
    unsigned char _pad_0[0x138];
    unsigned short kind;           // +0x138
    unsigned char _pad_13a[0x154 - 0x13a];
    EQUIP_SLOT slot[13];           // +0x154
};

extern classSAVEDATA DAT_00551c00;
extern classACT_ATR DAT_004e8080;
extern classLIGHT DAT_00503b80;
extern unsigned char DAT_00547280[];
// Player records, 0x88 bytes apart; the fields used here sit past the first.
extern unsigned char DAT_004be200[];
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be338;
extern short DAT_004be55a;
extern unsigned char DAT_004be2fc;
extern volatile unsigned int DAT_00552234;
extern volatile unsigned int DAT_00552548;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;

extern "C" unsigned short get_scene_no(classSAVEDATA *, unsigned short);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" ACT_ATR_PARAM * data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" void * create(void *, int, int);
extern "C" void set_active__10classLIGHTFUib(classLIGHT *, unsigned int, bool);
extern "C" unsigned char item_check__13classSCENARIOFUcUi(classSAVEDATA *, unsigned char, unsigned int);
void Torch_SE_Controler_0b7(int);
void Torch_SE_Controler_0b7_Small(int);
void Virtual_wall_set_ex(int, int, float, float, float, short, float, float, float, int);

static inline unsigned char item_lv(unsigned short kind)
{
    return (((kind >> 4) & 0xf) == 0 || ((kind >> 4) & 0xf) == 3) ? (unsigned char)0
         : (((kind >> 4) & 0xf) == 1 ? (unsigned char)1 : (unsigned char)2);
}

static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

static inline void STAGE_SET_B(unsigned char stage, unsigned char sub)
{
    if (DAT_00552505 < stage) {
        DAT_00552505 = stage;
        DAT_00552504 = sub;
        DAT_00552234 &= ~0x100000;
        DAT_00552234 &= ~0x200000;
        DAT_00552234 &= ~0x400000;
        DAT_00552234 &= ~0x800000;
        DAT_00552234 &= ~0x1000000;
        DAT_00552234 &= ~0x2000000;
    } else if (DAT_00552505 == stage && DAT_00552504 < sub) {
        DAT_00552504 = sub;
        DAT_00552234 &= ~0x2000000;
    }
}

void area0b7_init(classAREA * pArea, int rno)
{
    ACT_ATR_PARAM * pAtr;
    int j;
    int i;

    switch (get_scene_no(&DAT_00551c00, DAT_004be2e8)) {
    case 0:
    case 1:
        se_call(0x260c00, 2928, 0, 0, 0, 0);
        if ((pAtr = data_get(&DAT_004e8080, 9, 0, 1))) {
            pAtr->Flags |= 2;
        }
        Torch_SE_Controler_0b7(rno);
        Torch_SE_Controler_0b7_Small(rno);
        break;
    case 3:
        pArea->mpEfc = create(DAT_00547280, 21, 1);
        pArea->mCol[0] = 128;
        pArea->mCol[1] = 128;
        pArea->mCol[2] = 128;
        pArea->mCol[3] = 128;
        DAT_00552548 &= ~1;
        DAT_00552548 &= ~2;
        DAT_00552548 &= ~4;
        DAT_00552548 &= ~8;
        STAGE_SET_B(64, 2);
        break;
    case 2:
        set_active__10classLIGHTFUib(&DAT_00503b80, 8, 0);
        set_active__10classLIGHTFUib(&DAT_00503b80, 9, 0);
        set_active__10classLIGHTFUib(&DAT_00503b80, 10, 0);
        set_active__10classLIGHTFUib(&DAT_00503b80, 11, 0);
        se_call(0x260c00, 2928, 0, 0, 0, 0);
        break;
    case 4:
        for (i = 0; i < 4; i++) {
            PL_DATA * pPl = (PL_DATA *)(DAT_004be200 + i * 0x88);
            for (j = 0; j < 13; j++) {
                if (j != 10) {
                    pPl->slot[j].no = -1;
                    pPl->slot[j].num = 0;
                    pPl->slot[j].flag = 0xffff;
                }
            }
            if (item_lv(pPl->kind) == 1) {
                pPl->slot[12].no = DAT_004be55a;
                pPl->slot[12].num = 0;
                pPl->slot[12].flag = 0xffff;
            }
        }
        DAT_004be2fc = 2;
        if (item_check__13classSCENARIOFUcUi(&DAT_00551c00, pl_item_lv(), 138)) {
            if ((pAtr = data_get(&DAT_004e8080, 9, 0, 1))) {
                pAtr->Flags &= ~2;
            }
            if ((pAtr = data_get(&DAT_004e8080, 5, 2, 0))) {
                pAtr->Flags |= 2;
            }
        } else {
            if ((pAtr = data_get(&DAT_004e8080, 9, 0, 1))) {
                pAtr->Flags |= 2;
            }
            if ((pAtr = data_get(&DAT_004e8080, 5, 2, 0))) {
                pAtr->Flags &= ~2;
            }
        }
        Torch_SE_Controler_0b7(rno);
        Torch_SE_Controler_0b7_Small(rno);
        break;
    }
    if ((pAtr = data_get(&DAT_004e8080, 3, 4, 255))) {
        pAtr->Flags |= 2;
    }
    Virtual_wall_set_ex(0, 3, 4.0f, -260.0f, -2133.0f, 0, 50.0f, 1500.0f, 800.0f, 0);
}

#endif
