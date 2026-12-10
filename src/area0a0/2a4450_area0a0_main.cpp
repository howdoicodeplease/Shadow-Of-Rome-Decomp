// Recovered from area0a0.cpp: area0a0_main at 0x2a4450, 868 bytes.
// area0a0_main

#ifndef RECOVERED_AREA0A0_MAIN_CPP
#define RECOVERED_AREA0A0_MAIN_CPP

#include "include/vu0.h"

class classACT_ATR;
class classAREA;
class classMODEL_BASE;
class classSAVEDATA;
class classTEX_ANM;

struct ACT_ATR_PARAM {
    unsigned char Act_id;
    unsigned char Act_type;
    unsigned char Shape;
    unsigned char Prio;
    unsigned short Flags;
};

struct POS_OBJ {
    unsigned char _pad_0[0x90];
    float mPos[4];
};

extern classTEX_ANM DAT_00550100;
extern classACT_ATR DAT_004e8080;
extern classSAVEDATA DAT_00551c00;
extern classAREA DAT_004ea0d0;
extern classMODEL_BASE DAT_004c45d0;
extern classMODEL_BASE DAT_004c67f0;
extern volatile unsigned int DAT_00552234;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned char DAT_00552526;
extern unsigned short DAT_004be2e8;
extern short DAT_004c8b62;
extern POS_OBJ * DAT_004e6e60;
extern short DAT_004f573e;

extern "C" void move(classTEX_ANM *);
extern "C" ACT_ATR_PARAM * data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" void parts_disp_auto(classMODEL_BASE *);
extern "C" void parts_disp_off(classMODEL_BASE *, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" void Se_kill(unsigned int, unsigned int);
extern "C" unsigned short get_scene_no(classSAVEDATA *, unsigned short);
extern "C" void Torch_SE_Controler_0a0(int);

void area0a0_main(classAREA * pArea, int rno)
{
    sceVu0FVECTOR pos = {-10.0f, 685.0f, -948.0f, 1.0f};
    classMODEL_BASE * pModel0;
    classMODEL_BASE * pModel1;
    unsigned short dir_y;
    ACT_ATR_PARAM * pAtr;

    move(&DAT_00550100);
    if (DAT_00552526 > 0) {
        if (DAT_00552505 < 17) {
            DAT_00552505 = 17;
            DAT_00552504 = 1;
            DAT_00552234 &= ~0x100000;
            DAT_00552234 &= ~0x200000;
            DAT_00552234 &= ~0x400000;
            DAT_00552234 &= ~0x800000;
            DAT_00552234 &= ~0x1000000;
            DAT_00552234 &= ~0x2000000;
        } else if (DAT_00552505 == 17 && DAT_00552504 <= 0) {
            DAT_00552504 = 1;
            DAT_00552234 &= ~0x2000000;
        }
        DAT_00552234 |= 0x400;
        if ((pAtr = data_get(&DAT_004e8080, 9, 0, 1))) {
            pAtr->Flags &= ~2;
        }
        if ((pAtr = data_get(&DAT_004e8080, 9, 0, 0))) {
            pAtr->Flags |= 2;
        }
    }
    pModel0 = &DAT_004c45d0;
    pModel1 = &DAT_004c67f0;
    dir_y = DAT_004c8b62 & 0xfff;
    parts_disp_auto(pModel0);
    parts_disp_auto(pModel1);
    if (DAT_004e6e60->mPos[2] <= 3200.0f) {
        if (dir_y < 768 || dir_y > 3328) {
            parts_disp_off(pModel0, 6);
            parts_disp_off(pModel0, 32);
            parts_disp_off(pModel0, 33);
            parts_disp_off(pModel1, 3);
        }
        if (!(DAT_004e6e60->mPos[0] < 525.0f)) {
            if (dir_y < 256 || dir_y > 3840) {
                parts_disp_off(pModel0, 5);
            }
        }
    }
    se_call(0xb0c00, 2561, pos, 4, 0, 0);
    if (DAT_004f573e == 5) {
        area_jump_req_set(&DAT_004ea0d0, 4, 15, 0, 255);
        Se_kill(0xb0c00, 2561);
    }
    switch (get_scene_no(&DAT_00551c00, DAT_004be2e8)) {
    case 1:
        Torch_SE_Controler_0a0(rno);
        break;
    }
}

#endif
