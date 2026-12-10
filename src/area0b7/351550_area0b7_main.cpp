// Recovered from area0b7.cpp: area0b7_main at 0x351550, 976 bytes.

#ifndef RECOVERED_AREA0B7_MAIN_CPP
#define RECOVERED_AREA0B7_MAIN_CPP

class classSAVEDATA {
public:
    char pad0[0x948];
    unsigned int mFlag[4];
};
class classACT_ATR;
class classSCREFC;
struct SCREFC_HDR {
    char pad0[0x1c];
    unsigned int mRgba;
};

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
};

class classAREA {
public:
    unsigned char m0;
    unsigned char m1;
    char pad2[0xa - 2];
    short ma;
    char padc[0x10 - 0xc];
    SCREFC_HDR *mpEfc;
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
};

extern classSAVEDATA DAT_00551c00;
extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classSCREFC DAT_00547280;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be338;
extern unsigned char DAT_004be2f5;
extern unsigned short DAT_004be2e4;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_00552240;
extern unsigned int DAT_00552234;
extern unsigned char DAT_00552505;
extern unsigned char DAT_00552512;

extern "C" unsigned short get_scene_no(classSAVEDATA *, unsigned short);
extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" unsigned char item_check__13classSCENARIOFUcUi(classSAVEDATA *, unsigned char, unsigned int);
extern "C" void remove__11classSCREFCFP10SCREFC_HDR(classSCREFC *, SCREFC_HDR *);
void secall_clear(unsigned char);
void Torch_SE_Controler_0b7(int);
void Torch_SE_Controler_0b7_Small(int);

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

void area0b7_main(classAREA *pArea, int rno)
{
    SCREFC_HDR *pEfc = pArea->mpEfc;
    int i;

    switch (get_scene_no(&DAT_00551c00, DAT_004be2e8)) {
    case 0:
    case 2:
        Torch_SE_Controler_0b7(rno);
        Torch_SE_Controler_0b7_Small(rno);
        break;
    case 1:
        if (act_atr_check(&DAT_004e8080, 1, 5, 2, 255)) {
            DAT_004ea16c |= 0x8000;
            secall_clear(1);
        }
        Torch_SE_Controler_0b7(rno);
        Torch_SE_Controler_0b7_Small(rno);
        break;
    case 3:
        if (DAT_00552240 & 0x8000) {
            pArea->m0 = 255;
        }
        if (pArea->m0 == 0) {
            if (pArea->m1 == 0) {
                pArea->m1++;
                pArea->ma = 1;
            } else if (--pArea->ma == 0) {
                pArea->m0++;
                pArea->m1 = 0;
                DAT_004f0830.set(10, 255, 0);
                DAT_00552240 |= 0x8000;
            }
        }
        pArea->m17 += 128;
        for (i = 0; i < 4; i++) {
            if (DAT_00551c00.mFlag[(unsigned int)i >> 5] & (1 << (i & 31))) {
                pArea->m17 += 24;
            }
        }
        if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
            DAT_004be2f5 = 3;
            DAT_004ea16c |= 0x8000;
            remove__11classSCREFCFP10SCREFC_HDR(&DAT_00547280, pEfc);
        }
        if (item_check__13classSCENARIOFUcUi(&DAT_00551c00, pl_item_lv(), 138) == 1 && DAT_00552505 == 64) {
            DAT_00552234 |= 0x400000;
        }
        Torch_SE_Controler_0b7(rno);
        Torch_SE_Controler_0b7_Small(rno);
        break;
    case 4:
        if (act_atr_check(&DAT_004e8080, 1, 5, 2, 255)) {
            DAT_004be2f5 = 4;
            DAT_004be2e4 = 3;
            DAT_004ea16c |= 0x8000;
        }
        if (DAT_00552512) {
            DAT_004ea16c |= 0x8000;
        }
        Torch_SE_Controler_0b7(rno);
        Torch_SE_Controler_0b7_Small(rno);
        break;
    }
    if (pEfc) {
        if (pArea->m17 > pArea->m14) {
            pArea->m14 += 4;
            pArea->m15 += 4;
            pArea->m16 += 4;
        }
        pEfc->mRgba = (pArea->m16 << 16) + (pArea->m14 + (pArea->m15 << 8)) + 0x80000000;
    }
}

#endif
