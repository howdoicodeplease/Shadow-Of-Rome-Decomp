// Recovered from area0c7.cpp: area0c7_parts_disp_set at 0x3dedb0, 508 bytes.
// area0c7_parts_disp_set

#ifndef RECOVERED_AREA0C7_PARTS_DISP_SET_CPP
#define RECOVERED_AREA0C7_PARTS_DISP_SET_CPP

// Recovered from area0c7.cpp: area0c7_parts_disp_set at 0x3dedb0, 508
// bytes. Shows or hides the parts of area 0c7's two scenery models from
// the story flags: three pairs of part sets switch over as flags are set.
// When the action attribute (0, 5, 1) is present it is marked used and an
// object (8, 41) is placed at (1300, -100, 1400).

#include "include/vu0.h"

class classACT_ATR;
class classMODEL_BASE;
class classWORK_MAN;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;          // +0x04
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x18];
    unsigned char m18;             // +0x18
    unsigned char _pad_19[0x390 - 0x19];
    sceVu0FVECTOR mInit_pos;       // +0x390
};

extern classMODEL_BASE * DAT_004c45c0;
extern classMODEL_BASE * DAT_004c67e0;
extern unsigned int DAT_0055223c;
extern unsigned int DAT_00552240;
extern int DAT_004e8080;
extern int DAT_004e69e0;

extern "C" void parts_disp_auto(classMODEL_BASE *, int);
extern "C" void parts_disp_off(classMODEL_BASE *, int);
extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" classOBJ_MODEL * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);

inline void act_atr_use(ACT_ATR_PARAM * pAtr)
{
    if (pAtr) {
        pAtr->mFlag |= 2;
    }
}

void area0c7_parts_disp_set(void)
{
    classMODEL_BASE * pModel0 = DAT_004c45c0;
    classMODEL_BASE * pModel1 = DAT_004c67e0;
    ACT_ATR_PARAM * pAtr;
    classOBJ_MODEL * pObj;

    if (!(DAT_0055223c & 0x80000000)) {
        parts_disp_auto(pModel0, 72);
        parts_disp_auto(pModel1, 30);
        parts_disp_off(pModel0, 71);
    } else {
        parts_disp_off(pModel0, 72);
        parts_disp_off(pModel1, 30);
        parts_disp_auto(pModel0, 71);
    }
    if (!(DAT_00552240 & 1)) {
        parts_disp_auto(pModel0, 30);
        parts_disp_auto(pModel0, 32);
        parts_disp_off(pModel0, 28);
        parts_disp_off(pModel0, 29);
        parts_disp_off(pModel0, 31);
    } else {
        parts_disp_off(pModel0, 30);
        parts_disp_off(pModel0, 32);
        parts_disp_auto(pModel0, 28);
        parts_disp_auto(pModel0, 29);
        parts_disp_auto(pModel0, 31);
    }
    if ((pAtr = act_atr_check((classACT_ATR *)&DAT_004e8080, 0, 5, 1, 255))) {
        act_atr_use(pAtr);
        if ((pObj = malloc((classWORK_MAN *)&DAT_004e69e0, 8, 41, 0, 0))) {
            sceVu0FVECTOR pos = {1300.0f, -100.0f, 1400.0f, 1.0f};

            sceVu0CopyVector(pObj->mInit_pos, pos);
            pObj->m18 = 4;
        }
    }
    if (!(DAT_00552240 & 0x40)) {
        parts_disp_auto(pModel0, 89);
        parts_disp_off(pModel0, 64);
    } else {
        parts_disp_off(pModel0, 89);
        parts_disp_auto(pModel0, 64);
    }
}

#endif
