// Recovered from wep_opt.cpp: Wp1e_prog at 0x26e8b0, 336 bytes.
// Wp1e prog

// Recovered from wep_opt.cpp: Wp1e_prog at 0x26e8b0, 336 bytes.
// Weapon 1e program. When the weapon's mode is 9 and its second mode is not
// 9, it spawns a controller at the weapon's position and an effect there.
// Weapon type 234 spawns controller 8 (its timer depends on the byte at
// 0x4be2fd), plays effect 81 and marks the weapon; any other type spawns
// controller 9, which takes the weapon's +0x388 value and a 60/2000 timer,
// and plays effect 78.

#ifndef RECOVERED_WP1E_PROG_CPP
#define RECOVERED_WP1E_PROG_CPP

#include "include/vu0.h"

class classEFFECT;
class classOBJ_MODEL;

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int kind, unsigned int type, unsigned int arg0, unsigned int arg1);
};

class classCTRL {
public:
    unsigned char _pad_0[0x18];
    unsigned char mEvent;           // +0x18
    unsigned char mEvent2;          // +0x19
    unsigned char _pad_1a[0x76];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x1d0];
    short mTimer0;                  // +0x270
    short mTimer1;                  // +0x272
    unsigned char _pad_274[0x10c];
    int mParam;                     // +0x380
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x2
    unsigned char _pad_3[0x18];
    unsigned char mFlag1b;          // +0x1b
    unsigned char _pad_1c[0x74];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x2e8];
    int mParam;                     // +0x388
    unsigned char _pad_38c[0xb];
    signed char mMode;              // +0x397
    signed char mMode2;             // +0x398
};

extern classWORK_MAN DAT_004e69e0;

classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);

void Wp1e_prog(classWEAPON *pWep)
{
    classCTRL *pCtrl;

    if (pWep->mMode != 9) {
        return;
    }
    if (pWep->mMode2 == 9) {
        return;
    }
    switch (pWep->mType) {
    default:
        pCtrl = (classCTRL *)DAT_004e69e0.malloc(12, 9, 2, 0);
        if (pCtrl != 0) {
            sceVu0CopyVector(pCtrl->mPos, pWep->mPos);
            pCtrl->mParam = pWep->mParam;
            pCtrl->mTimer0 = 60;
            pCtrl->mTimer1 = 2000;
            pCtrl->mEvent = 2;
            pCtrl->mEvent2 = 0;
        }
        Set_all_tbl_efc_pos(78, 1024, pWep->mPos);
        break;
    case 234:
        pCtrl = (classCTRL *)DAT_004e69e0.malloc(12, 8, 2, 0);
        if (pCtrl != 0) {
            sceVu0CopyVector(pCtrl->mPos, pWep->mPos);
            if (*(unsigned char *)0x4be2fd != 1) {
                pCtrl->mTimer0 = 240;
                pCtrl->mTimer1 = 300;
                pCtrl->mEvent = 0;
            } else {
                pCtrl->mTimer0 = 240;
                pCtrl->mTimer1 = 480;
                pCtrl->mEvent = 1;
            }
        }
        Set_all_tbl_efc_pos(81, 1024, pWep->mPos);
        pWep->mFlag1b = 1;
        break;
    }
}

#endif
