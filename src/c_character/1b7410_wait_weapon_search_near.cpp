// Recovered from c_character.cpp: wait_weapon_search_near at 0x1b7410, 336 bytes.

// Recovered from c_character.cpp: classCHARACTER::wait_weapon_search_near at 0x1b7410, 336 bytes.
// Finds the nearest weapon lying in the world (visible, not held, waiting)
// within dist_max on the ground plane and between 200 below and 20 above
// the character. Returns it, or 0.

#ifndef RECOVERED_WAIT_WEAPON_SEARCH_NEAR_CPP
#define RECOVERED_WAIT_WEAPON_SEARCH_NEAR_CPP

#include "include/vu0.h"

class classWEAPON {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char _pad_1[0x1f];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    classWEAPON *pWep;
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90

    classWEAPON *wait_weapon_search_near(float dist_max);
};

extern WORK_MAN_LIST *DAT_004e69f0;

float Vu0_distance(float *, float *);

classWEAPON *classCHARACTER::wait_weapon_search_near(float dist_max)
{
    WORK_MAN_LIST *pList;
    classWEAPON *pWep;
    classWEAPON *pTg = 0;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    float dist_wep = 3.4028235e38f;
    float dist_xz;
    float dist_y;

    pList = DAT_004e69f0;
    while (pList != 0) {
        pWep = pList->pWep;
        if ((pWep->mBe_flag & 4) && !(pWep->mBe_flag & 8) && (pWep->mCondition & 1)) {
            dist_y = mPos[1] - pWep->mPos[1];
            if (dist_y > 20.0f || dist_y < -200.0f) {
                pList = pList->next;
                continue;
            }
            Vu0CopyVector(pos0, mPos);
            Vu0CopyVectorMove(pos1, pWep->mPos);
            pos0[1] = pos1[1] = 0.0f;
            dist_xz = Vu0_distance(pos0, pos1);
            if (dist_xz < dist_max && dist_xz < dist_wep) {
                pTg = pWep;
                dist_wep = dist_xz;
            }
        }
        pList = pList->next;
    }
    return pTg;
}

#endif
