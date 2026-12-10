// Recovered from area0b4.cpp: area0b4_prog at 0x347c50, 584 bytes.

#ifndef RECOVERED_AREA0B4_PROG_CPP
#define RECOVERED_AREA0B4_PROG_CPP

// Recovered from area0b4.cpp: area0b4_prog at 0x347c50, 584 bytes.
// Area 0b4 program. Step 0 starts the area's ambient sound (sound 2880 at a
// fixed point) plus a second sound, and sets up a virtual wall. Step 1 keeps
// the ambient sound going. While the area's state is 1, the event flag 64
// picks which of two action points is active (3/3 or 5/0), and touching
// action point 1/5 shows message 730, in style 3 when the option byte at
// 0x55140f is set.

#include "include/vu0.h"

class classAREA;
class classACT_ATR;
class classCTRL;
class classMESSAGE;

struct ACT_ATR_PARAM {
    unsigned char Act_id;
    unsigned char Act_type;
    unsigned char Shape;
    unsigned char Prio;
    unsigned short Flags;           // +0x4
};

extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern short DAT_004be2e0;
extern unsigned int DAT_00552230[];
extern unsigned char DAT_0055140f;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float * Fv, unsigned int flg, signed char Par0, unsigned char Par1);
classCTRL * Virtual_wall_set(int type, float x, float y, float z, short dir, float w, float h, float d, int flag);
extern "C" ACT_ATR_PARAM * data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int queue(classMESSAGE *, short, unsigned char, unsigned int);

void area0b4_prog(classAREA * pArea, int rno)
{
    sceVu0FVECTOR pos = { 400.0f, 0.0f, -2636.0f, 1.0f };
    ACT_ATR_PARAM * pAa;

    switch (rno) {
    case 0:
        se_call(0x100c00, 2880, pos, 0, 0, 0);
        break;
    case 1:
        se_call(0x100c00, 2880, pos, 4, 0, 0);
        break;
    }
    if (rno == 0) {
        se_call(0x260c00, 2881, 0, 0, 0, 0);
        Virtual_wall_set(0, 80.0f, -320.0f, -610.0f, 0, 15.0f, 300.0f, 150.0f, 0);
        return;
    }
    switch (DAT_004be2e0) {
    case 1:
        if (DAT_00552230[2] & 1) {
            pAa = data_get(&DAT_004e8080, 3, 3, 255);
            if (pAa != 0) {
                pAa->Flags |= 2;
            }
            pAa = data_get(&DAT_004e8080, 5, 0, 255);
            if (pAa != 0) {
                pAa->Flags &= ~2;
            }
        } else {
            pAa = data_get(&DAT_004e8080, 3, 3, 255);
            if (pAa != 0) {
                pAa->Flags &= ~2;
            }
            pAa = data_get(&DAT_004e8080, 5, 0, 255);
            if (pAa != 0) {
                pAa->Flags |= 2;
            }
        }
        if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
            queue(&DAT_004f0830, 730, DAT_0055140f ? 3 : 0, 0);
        }
        break;
    }
}

#endif
