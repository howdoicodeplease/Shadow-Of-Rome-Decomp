// Recovered from ctrl0a.cpp: ctrl0a_move_main at 0x328300, 288 bytes.
// ctrl0a_move_main: >= gives slti into v1 (> gives at)

#ifndef RECOVERED_CTRL0A_MOVE_MAIN_CPP
#define RECOVERED_CTRL0A_MOVE_MAIN_CPP

// ctrl0a_move_main (0x328300): starts a white-breath effect on the
// character, then keeps its effect flag in step with the model's and
// stops all such effects once the scene timer passes 6195.

#include "include/vu0.h"

class classOBJ_MODEL;

class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

struct CHAR_SUB {
    unsigned char _pad_0[0x9c];
    unsigned int mFlag;                 // +0x9c
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x218];
    CHAR_SUB *mpSub;                    // +0x218
    unsigned char _pad_21c[0x320 - 0x21c];
    unsigned int mEfc_flag;             // +0x320
};

class classCTRL {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno0;                // +0x15
    unsigned char mRno1;                // +0x16
    unsigned char mRno2;                // +0x17
};

void Set_white_breath(classOBJ_MODEL *, float *, unsigned int, unsigned short, float, unsigned int);

extern classEFC_SYS_COMMON DAT_004e7490;
extern classCHARACTER *DAT_0053e350;
extern unsigned short DAT_0053e320;

void ctrl0a_move_main(classCTRL *pCtrl)
{
    classCHARACTER *pChar;
    sceVu0FVECTOR pos;

    switch (pCtrl->mRno1) {
    case 0:
        pos[0] = 0.0f;
        pos[1] = -5.0f;
        pos[2] = 30.0f;
        pos[3] = 1.0f;
        Set_white_breath((classOBJ_MODEL *)DAT_0053e350, pos, 13, 32, 0.8f, 255);
        pCtrl->mRno1++;
        break;
    case 1:
        pChar = DAT_0053e350;
        if (pChar->mpSub->mFlag & 1) {
            pChar->mEfc_flag |= 1;
        } else {
            pChar->mEfc_flag &= ~1;
        }
        if (DAT_0053e320 >= 6196) {
            DAT_004e7490.quit(0x1000000, -1);
            pCtrl->mRno1++;
        }
        break;
    default:
        pCtrl->mRno0 = 2;
        pCtrl->mRno1 = 0;
        pCtrl->mRno2 = 0;
        break;
    }
}

#endif
