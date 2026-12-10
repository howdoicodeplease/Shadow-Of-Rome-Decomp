// Recovered from c_emnpc_core.cpp: Emnpc_dead at 0x24d0e0, 1080 bytes.
// fable2 clean C

// Recovered from c_emnpc_core.cpp: Emnpc_dead at 0x24d0e0, 1080 bytes.
// Dead enemy/NPC: drops its carried items around the body, waits for its
// turn to vanish, fades the body and weapons out and frees everything.

#ifndef RECOVERED_EMNPC_DEAD_CPP
#define RECOVERED_EMNPC_DEAD_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classEMNPC_CORE;

class classADJ_SCR {
public:
    char pad[4];
};

class classMODEL_BASE {
public:
    unsigned int mFlag; // +0x50 in the object
};

extern "C" void set_parts_all_semi(classMODEL_BASE *, unsigned long, unsigned int);

class classOBJ {
public:
    unsigned char _pad_0[80];
    classMODEL_BASE mModel; // +0x50
    unsigned char _pad_54[300];
    unsigned char mAlpha; // +0x180
};

class classWEAPON : public classOBJ {
};

static inline void alpha_set(classMODEL_BASE *pModel, unsigned char *pAlpha, int alpha)
{
    pModel->mFlag |= 0x100000;
    *pAlpha = alpha;
}

struct EMNPC_ITEM {
    signed char mFlag;
    unsigned char _pad_1;
    unsigned short mId;
    unsigned char _pad_4[4];
};

struct EMNPC_SQUAD {
    unsigned char _pad_0[1361];
    unsigned char m551; // +0x551
    short m552; // +0x552
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0; // +0x14
    unsigned char mRno1;
    unsigned char mRno2; // +0x16
    unsigned char mRno3;
    unsigned char _pad_18[24];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[24];
    classMODEL_BASE mModel; // +0x50
    unsigned char _pad_54[60];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[18];
    short mDir_y; // +0xb2
    unsigned char _pad_b4[204];
    unsigned char mAlpha; // +0x180
    unsigned char _pad_181[239];
    short m270; // +0x270
    unsigned char _pad_272[318];
    classADJ_SCR mAdj_scr; // +0x3b0
    unsigned char _pad_3b4[360];
    classWEAPON *mpWeapon[10]; // +0x51c
    EMNPC_SQUAD *mpSquad; // +0x544
    unsigned char _pad_548[104];
    EMNPC_ITEM mItem[4]; // +0x5b0
    signed char mItem_flag; // +0x5d0
    unsigned char _pad_5d1[3];
    signed char mItem_done; // +0x5d4
    unsigned char _pad_5d5[315];
    unsigned int m710; // +0x710
    unsigned int m714; // +0x714
    unsigned char _pad_718[24];
    signed char m730; // +0x730
    unsigned char _pad_731[71];
    short m778; // +0x778
    unsigned char _pad_77a[91];
    signed char m7d5; // +0x7d5
    unsigned char _pad_7d6[2];
    unsigned int m7d8; // +0x7d8
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[14];
    short mE; // +0xe
    unsigned char _pad_10[24];
    classEMNPC_CORE *mpVanish; // +0x28
    int pause_check() { return mE >= 0; }
    int vanish_check() { return mpVanish != 0; }
};


extern classADJ_SCR_MAN DAT_004c8a60;
extern classENEMY_MAN DAT_004e7ce0;
extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void weapon_release_check(classEMNPC_CORE *);
extern "C" float rad_get(classADJ_SCR *, int);
extern "C" void vertical_size_get(classADJ_SCR *, float *, float *, int);
extern "C" void RotVectorY(float *, float *, short);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);
extern "C" void Item_obj_set(unsigned int, float *, int);
extern "C" void set_parts_all_semi(classMODEL_BASE *, unsigned long, unsigned int);
extern "C" void vanish_set(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" void weapon_quit(classWEAPON *);

void Emnpc_dead(classEMNPC_CORE *pEm)
{
    int i;
    float pos[4];
    float floor[4];
    float ofs[4];

    switch (pEm->mRno2) {
    case 0:
        pEm->mCondition2 |= 0x1400000000UL;
        if (pEm->m7d5 == 0) {
            EMNPC_SQUAD *pSquad = pEm->mpSquad;
            if (pSquad != 0) {
                pSquad->m551 = 4;
                pSquad->m552 = 180;
            }
        }
        weapon_release_check(pEm);
        if (pEm->mItem_done == 0) {
            if (pEm->mItem_flag != 0) {
                ofs[0] = rad_get(&pEm->mAdj_scr, 0) - 5.0f;
                vertical_size_get(&pEm->mAdj_scr, &ofs[1], &ofs[2], 0);
                ofs[2] = 0.0f;
                ofs[3] = 1.0f;
                EMNPC_ITEM *pItem = pEm->mItem;
                for (i = 0; i < 4; i++, pItem++) {
                    if (pItem->mFlag != 0) {
                        RotVectorY(pos, ofs, RAND_STEP() & 0xfff);
                        sceVu0AddVector(pos, pos, pEm->mPos);
                        if (!Adj_scr_floor_height_check(&DAT_004c8a60, pos, floor, 0)) {
                            floor[1] = pEm->mPos[1];
                        }
                        pos[1] = 5.0f + floor[1];
                        Item_obj_set(pItem->mId, pos, pEm->mDir_y);
                    }
                }
            }
            pEm->mItem_done = 1;
        }
        pEm->mRno2 = 1;
        break;
    case 1:
        pEm->mCondition2 |= 0x1400000000UL;
        if (!(pEm->m710 & 0x200000) && DAT_004e7ce0.pause_check()) {
            if (pEm->m778 > 0) {
                pEm->m778--;
            }
            if (pEm->m778 <= 0) {
                if (!DAT_004e7ce0.vanish_check() || (pEm->m714 & 0x20)) {
                    DAT_004e7ce0.mpVanish = pEm;
                    pEm->mCondition2 |= 0x800000000UL;
                    pEm->mRno2 = 10;
                }
            }
        }
        break;
    case 10:
        pEm->m270 = 128;
        pEm->mRno2++;
        pEm->mModel.mFlag |= 8;
    case 11:
        pEm->m730 |= 1;
        pEm->mCondition2 |= 0xc00000000UL;
        if (!(pEm->m7d8 & 0x80000000)) {
            alpha_set(&pEm->mModel, &pEm->mAlpha, pEm->m270);
        }
        else {
            pEm->mModel.mFlag |= 0x200000;
            set_parts_all_semi(&pEm->mModel, ((unsigned long)pEm->m270 << 32) | 100, 32);
        }
        for (i = 0; i < 13; i++) {
            classWEAPON *pWep = pEm->mpWeapon[i];
            if (pWep != 0) {
                if (!(pEm->m7d8 & 0x80000000)) {
                    alpha_set(&pWep->mModel, &pWep->mAlpha, pEm->m270);
                }
                else {
                    pWep->mModel.mFlag |= 0x200000;
                    set_parts_all_semi(&pWep->mModel, ((unsigned long)pEm->m270 << 32) | 100, 32);
                }
            }
        }
        if (pEm->m270-- == 0) {
            pEm->mRno2++;
        }
        break;
    case 12:
        pEm->mCondition2 |= 0xc00000000UL;
        vanish_set(&DAT_004e7ce0, pEm);
        *(unsigned int *)&pEm->mRno0 = 2;
        for (i = 0; i < 13; i++) {
            if (pEm->mpWeapon[i] != 0) {
                weapon_quit(pEm->mpWeapon[i]);
            }
        }
        break;
    }
}

#endif
