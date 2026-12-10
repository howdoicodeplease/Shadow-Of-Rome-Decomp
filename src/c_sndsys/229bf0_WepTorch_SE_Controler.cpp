// Recovered from c_sndsys.cpp: WepTorch_SE_Controler at 0x229bf0, 200 bytes.

// Recovered from c_sndsys.cpp: WepTorch_SE_Controler at 0x229bf0, 200 bytes.
// Finds the lit torch (weapon kind 16 or 250 with flag bit 2) nearest the
// player position and records it in 0x507ecc for the torch sound effect.

#ifndef RECOVERED_WEPTORCH_SE_CONTROLER_CPP
#define RECOVERED_WEPTORCH_SE_CONTROLER_CPP

#include "include/vu0.h"

class classWEAPON {
public:
    unsigned char mFlag;
    unsigned char pad1;
    unsigned char mKind;
    unsigned char pad3[0x90 - 3];
    sceVu0FVECTOR mPos;
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    classWEAPON *pWep;
};

extern WORK_MAN_LIST *DAT_004e69f0;
extern float *DAT_00507e20;
extern classWEAPON *DAT_00507ecc;

float Fpu_distance(float *, float *);

void WepTorch_SE_Controler(void)
{
    float short_distance;
    float distance;
    sceVu0FVECTOR pl_pos;
    WORK_MAN_LIST *pList;
    classWEAPON *pWep;

    DAT_00507ecc = 0;
    short_distance = 1000.0f;
    for (pList = DAT_004e69f0; pList != 0; pList = pList->next) {
        pWep = pList->pWep;
        if (pWep->mKind == 16 || pWep->mKind == 250) {
            if (pWep->mFlag & 4) {
                Vu0CopyVector(pl_pos, DAT_00507e20);
                pl_pos[3] = 1.0f;
                distance = Fpu_distance(pl_pos, pWep->mPos);
                if (distance < short_distance) {
                    DAT_00507ecc = pWep;
                    short_distance = distance;
                }
            }
        }
    }
}

#endif
