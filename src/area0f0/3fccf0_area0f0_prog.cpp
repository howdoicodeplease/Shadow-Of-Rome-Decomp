// Recovered from area0f0.cpp: area0f0_prog at 0x3fccf0, 576 bytes.

#ifndef RECOVERED_AREA0F0_PROG_CPP
#define RECOVERED_AREA0F0_PROG_CPP

class classSAVEDATA;
class classCOLOSSEUM;
class classSALVO_CHECK;
struct COLOSSEUM_INFO;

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
    char pad0[0x10];
    int m10;
};

extern classSAVEDATA DAT_005542c0;
extern classSAVEDATA DAT_00551c00;
extern classCOLOSSEUM DAT_0055f830;
extern classSALVO_CHECK DAT_0055fd00;
extern COLOSSEUM_INFO DAT_00494d60;
extern unsigned char DAT_004be200[];
extern short DAT_004be55a;
extern unsigned char DAT_004be2fc;
extern short DAT_004be31a;
extern int DAT_004be31c;
extern unsigned char DAT_004be319;
extern short DAT_004be2e0;
extern unsigned int DAT_00552230;
extern unsigned char DAT_0055f8e7;
extern short DAT_0055f8f4;

extern "C" void Save_RestartData__13classSAVEDATAFv(classSAVEDATA *);
extern "C" void pl_body_reset__13classSAVEDATAFv(classSAVEDATA *);
extern "C" void init__16classSALVO_CHECKFv(classSALVO_CHECK *);
extern "C" void enable_check__16classSALVO_CHECKFv(classSALVO_CHECK *);
extern "C" void init__14classCOLOSSEUMFv(classCOLOSSEUM *);
extern "C" void area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(classCOLOSSEUM *, COLOSSEUM_INFO *, int);
void Survival_move(classAREA *, unsigned short, unsigned short);
void Colosseum_Ext_Cockpit(unsigned char, unsigned int, unsigned int, unsigned int);

static inline unsigned char item_lv(unsigned short kind)
{
    return (((kind >> 4) & 0xf) == 0 || ((kind >> 4) & 0xf) == 3) ? (unsigned char)0
         : (((kind >> 4) & 0xf) == 1 ? (unsigned char)1 : (unsigned char)2);
}

void area0f0_prog(classAREA *pArea, int rno)
{
    int j;
    int i;

    if (rno == 0) {
        if (DAT_004be31a == 0) {
            DAT_004be31c = 0;
            DAT_004be319 = 1;
            Save_RestartData__13classSAVEDATAFv(&DAT_005542c0);
            pl_body_reset__13classSAVEDATAFv(&DAT_00551c00);
            init__16classSALVO_CHECKFv(&DAT_0055fd00);
        }
        pArea->m10 = DAT_004be31c;
        DAT_00552230 |= 0x2000000;
        enable_check__16classSALVO_CHECKFv(&DAT_0055fd00);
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
        if (DAT_004be31a == 0) {
            area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(&DAT_0055f830, &DAT_00494d60, 1);
        } else {
            area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(&DAT_0055f830, &DAT_00494d60, 0);
        }
        DAT_0055f8e7 = 0;
        DAT_0055f8f4 = DAT_004be2e0;
    } else {
        Survival_move(pArea, 0, 5);
        Colosseum_Ext_Cockpit(9, DAT_004be31c, 0, 0);
    }
}

#endif
