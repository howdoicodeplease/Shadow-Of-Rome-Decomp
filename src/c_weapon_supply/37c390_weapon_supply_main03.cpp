// Recovered from c_weapon_supply.cpp: weapon_supply_main03 at 0x37c390, 884 bytes.
// tooling clean C

#ifndef RECOVERED_WEAPON_SUPPLY_MAIN03_CPP
#define RECOVERED_WEAPON_SUPPLY_MAIN03_CPP

// classWEAPON_SUPPLY::weapon_supply_main03 at 0x37c390 (884 bytes,
// c_weapon_supply.cpp). Throws the queued appeal weapon from the audience
// supply point nearest the player (preferring points on screen with a clear
// line to the player) towards that point's target.

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_MAN;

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
    unsigned char _pad_0[0x18];
    unsigned char m18;              // +0x18
    unsigned char _pad_19[0x244 - 0x19];
    float mThrow_spd;               // +0x244
    float mThrow_spd_y;             // +0x248
};

struct SUPPLY_LIST {
    unsigned char mKind;            // +0x0
    unsigned char mWep;             // +0x1
    unsigned char mId;              // +0x2
    unsigned char m3;               // +0x3
};

struct AUDMAX_SUPPLY_POS {
    sceVu0FVECTOR mPos;             // +0x00
    sceVu0FVECTOR mTgt;             // +0x10
};

struct WEAPON_SUPPLY_TBL {
    unsigned char _pad_0[0x30];
    AUDMAX_SUPPLY_POS *mpAsp;       // +0x30
    unsigned int mAsp_num;          // +0x34
    unsigned char _pad_38[0x40 - 0x38];
};

class classWEAPON_SUPPLY {
public:
    unsigned char _pad_0[7];
    unsigned char m7;               // +0x7
    unsigned char _pad_8[4];
    WEAPON_SUPPLY_TBL *mpTbl;       // +0xc
    unsigned char _pad_10[4];
    unsigned short mWep_supply_no;  // +0x14
    unsigned char _pad_16[0x1e - 0x16];
    unsigned short m1e;             // +0x1e
    unsigned short m20;             // +0x20
    unsigned char _pad_22[2];
    signed char m24[3];             // +0x24
    unsigned char _pad_27[0x30 - 0x27];
    SUPPLY_LIST *mpSl;              // +0x30
    short m34;                      // +0x34
    short m36;                      // +0x36
    void weapon_supply_main03(void);
};

extern classWORK_MAN DAT_004e69e0;
extern int DAT_004c8a60;
extern unsigned short DAT_004be2e8;
extern short DAT_004be2e0;

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int Pos_screen_in_check(float *);
extern "C" int Adj_scr_line_check(void *, unsigned int, float *, float *, float *, void *);
extern "C" float Vu0_distance(float *, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" classWEAPON *Weapon_set(int, int, int, float *, int, int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" float weapon_throw_spd_calc2(classWEAPON *, float *, float *, float, float, float, float, float, float *, int *);

void classWEAPON_SUPPLY::weapon_supply_main03(void)
{
    WEAPON_SUPPLY_TBL *pWst;
    AUDMAX_SUPPLY_POS *pAsp;
    SUPPLY_LIST *pSl;
    classPLAYER *pPl;
    classWEAPON *pWep;
    short i;
    short near_no;
    short first_flag;
    float near_dist;
    float dist;
    unsigned int result;
    int set_dir;

    pWst = &mpTbl[mWep_supply_no];
    pSl = mpSl;
    pAsp = pWst->mpAsp;
    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (m1e) {
        m1e--;
        return;
    }
    near_no = -1;
    if (!pAsp) return;
    first_flag = 0;
    for (i = 0; i < pWst->mAsp_num; i++) {
        if (!Pos_screen_in_check(pAsp[i].mTgt)) continue;
        result = Adj_scr_line_check(&DAT_004c8a60, 3, pAsp[i].mTgt, pPl->mpModel->mPos, 0, 0);
        if (result & 3) continue;
        dist = Vu0_distance(pAsp[i].mTgt, pPl->mPos);
        if (first_flag == 0) {
            near_no = i;
            first_flag = 1;
            near_dist = dist;
        } else if (!(near_dist <= dist)) {
            near_no = i;
            near_dist = dist;
        }
    }
    if (near_no < 0) {
        for (i = 0; i < pWst->mAsp_num; i++) {
            dist = Vu0_distance(pAsp[i].mTgt, pPl->mPos);
            if (i == 0) {
                near_dist = dist;
                near_no = i;
            } else if (!(near_dist <= dist)) {
                near_dist = dist;
                near_no = i;
            }
        }
    }
    pAsp = &pAsp[near_no];
    set_dir = Dir_get(pAsp->mPos[0], pAsp->mPos[2], pAsp->mTgt[0], pAsp->mTgt[2]);
    pWep = Weapon_set(pSl->mWep, pSl->mId, pSl->m3, pAsp->mPos, set_dir, 0);
    if (pWep) {
        throw_param_set(pWep, 5, 0);
        if (DAT_004be2e8 == 16 && DAT_004be2e0 < 25)
            se_call(0x470c00, (unsigned int)pWep, pAsp->mPos, 0, 0, 0);
        else
            se_call(0x44000c00, (unsigned int)pWep, pAsp->mPos, 0, 0, 0);
        pWep->mThrow_spd = weapon_throw_spd_calc2(pWep, pAsp->mPos, pAsp->mTgt, 20.0f, 0.8f, 0.0f, 0.0f,
                                                  3.4028235e38f, 0, 0);
        pWep->mThrow_spd_y = 20.0f;
        pWep->m18 = 6;
        switch (pSl->mWep) {
        case 37:
        case 38:
        case 39:
            if (pSl->mKind == 4 && m36 >= 0)
                m24[m36]--;
            break;
        }
    }
    m7 = 1;
    m20 = 900;
}

#endif
