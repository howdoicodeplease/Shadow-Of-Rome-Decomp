// Recovered from em22.cpp: em22_cestvs_ck at 0x353ef0, 800 bytes.
// em22_cestvs_ck

#ifndef RECOVERED_EM22_CESTVS_CK_CPP
#define RECOVERED_EM22_CESTVS_CK_CPP

#include "include/vu0.h"

class classEFFECT;
class classOBJ_MODEL;
class classWORK_MAN;

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x40];
};

class classWEAPON {
public:
    unsigned char _pad_0[0x18];
    unsigned char m18;              // +0x18
    unsigned char _pad_19[0x90 - 0x19];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x244 - 0xa0];
    float mSpd_y;                   // +0x244
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[0x380 - 0x24c];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x3c0 - 0x384];
    sceVu0FVECTOR m3c0;             // +0x3c0
    short m3d0;                     // +0x3d0
    short m3d2;                     // +0x3d2
    short m3d4;                     // +0x3d4
};

struct EM22_FREE {
    unsigned char _pad_0[0x24];
    unsigned short mCestvs;         // +0x24
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x50 - 0x38];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_90[0x51c - 0x90];
    classWEAPON * mpWeapon[2];      // +0x51c
    unsigned char _pad_524[0x9a0 - 0x524];
    EM22_FREE mFree;                // +0x9a0
};

extern classWORK_MAN DAT_004e69e0;
extern int DAT_004ec270;

extern "C" int life_set(classWEAPON *, int, int);
extern "C" int get_parts_no(classMODEL_BASE *, unsigned int);
extern "C" void parts_disp_on(classMODEL_BASE *, int);
extern "C" void parts_disp_auto(classMODEL_BASE *, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" classWEAPON * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

unsigned char em22_cestvs_ck(classEMNPC_EX * pEm, short dmg)
{
    classWEAPON * pWep;
    EM22_FREE * pFree;
    unsigned char num1;
    unsigned char num2;
    unsigned char i;

    pFree = &pEm->mFree;
    if (pFree->mCestvs == 0) return 0;
    num1 = 0;
    for (i = 0; i < 16; i++) {
        if ((pFree->mCestvs >> i) & 1) {
            num1 = i;
            i = 16;
        }
    }
    num2 = num1;
    if (num2 < 8) {
        pWep = pEm->mpWeapon[0];
    } else {
        pWep = pEm->mpWeapon[1];
        num2 -= 8;
    }
    if (pWep) {
        life_set(pWep, 0, dmg);
        if (pWep->mLife <= 0) {
            if (num1 < 8) {
                pFree->mCestvs &= 0xffe0;
                parts_disp_on(&pEm->mModel, get_parts_no(&pEm->mModel, 0xb6059196));
                parts_disp_auto(&pEm->mModel, get_parts_no(&pEm->mModel, 0xbf041b29));
                pEm->mCondition2 |= 0x4000000000000UL;
            } else {
                pFree->mCestvs &= 0xe0ff;
                parts_disp_on(&pEm->mModel, get_parts_no(&pEm->mModel, 0xb705ae19));
                parts_disp_auto(&pEm->mModel, get_parts_no(&pEm->mModel, 0xb00191d0));
                pEm->mCondition2 |= 0x8000000000000UL;
            }
            return 1;
        }
        if (pWep->mLife < (4 - num2) * pWep->mLife_max / 5) {
            pEm->mCondition2 |= 0x2000000000000UL;
            se_call(0x23bc0600, (unsigned int)pWep, pWep->mPos, 0, 0, 0);
            Set_all_tbl_efc_pos(37, 2048, pWep->mPos);
            classWEAPON *pObj = malloc(&DAT_004e69e0, 4, 189, 0, 0);
            if (pObj) {
                Vu0CopyVector(pObj->m3c0, pWep->mPos);
                pObj->m3d0 = 0;
                pObj->m3d2 = RAND_STEP() & 0xfff;
                pObj->m3d4 = 0;
                throw_param_set(pObj, 5, 0);
                pObj->mSpd_y = 12.0f;
                pObj->mSpd_z = 5.0f;
                pObj->m18 = 6;
            }
            pFree->mCestvs &= ~(1 << num1);
            return 1;
        }
    }
    return 0;
}

#endif
