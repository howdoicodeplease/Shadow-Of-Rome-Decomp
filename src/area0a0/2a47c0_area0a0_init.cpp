// Recovered from area0a0.cpp: area0a0_init at 0x2a47c0, 688 bytes.
// area0a0_init

#ifndef RECOVERED_AREA0A0_INIT_CPP
#define RECOVERED_AREA0A0_INIT_CPP

// Recovered from area0a0.cpp: area0a0_init at 0x2a47c0, 688 bytes. Sets up
// area 0a0: starts its texture animations and opens one of two doors (by
// flag 10). On the first visit to stage 17 it clears flags 20-25. In scene
// 1 it starts two ambient sounds and the torch sounds. The second stage-17
// test compares an unsigned byte with 0 and can never pass; MWCC keeps it.

#include "include/vu0.h"

class classACT_ATR;
class classMODEL_BASE;
class classSAVEDATA;
class classTEX_ANM;
struct TEX_ANM_INIT_TBL;
struct TEX_ANM_WORK;

struct ACT_ATR_PARAM {
    unsigned char Act_id;
    unsigned char Act_type;
    unsigned char Shape;
    unsigned char Prio;
    unsigned short Flags;          // +0x04
};

class classAREA {
public:
    unsigned char _pad_0[0x3b];
    unsigned char m3b;             // +0x3b
};

extern classTEX_ANM DAT_00550100;
extern classACT_ATR DAT_004e8080;
extern classSAVEDATA DAT_00551c00;
extern classMODEL_BASE * DAT_004c67e0;
extern TEX_ANM_INIT_TBL DAT_0045c7e0[];
extern volatile unsigned int DAT_00552234;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned short DAT_004be2e8;

extern "C" TEX_ANM_WORK * init(classTEX_ANM *, classMODEL_BASE *, TEX_ANM_INIT_TBL *);
extern "C" ACT_ATR_PARAM * data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" unsigned short get_scene_no(classSAVEDATA *, unsigned short);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void Torch_SE_Controler_0a0(int);

void area0a0_init(classAREA * pArea, int rno)
{
    sceVu0FVECTOR pos = {-10.0f, 685.0f, -948.0f, 1.0f};
    ACT_ATR_PARAM * pAtr;

    pArea->m3b = 1;
    init(&DAT_00550100, DAT_004c67e0, DAT_0045c7e0);
    if (DAT_00552234 & 0x400) {
        if ((pAtr = data_get(&DAT_004e8080, 9, 0, 1))) {
            pAtr->Flags &= ~2;
        }
        if ((pAtr = data_get(&DAT_004e8080, 9, 0, 0))) {
            pAtr->Flags |= 2;
        }
    } else {
        if ((pAtr = data_get(&DAT_004e8080, 9, 0, 1))) {
            pAtr->Flags |= 2;
        }
        if ((pAtr = data_get(&DAT_004e8080, 9, 0, 0))) {
            pAtr->Flags &= ~2;
        }
    }
    if (DAT_00552505 < 17) {
        DAT_00552504 = 0;
        DAT_00552505 = 17;
        DAT_00552234 &= ~0x100000;
        DAT_00552234 &= ~0x200000;
        DAT_00552234 &= ~0x400000;
        DAT_00552234 &= ~0x800000;
        DAT_00552234 &= ~0x1000000;
        DAT_00552234 &= ~0x2000000;
    } else if (DAT_00552505 == 17 && DAT_00552504 < 0) { // never true
        DAT_00552504 = 0;
        DAT_00552234 &= ~0x2000000;
    }
    switch (get_scene_no(&DAT_00551c00, DAT_004be2e8)) {
    case 1:
        se_call(0xb0c00, 2561, pos, 0, 0, 0);
        se_call(0xc0c00, 2560, 0, 0, 0, 0);
        Torch_SE_Controler_0a0(rno);
        break;
    }
}

#endif
