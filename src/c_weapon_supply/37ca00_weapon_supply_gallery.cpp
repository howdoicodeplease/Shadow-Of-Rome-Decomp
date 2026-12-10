// Recovered from c_weapon_supply.cpp: weapon_supply_gallery at 0x37ca00, 1276 bytes.
// fable2 clean C

// Recovered from classWEAPON_SUPPLY::weapon_supply_gallery at 0x37ca00, 1276 bytes.
// The gallery throws a weapon into the arena: picks the supply point (random,
// fixed or nearest to the player), creates the weapon there and gives it a
// throw speed from the point's power setting.

#ifndef RECOVERED_WEAPON_SUPPLY_GALLERY_CPP
#define RECOVERED_WEAPON_SUPPLY_GALLERY_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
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
    unsigned char m0;
    unsigned char mGroup;
    unsigned char mId;
    unsigned char m3;
};

struct SUPPLY_POINT {
    float mPos[4];                  // +0x00
    unsigned short mPow_type;       // +0x10
    unsigned short mDir;            // +0x12
    unsigned char _pad_14[0x20 - 0x14];
};

struct WEAPON_SUPPLY_TBL {
    unsigned char _pad_0[0x10];
    unsigned char mType;            // +0x10
    unsigned char mPoint_num;       // +0x11
    unsigned char _pad_12[0x40 - 0x12];
};

struct SPEED_TBL {
    float f[3];
};

class classWEAPON_SUPPLY {
public:
    unsigned char _pad_0[12];
    WEAPON_SUPPLY_TBL *mpWep_supply; // +0xc
    unsigned char _pad_10[4];
    unsigned short mWep_supply_no;  // +0x14
    unsigned char _pad_16[0x38 - 0x16];
    short mMorning_star_cnt;        // +0x38
    void weapon_supply_gallery(SUPPLY_LIST *pSl, SUPPLY_POINT *pSp);
};

extern classWORK_MAN DAT_004e69e0;
extern SPEED_TBL DAT_00473850;
extern unsigned int DAT_004ec270;
extern unsigned short DAT_004be2e8;
extern short DAT_004be2e0;

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" float Vu0_distance(float *, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" classWEAPON *Weapon_set(int, int, int, float *, int, int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" float weapon_throw_spd_calc2(classWEAPON *, float *, float *, float, float, float, float, float, float *, int *);

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classWEAPON_SUPPLY::weapon_supply_gallery(SUPPLY_LIST *pSl, SUPPLY_POINT *pSp)
{
    WEAPON_SUPPLY_TBL *pWst;
    classPLAYER *pPl;
    classWEAPON *pWep;
    unsigned short i;
    unsigned short near_no;
    unsigned short throw_pow;
    float near_dist;
    float dist;
    int set_dir;
    float set_speed;
    SPEED_TBL set_speed_tbl;

    pWst = &mpWep_supply[mWep_supply_no];
    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    set_speed_tbl = DAT_00473850;

    switch (pWst->mType) {
    case 0:
    case 16:
    case 32:
        pSp += RAND_STEP() % pWst->mPoint_num;
        break;
    case 1:
    case 17:
    case 33:
        pSp += pWst->mPoint_num;
        break;
    case 2:
    case 18:
    case 34:
        for (i = 0; i < pWst->mPoint_num; i++) {
            dist = Vu0_distance(pSp[i].mPos, pPl->mPos);
            if (i == 0) {
                near_dist = dist;
                near_no = i;
            }
            else if (near_dist > dist) {
                near_dist = dist;
                near_no = i;
            }
        }
        pSp += near_no;
        break;
    }

    if (pSl->m0 == 255)
        return;

    if ((pWst->mType & 0xf0) == 32)
        set_dir = Dir_get(pSp->mPos[0], pSp->mPos[2], pPl->mPos[0], pPl->mPos[2]);
    else
        set_dir = pSp->mDir;

    if (pSl->mGroup == 5 && mMorning_star_cnt >= 2)
        return;

    pWep = Weapon_set(pSl->mGroup, pSl->mId, pSl->m3, pSp->mPos, set_dir, 0);
    if (!pWep)
        return;

    throw_param_set(pWep, 5, 0);
    if (DAT_004be2e8 == 16 && DAT_004be2e0 < 25)
        se_call(0x470c00, (unsigned int)pWep, pSp->mPos, 0, 0, 0);
    else
        se_call(0x44000c00, (unsigned int)pWep, pSp->mPos, 0, 0, 0);

    switch (pSp->mPow_type) {
    case 0:
        throw_pow = 0;
        break;
    case 1:
        throw_pow = 1;
        break;
    case 2:
        throw_pow = 2;
        break;
    case 3:
        throw_pow = RAND_STEP() % 3;
        break;
    case 4:
        throw_pow = (unsigned char)!(RAND_STEP() & 1);
        break;
    case 5:
        throw_pow = (RAND_STEP() & 1) ? 0 : 2;
        break;
    case 6:
        throw_pow = (RAND_STEP() & 1) ? 1 : 2;
        break;
    }

    set_speed = set_speed_tbl.f[throw_pow];
    switch (pWst->mType & 0xf0) {
    case 0:
        pWep->mThrow_spd = set_speed;
        pWep->mThrow_spd_y = set_speed;
        break;
    case 16:
        pWep->mThrow_spd = 0.0f;
        pWep->mThrow_spd_y = 0.0f;
        break;
    case 32:
        pWep->mThrow_spd = weapon_throw_spd_calc2(pWep, pSp->mPos, pPl->mPos, set_speed, 0.8f, 0.0f, 0.0f,
                                                  3.4028235e38f, 0, 0);
        pWep->mThrow_spd_y = set_speed;
        break;
    }
    pWep->m18 = 6;
}

#endif
