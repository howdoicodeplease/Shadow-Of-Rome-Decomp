// Recovered from c_weapon_supply.cpp: weapon_supply_main04 at 0x37c010, 884 bytes.
// classWEAPON_SUPPLY::weapon_supply_main04 (from group3 draft): found==0, pPoint+=sel, (short)Dir_get into int, loop 2 reuses i/p

#ifndef RECOVERED_WEAPON_SUPPLY_MAIN04_CPP
#define RECOVERED_WEAPON_SUPPLY_MAIN04_CPP

// Matched by group2 from group3's draft (build/group3/37c010/wm4.cpp).
// classWEAPON_SUPPLY::weapon_supply_main04 at 0x37c010, 884 bytes
// (c_weapon_supply.cpp). Supply type 4 (thrown in from the stands): picks
// the drop point nearest the player among those on screen and in sight
// (or the nearest one at all), and unless that weapon is already in play
// throws it in from the point toward its landing spot, then waits 900
// frames.

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_MAN;
class classADJ_SCR_MAN;

class classMODEL_POS {
public:
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;             // +0x30
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    classMODEL_POS *mpModel;        // +0xe0
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char m2;               // +0x2
    unsigned char _pad_3[0x18 - 3];
    unsigned char m18;              // +0x18
    unsigned char _pad_19[0x244 - 0x19];
    float m244;                     // +0x244
    float m248;                     // +0x248
    void throw_param_set(int, classOBJ_MODEL *);
};

struct SUPPLY_LIST {
    unsigned char mKind;            // +0x0
    unsigned char mWep;             // +0x1
    unsigned char m2;               // +0x2
    unsigned char m3;               // +0x3
};

struct SUPPLY_POINT {
    sceVu0FVECTOR mFrom;            // +0x0
    sceVu0FVECTOR mTo;              // +0x10
};

struct WEAPON_SUPPLY_TBL {
    unsigned char _pad_0[0x30];
    SUPPLY_POINT *mpPoint;          // +0x30
    unsigned int mPoint_num;        // +0x34
    unsigned char _pad_38[0x40 - 0x38];
};

struct WEP_ATTR {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1;
    unsigned char mWep;             // +0x2
};

struct WEP_NODE {
    WEP_NODE *mpNext;               // +0x0
    WEP_ATTR *mpAttr;               // +0x4
};

class classWEAPON_SUPPLY {
public:
    unsigned char _pad_0[7];
    unsigned char m7;               // +0x7
    unsigned char _pad_8[4];
    WEAPON_SUPPLY_TBL *mpTbl;       // +0xc
    unsigned char _pad_10[4];
    unsigned short mWep_supply_no;  // +0x14
    unsigned char _pad_16[8];
    unsigned short m1e;             // +0x1e
    unsigned short m20;             // +0x20
    unsigned char _pad_22[0x30 - 0x22];
    SUPPLY_LIST *mpSl;              // +0x30
    unsigned char _pad_34[0x3a - 0x34];
    unsigned short m3a;             // +0x3a
    classWEAPON *mpWep;             // +0x3c
    void weapon_supply_main04();
};

extern classWORK_MAN DAT_004e69e0;
extern WEP_NODE *DAT_004e69f0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern unsigned short DAT_004be2e8;
extern short DAT_004be2e0;

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int Pos_screen_in_check(float *);
extern "C" unsigned int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" float Vu0_distance(float *, float *);
extern "C" int Dir_get(float, float, float, float);
extern "C" classWEAPON *Weapon_set(int, int, int, float *, int, int);
extern "C" float weapon_throw_spd_calc2(classWEAPON *, float *, float *, float, float, float, float, float, float *, int *);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classWEAPON_SUPPLY::weapon_supply_main04()
{
    WEAPON_SUPPLY_TBL *pWst;
    short found;
    SUPPLY_POINT *pPoint;
    SUPPLY_LIST *pSl;
    classPLAYER *pPl;
    short i;
    short sel;
    SUPPLY_POINT *p;
    WEP_NODE *pNode;
    classWEAPON *pWep;
    int dir;
    float dist;
    float min;

    pSl = mpSl;
    pWst = &mpTbl[mWep_supply_no];
    pPoint = pWst->mpPoint;
    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (m1e != 0) {
        m1e--;
        return;
    }
    sel = -1;
    if (pPoint == 0) {
        return;
    }
    found = 0;
    for (i = 0; i < pWst->mPoint_num; i++) {
        p = &pPoint[i];
        if (Pos_screen_in_check(p->mTo)) {
            if (!(Adj_scr_line_check(&DAT_004c8a60, 3, p->mTo, pPl->mpModel->mPos, 0, 0) & 3)) {
                dist = Vu0_distance(p->mTo, pPl->mPos);
                if (found == 0) {
                    sel = i;
                    found = 1;
                    min = dist;
                } else if (!(min <= dist)) {
                    sel = i;
                    min = dist;
                }
            }
        }
    }
    if (sel < 0) {
        for (i = 0; i < pWst->mPoint_num; i++) {
            p = &pPoint[i];
            dist = Vu0_distance(p->mTo, pPl->mPos);
            if (i == 0) {
                min = dist;
                sel = i;
            } else if (!(min <= dist)) {
                min = dist;
                sel = i;
            }
        }
    }
    pPoint += sel;
    dir = (short)Dir_get(pPoint->mFrom[0], pPoint->mFrom[2], pPoint->mTo[0], pPoint->mTo[2]);
    for (pNode = DAT_004e69f0; pNode != 0; pNode = pNode->mpNext) {
        if (!(pNode->mpAttr->mFlag & 8) && pNode->mpAttr->mWep == pSl->mWep) {
            return;
        }
    }
    pWep = Weapon_set(pSl->mWep, pSl->m2, pSl->m3, pPoint->mFrom, dir, 0);
    if (pWep != 0) {
        pWep->throw_param_set(5, 0);
        if (DAT_004be2e8 == 16 && DAT_004be2e0 < 25) {
            se_call(0x470c00, (unsigned int)pWep, pPoint->mFrom, 0, 0, 0);
        } else {
            se_call(0x44000c00, (unsigned int)pWep, pPoint->mFrom, 0, 0, 0);
        }
        pWep->m244 = weapon_throw_spd_calc2(pWep, pPoint->mFrom, pPoint->mTo, 20.0f, 0.8f, 0.0f, 0.0f, 3.4028235e+38f, 0, 0);
        pWep->m248 = 20.0f;
        pWep->m18 = 6;
        mpWep = pWep;
        m3a = mpWep->m2;
    }
    m7 = 1;
    m20 = 900;
}

#endif
