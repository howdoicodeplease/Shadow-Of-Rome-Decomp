// Recovered from area0f3.cpp: area0f3_prog at 0x3fe7e0, 1448 bytes.

#ifndef RECOVERED_AREA0F3_PROG_CPP
#define RECOVERED_AREA0F3_PROG_CPP

class classACT_ATR;
class classWORK_MAN;
class classSAVEDATA;
class classCOLOSSEUM;
class classAUDIENCE;
struct COLOSSEUM_INFO;
struct AREA_FIRE_TBL;

class classPLAYER {
public:
    char pad0[0x30];
    unsigned long m30;
    char pad38[0x4da - 0x38];
    short m4da;
};

struct EQUIP_SLOT {
    short no;
    short num;
    short _pad_4;
    unsigned short flag;
};

struct PL_DATA {
    unsigned char _pad_0[0x138];
    unsigned short kind;
    unsigned char _pad_13a[0x154 - 0x13a];
    EQUIP_SLOT slot[13];
};

class classAREA {
public:
    unsigned char m0;
    char pad1[3];
    unsigned char m4;
    char pad5[3];
    short m8;
};

extern classWORK_MAN DAT_004e69e0;
extern classSAVEDATA DAT_005542c0;
extern classSAVEDATA DAT_00551c00;
extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_00495360;
extern AREA_FIRE_TBL DAT_00494ea0;
extern classACT_ATR DAT_004e8080;
extern classAUDIENCE DAT_004fe920;
extern unsigned char DAT_004be200[];
extern unsigned short DAT_004be338;
extern short DAT_004be55a;
extern unsigned char DAT_004be2fc;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be319;
extern int DAT_004be328;
extern unsigned int DAT_00552230;
extern unsigned int DAT_004ea16c;
extern short DAT_004f5742;
extern unsigned char DAT_00552656;
extern int DAT_00552660;
extern int DAT_00552664;
extern unsigned char DAT_004b2050 __attribute__((section(".sdata")));

extern "C" classPLAYER *get_pl_work_adr__13classWORK_MANFiPA4_f(classWORK_MAN *, int, float (*)[4]);
extern "C" void Save_RestartData__13classSAVEDATAFv(classSAVEDATA *);
extern "C" void pl_body_reset__13classSAVEDATAFv(classSAVEDATA *);
extern "C" void init__14classCOLOSSEUMFv(classCOLOSSEUM *);
extern "C" void area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(classCOLOSSEUM *, COLOSSEUM_INFO *, int);
extern "C" int move__14classCOLOSSEUMFi(classCOLOSSEUM *, int);
extern "C" int item_sub__13classSCENARIOFUcUiUc(classSAVEDATA *, unsigned char, unsigned int, unsigned char);
extern "C" unsigned char item_check__13classSCENARIOFUcUi(classSAVEDATA *, unsigned char, unsigned int);
extern "C" unsigned char omake_rank_check__13classAUDIENCEFUsi(classAUDIENCE *, unsigned short, int);
extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
void Area_fire_set(AREA_FIRE_TBL *, unsigned int);
int Pl_life_set(classPLAYER *, int, int);
int Item_mess_queue(unsigned char, int, unsigned int);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_0f3_49(int);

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

void area0f3_prog(classAREA *pArea, int rno)
{
    classPLAYER *pPl = get_pl_work_adr__13classWORK_MANFiPA4_f(&DAT_004e69e0, 0, 0);
    int j;
    int i;

    Torch_SE_Controler_0f3_49(rno);
    if (rno == 0) {
        DAT_004b2050 = 0;
        DAT_004be328 = 0;
        Save_RestartData__13classSAVEDATAFv(&DAT_005542c0);
        pl_body_reset__13classSAVEDATAFv(&DAT_00551c00);
        pArea->m0 = 0;
        pArea->m8 = 0;
        pArea->m4 = 0;
        Area_fire_set(&DAT_00494ea0, 0x4c0);
        item_sub__13classSCENARIOFUcUiUc(&DAT_00551c00, pl_item_lv(), 24, 1);
        item_sub__13classSCENARIOFUcUiUc(&DAT_00551c00, pl_item_lv(), 27, 3);
        item_sub__13classSCENARIOFUcUiUc(&DAT_00551c00, pl_item_lv(), 28, 1);
        DAT_00552230 &= ~0x2000000;
        for (i = 0; i < 4; i++) {
            PL_DATA *pData = (PL_DATA *)(DAT_004be200 + i * 0x88);
            for (j = 0; j < 13; j++) {
                pData->slot[j].no = -1;
                pData->slot[j].num = 0;
                pData->slot[j].flag = 0xffff;
            }
            if (item_lv(pData->kind) == 1) {
                pData->slot[12].no = DAT_004be55a;
                pData->slot[12].num = 0;
                pData->slot[12].flag = 0xffff;
            }
        }
        DAT_004be2fc = 0;
        init__14classCOLOSSEUMFv(&DAT_0055f830);
        area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(&DAT_0055f830, &DAT_00495360, 1);
        se_call(0x500c00, 3888, 0, 0, 0, 0);
    } else {
        move__14classCOLOSSEUMFi(&DAT_0055f830, 0);
        switch (pArea->m0) {
        case 0:
            if (!(DAT_004ea16c & 4)) {
                pArea->m0 = 1;
            }
            break;
        case 1:
            if (pArea->m8 == 0) {
                if (!(pPl->m30 & 0x4fe)) {
                    pPl->m4da = 360;
                } else {
                    pArea->m0++;
                }
            } else {
                pArea->m8--;
            }
            break;
        case 2:
            if (!(pPl->m30 & 0x4fe)) {
                pArea->m0 = 1;
                pArea->m8 = 30;
            }
            break;
        }
        if (!(DAT_004ea16c & 4)) {
            if (pArea->m4-- == 0) {
                pArea->m4 = 2;
                Pl_life_set(pPl, -2, 0);
            }
            if (++DAT_004be328 > 0x34b84) {
                DAT_004be328 = 0x34b84;
            }
        }
        if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
            if (item_check__13classSCENARIOFUcUi(&DAT_00551c00, pl_item_lv(), 24)) {
                Item_mess_queue(24, 1, 1);
                se_call(0x160c00, 3888, 0, 0, 0, 0);
                DAT_004b2050 = 1;
            } else {
                Item_mess_queue(24, 1, 3);
            }
        }
        if (DAT_004b2050 && DAT_004f5742 == 0) {
            DAT_00552656 = omake_rank_check__13classAUDIENCEFUsi(&DAT_004fe920, DAT_004be2e8, DAT_004be328);
            DAT_00552660 = 0;
            DAT_004be319 = 1;
            DAT_00552664 = 0;
            area_jump_req_set(pArea, 4, 7, 35, 255);
        }
    }
}

#endif
