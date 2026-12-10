// Recovered from area088.cpp: area088_prog at 0x3cdf60, 1040 bytes.

#ifndef RECOVERED_AREA088_PROG_CPP
#define RECOVERED_AREA088_PROG_CPP

class classACT_ATR;
class classLOCKON_MAN;
class classWORLD_ROUTE;
class classCOLOSSEUM;
struct COLOSSEUM_INFO;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short Flags;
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
    unsigned char m1;
    unsigned char m2;
};

extern classLOCKON_MAN DAT_004e7080;
extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_00485260;
extern classWORLD_ROUTE DAT_00526f50;
extern classACT_ATR DAT_004e8080;
extern unsigned char DAT_004be200[];
extern short DAT_004be55a;
extern unsigned char DAT_004be2fc;
extern short DAT_0055f8f4;
extern unsigned char DAT_0055f8e7;
extern unsigned int DAT_00552230;
extern unsigned int DAT_00552244;

extern "C" void pl_check_model_set__15classLOCKON_MANFi(classLOCKON_MAN *, int);
extern "C" void area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(classCOLOSSEUM *, COLOSSEUM_INFO *, int);
extern "C" int move__14classCOLOSSEUMFi(classCOLOSSEUM *, int);
extern "C" void *area_suspend__16classWORLD_ROUTEFii(classWORLD_ROUTE *, int, int);
extern "C" void *area_resume__16classWORLD_ROUTEFii(classWORLD_ROUTE *, int, int);
extern "C" ACT_ATR_PARAM *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);

static inline unsigned char item_lv(unsigned short kind)
{
    return (((kind >> 4) & 0xf) == 0 || ((kind >> 4) & 0xf) == 3) ? (unsigned char)0
         : (((kind >> 4) & 0xf) == 1 ? (unsigned char)1 : (unsigned char)2);
}

void area088_prog(classAREA *pArea, int rno)
{
    ACT_ATR_PARAM *pAtr;
    int j;
    int i;

    if (rno == 0) {
        pl_check_model_set__15classLOCKON_MANFi(&DAT_004e7080, 0);
        area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(&DAT_0055f830, &DAT_00485260, 1);
        DAT_0055f8f4 = 0;
        DAT_0055f8e7 = 0;
        DAT_00552230 &= ~0x80;
        DAT_00552244 &= ~8;
        area_suspend__16classWORLD_ROUTEFii(&DAT_00526f50, -1, 105);
        pArea->m1 = 0;
        area_suspend__16classWORLD_ROUTEFii(&DAT_00526f50, -1, 80);
        area_suspend__16classWORLD_ROUTEFii(&DAT_00526f50, -1, 81);
        area_suspend__16classWORLD_ROUTEFii(&DAT_00526f50, -1, 116);
        area_suspend__16classWORLD_ROUTEFii(&DAT_00526f50, -1, 117);
        pArea->m2 = 0;
    } else {
        if (act_atr_check(&DAT_004e8080, 0, 5, 1, 255)) {
            DAT_0055f8e7 = 0;
            DAT_0055f8f4 = 1;
            if ((pAtr = data_get(&DAT_004e8080, 5, 1, 255))) {
                pAtr->Flags |= 2;
            }
            if ((pAtr = data_get(&DAT_004e8080, 5, 2, 255))) {
                pAtr->Flags |= 2;
            }
        }
        if (act_atr_check(&DAT_004e8080, 0, 5, 2, 255)) {
            DAT_0055f8e7 = 0;
            DAT_0055f8f4 = 1;
            if ((pAtr = data_get(&DAT_004e8080, 5, 1, 255))) {
                pAtr->Flags |= 2;
            }
            if ((pAtr = data_get(&DAT_004e8080, 5, 2, 255))) {
                pAtr->Flags |= 2;
            }
        }
        if ((DAT_00552244 & 8) && pArea->m1 == 0) {
            pArea->m1 = 1;
            area_resume__16classWORLD_ROUTEFii(&DAT_00526f50, -1, 105);
        }
        if ((DAT_00552230 & 0x80) && pArea->m2 == 0) {
            pArea->m2 = 1;
            area_resume__16classWORLD_ROUTEFii(&DAT_00526f50, -1, 80);
            area_resume__16classWORLD_ROUTEFii(&DAT_00526f50, -1, 81);
            area_resume__16classWORLD_ROUTEFii(&DAT_00526f50, -1, 116);
            area_resume__16classWORLD_ROUTEFii(&DAT_00526f50, -1, 117);
        }
        if ((signed char)move__14classCOLOSSEUMFi(&DAT_0055f830, 0)) {
            for (i = 0; i < 4; i++) {
                PL_DATA *pPl = (PL_DATA *)(DAT_004be200 + i * 0x88);
                for (j = 0; j < 13; j++) {
                    pPl->slot[j].no = -1;
                    pPl->slot[j].num = 0;
                    pPl->slot[j].flag = 0xffff;
                }
                if (item_lv(pPl->kind) == 1) {
                    pPl->slot[12].no = DAT_004be55a;
                    pPl->slot[12].num = 0;
                    pPl->slot[12].flag = 0xffff;
                }
            }
            DAT_004be2fc = 0;
            area_jump_req_set(pArea, 4, 7, 29, 255);
        }
    }
}

#endif
