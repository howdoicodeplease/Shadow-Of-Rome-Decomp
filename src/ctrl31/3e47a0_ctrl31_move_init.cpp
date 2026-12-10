// Recovered from ctrl31.cpp: ctrl31_move_init at 0x3e47a0, 220 bytes.

// Recovered from ctrl31.cpp: ctrl31_move_init at 0x3e47a0, 220 bytes.
// Resets the controller state to step 1, runs that step's handler, then
// lights fire effect 7 and the weapon blur on the four torch objects.

#ifndef RECOVERED_CTRL31_MOVE_INIT_CPP
#define RECOVERED_CTRL31_MOVE_INIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[9];
    unsigned char mWep_type;    // +0x9
};

struct WEP_BLUR_INIT_TBL {
    int m0;
    int m4;
};

class classCTRL {
public:
    unsigned char _pad_0[21];
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char mFree0; // +0x18
};

struct OBJ_TABLE {
    unsigned char _pad_0[712];
    classOBJ_MODEL *mpObj[4];
};

typedef void (*FN)(classCTRL *);

extern FN ctrl31_move_tbl[];
extern OBJ_TABLE DAT_0053e080;
extern WEP_BLUR_INIT_TBL DAT_00433410[];

unsigned int Set_Fire_ev(float *, classOBJ_MODEL *, unsigned char, unsigned char,
                         unsigned char, short, unsigned short, unsigned char, float);
unsigned int Set_obj_blur(classOBJ_MODEL *, WEP_BLUR_INIT_TBL *, unsigned char);

void ctrl31_move_init(classCTRL *pCtrl)
{
    sceVu0FVECTOR pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    classOBJ_MODEL *pObj;
    int i;

    pCtrl->mFree0 = 0;
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
    ctrl31_move_tbl[pCtrl->mRno1](pCtrl);
    for (i = 0; i < 4; i++) {
        pObj = DAT_0053e080.mpObj[i];
        Set_Fire_ev(pos, pObj, 1, 2, 7, -15, 4096, 0, 0.0f);
        Set_obj_blur(pObj, &DAT_00433410[pObj->mWep_type], 0);
    }
}

#endif
