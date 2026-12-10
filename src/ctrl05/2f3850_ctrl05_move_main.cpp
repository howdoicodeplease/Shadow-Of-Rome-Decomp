// Recovered from ctrl05.cpp: ctrl05_move_main at 0x2f3850, 620 bytes.
// big10 clean C

#ifndef RECOVERED_CTRL05_MOVE_MAIN_CPP
#define RECOVERED_CTRL05_MOVE_MAIN_CPP

// ctrl05_move_main  0x2f3850  (620 bytes)
// from ctrl05.cpp.  Timed demo control: at set frames switches the screen
// effect mode and its speed, and at the last one sprays blood from the
// target's neck.

#include "include/vu0.h"

class classCHARACTER;

class classCTRL {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
};

extern unsigned char DAT_004e4830;
extern volatile unsigned char DAT_004e4831;
extern float DAT_004e4834;
extern unsigned short DAT_0053e320;
extern classCHARACTER *DAT_0053e340;

unsigned int Set_blood_neck(classCHARACTER *, float *, unsigned int, unsigned int);
unsigned int Set_blood_neck2(classCHARACTER *, float *, unsigned int, unsigned int);

void ctrl05_move_main(classCTRL *pCtrl)
{
    classCHARACTER *pChar;
    sceVu0FVECTOR ofs;

    switch (pCtrl->mRno2) {
    case 0:
        if (DAT_0053e320 >= 357) {
            DAT_004e4830 = 2;
            DAT_004e4831 = 4;
            DAT_004e4834 = 1.0f / DAT_004e4831;
            pCtrl->mRno2++;
        }
        break;
    case 1:
        if (DAT_0053e320 >= 540) {
            DAT_004e4831 = 1;
            DAT_004e4830 = 0;
            DAT_004e4834 = 1.0f / DAT_004e4831;
            pCtrl->mRno2++;
        }
        break;
    case 2:
        if (DAT_0053e320 >= 654) {
            DAT_004e4830 = 2;
            DAT_004e4831 = 4;
            DAT_004e4834 = 1.0f / DAT_004e4831;
            pCtrl->mRno2++;
        }
        break;
    case 3:
        if (DAT_0053e320 >= 810) {
            pChar = DAT_0053e340;
            ofs[0] = 0.0f;
            ofs[1] = 30.0f;
            ofs[2] = 0.0f;
            ofs[3] = 1.0f;
            Set_blood_neck(pChar, ofs, 150, 8);
            Set_blood_neck2(pChar, ofs, 150, 8);
            pCtrl->mRno2++;
        }
        break;
    default:
        pCtrl->mRno1 = 2;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
        break;
    }
}

#endif
