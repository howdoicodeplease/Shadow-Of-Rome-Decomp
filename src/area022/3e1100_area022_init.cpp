// Recovered from area022.cpp: area022_init at 0x3e1100, 5600 bytes.
// big10 clean C

// area022_init at 0x3e1100, 5600 bytes.

#ifndef RECOVERED_AREA022_INIT_CPP
#define RECOVERED_AREA022_INIT_CPP

#include "include/vu0.h"

class classCTRL;
class classENEMY_MAN;
class classMODEL_BASE;
class classWEAPON;

class classSCENARIO {
public:
    unsigned char item_check(unsigned char lv, unsigned int no);
};

class classMODEL_BASE {
public:
    void parts_disp_off(int);
    void parts_disp_on(int);
};

class classWATER_SURFACE {
public:
    unsigned char _pad_0[2];
    signed char mDisp;              // +0x2
};

class classWATER_CTRL {
public:
    classWATER_SURFACE *get_water(float *);
};

struct A022_FREE {
    signed char mWear_no;           // +0x0
    unsigned char _pad_1[3];
    classWEAPON *pWep;              // +0x4
    int mTimer;                     // +0x8
};

class classAREA {
public:
    unsigned char _pad_0[16];
    signed char mFree[12];          // +0x10 (A022_FREE)
    unsigned char _pad_1c[0x3b - 0x1c];
    unsigned char m3b;              // +0x3b
};

extern sceVu0FVECTOR DAT_00567850;
extern short DAT_00488570[19][6];
extern short DAT_00488660[8][6];
extern classMODEL_BASE DAT_004c45d0;
extern classMODEL_BASE DAT_004c67f0;
extern classSCENARIO DAT_00551c00;
extern classENEMY_MAN DAT_004e7ce0;
extern classWATER_CTRL DAT_0055f7d0;
extern unsigned short DAT_004be338;
extern unsigned int DAT_00552240;
extern unsigned char DAT_004e74a5;

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" classCTRL *Virtual_wall_set_ex(int, int, float, float, float, short, float, float, float, int);
extern "C" int enemy_set_by_file(classENEMY_MAN *, int);

// The player character kind is bits 4..7 of the save word.
static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

// The item level is 0 for the two main characters, 1 for kind 1 and 2 otherwise.
static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

#define ITEM_CHECK(no) DAT_00551c00.item_check(pl_item_lv(), (no))
#define WEAR_COUNT(no) if (ITEM_CHECK(no)) pArea->mFree[0]++;

void area022_init(classAREA *pArea)
{
    short *pTbl;
    int cnt;
    A022_FREE *pAf;

    pArea->m3b = 1;
    pAf = (A022_FREE *)pArea->mFree;
    pAf->pWep = 0;
    pAf->mTimer = 0;
    DAT_00567850[0] = 203.0f;
    DAT_00567850[1] = 187.0f;
    DAT_00567850[2] = -104.0f;
    DAT_00567850[3] = 1.0f;
    se_call(0x30c00, 544, DAT_00567850, 0, 0, 0);
    se_call(0x200c00, 545, 0, 0, 0, 0);
    pTbl = DAT_00488570[0];
    for (cnt = 0; cnt <= 18; cnt++, pTbl += 6) {
        DAT_004c45d0.parts_disp_off(cnt);
        if (ITEM_CHECK(cnt + 146)) {
            DAT_004c45d0.parts_disp_on(cnt);
            Virtual_wall_set_ex(0, 32, pTbl[0], pTbl[1], pTbl[2], 0, pTbl[3], pTbl[4], pTbl[5], 0);
        }
    }
    pTbl = DAT_00488660[0];
    for (cnt = 0; cnt <= 7; cnt++, pTbl += 6) {
        DAT_004c67f0.parts_disp_off(cnt);
        if (ITEM_CHECK(cnt + 165)) {
            DAT_004c67f0.parts_disp_on(cnt);
            Virtual_wall_set_ex(0, 32, pTbl[0], pTbl[1], pTbl[2], 0, pTbl[3], pTbl[4], pTbl[5], 0);
        }
    }
    pArea->mFree[0] = 0;
    WEAR_COUNT(146)
    WEAR_COUNT(147)
    WEAR_COUNT(148)
    WEAR_COUNT(149)
    WEAR_COUNT(150)
    WEAR_COUNT(151)
    WEAR_COUNT(152)
    WEAR_COUNT(153)
    WEAR_COUNT(154)
    WEAR_COUNT(155)
    WEAR_COUNT(156)
    WEAR_COUNT(157)
    WEAR_COUNT(158)
    WEAR_COUNT(159)
    WEAR_COUNT(160)
    WEAR_COUNT(161)
    WEAR_COUNT(162)
    WEAR_COUNT(163)
    WEAR_COUNT(164)
    WEAR_COUNT(165)
    WEAR_COUNT(166)
    WEAR_COUNT(167)
    WEAR_COUNT(168)
    WEAR_COUNT(169)
    WEAR_COUNT(170)
    WEAR_COUNT(171)
    WEAR_COUNT(172)
    WEAR_COUNT(173)
    WEAR_COUNT(174)
    WEAR_COUNT(175)
    if (ITEM_CHECK(174)) {
        enemy_set_by_file(&DAT_004e7ce0, 0);
    }
    if (ITEM_CHECK(173)) {
        enemy_set_by_file(&DAT_004e7ce0, 1);
    }
    if (ITEM_CHECK(175)) {
        enemy_set_by_file(&DAT_004e7ce0, 2);
    }
    if (ITEM_CHECK(152)) {
        DAT_00552240 |= 0x80;
    }
    if (ITEM_CHECK(168)) {
        DAT_00552240 |= 0x100;
    }
    if (ITEM_CHECK(146)) {
        DAT_00552240 |= 0x200;
    }
    if (ITEM_CHECK(153)) {
        DAT_00552240 |= 0x400;
    }
    if (ITEM_CHECK(151)) {
        DAT_00552240 |= 0x800;
    }
    if (ITEM_CHECK(163)) {
        DAT_00552240 |= 0x1000;
    }
    if (!ITEM_CHECK(170)) {
        DAT_004e74a5 |= 2;
    }
    if (!ITEM_CHECK(152)) {
        classWATER_SURFACE *pWsf;
        sceVu0FVECTOR pos;
        pos[0] = -850.0f;
        pos[1] = 88.0f;
        pos[2] = 50.0f;
        pos[3] = 1.0f;
        pWsf = DAT_0055f7d0.get_water(pos);
        if (pWsf) {
            pWsf->mDisp = 0;
        }
        DAT_004e74a5 |= 4;
    }
    if (!ITEM_CHECK(160)) {
        classWATER_SURFACE *pWsf;
        sceVu0FVECTOR pos;
        pos[0] = -700.0f;
        pos[1] = 50.0f;
        pos[2] = -500.0f;
        pos[3] = 1.0f;
        pWsf = DAT_0055f7d0.get_water(pos);
        if (pWsf) {
            pWsf->mDisp = 0;
        }
    }
}

#endif
