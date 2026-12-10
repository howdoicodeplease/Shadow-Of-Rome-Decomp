// Recovered from area076.cpp: area076_main at 0x36f250, 880 bytes.

#ifndef RECOVERED_AREA076_MAIN_CPP
#define RECOVERED_AREA076_MAIN_CPP

class classACT_ATR;
class classSAVEDATA;
class classCOLOSSEUM;
class classWORLD_ROUTE;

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

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
};

class classAREA;

extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classSAVEDATA DAT_00551c00;
extern classCOLOSSEUM DAT_0055f830;
extern classWORLD_ROUTE DAT_00526f50;
extern unsigned char DAT_004be200[];
extern unsigned short DAT_004be338;
extern short DAT_004be55a;
extern unsigned char DAT_004be2fc;
extern unsigned int DAT_00552234;
extern unsigned char DAT_0055f8e7;
extern short DAT_0055f8f4;
extern float DAT_004731f0[];
extern float DAT_00473200[];
extern float DAT_00473210[];
extern float DAT_00473220[];
extern float DAT_00473230[];
extern float DAT_00473240[];

extern "C" int move__14classCOLOSSEUMFi(classCOLOSSEUM *, int);
extern "C" unsigned char item_check__13classSCENARIOFUcUi(classSAVEDATA *, unsigned char, unsigned int);
extern "C" ACT_ATR_PARAM *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" void area_rect_suspend_set__16classWORLD_ROUTEFiiPfPf(classWORLD_ROUTE *, int, int, float *, float *);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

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

void area076_main(classAREA *pArea)
{
    ACT_ATR_PARAM *pAtr;
    float pos[4] __attribute__((aligned(16)));
    int j;
    int i;

    if ((signed char)move__14classCOLOSSEUMFi(&DAT_0055f830, 0)) {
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
        area_jump_req_set(pArea, 4, 7, 5, 255);
    }
    if (act_atr_check(&DAT_004e8080, 0, 5, 2, 255)) {
        DAT_0055f8e7 = 0;
        DAT_0055f8f4 = 1;
        if ((pAtr = data_get(&DAT_004e8080, 5, 2, 255))) pAtr->Flags |= 2;
    }
    if (act_atr_check(&DAT_004e8080, 1, 5, 1, 255)) {
        if (item_check__13classSCENARIOFUcUi(&DAT_00551c00, pl_item_lv(), 28)) {
            DAT_00552234 |= 0x4000000;
            DAT_0055f8e7 = 0;
            DAT_0055f8f4 = 2;
            if ((pAtr = data_get(&DAT_004e8080, 5, 1, 255))) pAtr->Flags |= 2;
            area_rect_suspend_set__16classWORLD_ROUTEFiiPfPf(&DAT_00526f50, 0, -1, DAT_004731f0, DAT_00473200);
            area_rect_suspend_set__16classWORLD_ROUTEFiiPfPf(&DAT_00526f50, 0, -1, DAT_00473210, DAT_00473220);
            area_rect_suspend_set__16classWORLD_ROUTEFiiPfPf(&DAT_00526f50, 0, -1, DAT_00473230, DAT_00473240);
            pos[0] = 3514.0f;
            pos[1] = 166.0f;
            pos[2] = -5402.0f;
            pos[3] = 1.0f;
            se_call(0x160c00, 1888, pos, 0, 0, 0);
        } else {
            DAT_004f0830.queue(30, 255, 0);
        }
    }
}

#endif
