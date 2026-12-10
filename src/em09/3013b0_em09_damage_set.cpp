// Recovered from em09.cpp: em09_damage_set at 0x3013b0, 820 bytes.
// small clean C

// em09_damage_set at 0x3013b0, 820 bytes.

#ifndef RECOVERED_EM09_DAMAGE_SET_CPP
#define RECOVERED_EM09_DAMAGE_SET_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char mBe_flag;
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[0x8d];
    float mPos[4]; // +0x90
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x520];
    classOBJ_MODEL *mpWeapon_hold; // +0x520

    int aux_control_start(classOBJ_MODEL *, void *, unsigned int, unsigned int);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2; // +0x30
    unsigned long mCondition2_old; // +0x38
    unsigned char _pad_40[0xa0];
    float (*mpWmat)[4]; // +0xe0
    unsigned char _pad_e4[0x384];
    unsigned short mDamage_dir; // +0x468
    unsigned char _pad_46a[0xa];
    classOBJ_MODEL *mpDamage_work; // +0x474
    unsigned char _pad_478[0xc];
    classCHARACTER *mpHold; // +0x484
    unsigned char _pad_488[4];
    signed char mHold_damage_flag; // +0x48c
    signed char mHold_damage_type; // +0x48d
    unsigned char _pad_48e[0x3f];
    signed char m4cd; // +0x4cd
    unsigned char _pad_4ce[0x250];
    signed char m71e; // +0x71e
    unsigned char _pad_71f[0x14];
    signed char m733; // +0x733
    unsigned char _pad_734[4];
    int m738; // +0x738
    unsigned char _pad_73c[0x266];
    unsigned char m9a2; // +0x9a2
};

extern int Dir_base_get(float (*)[4], int);
extern void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern void Human_damage_set_prepare(classEMNPC_EX *);
extern void Com_attack_aux_control(classCHARACTER *);

int em09_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    classCHARACTER *pChr;
    classOBJ_MODEL *pWep;

    pEm->m9a2 = Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1;
    switch (dmg_id) {
    case 0:
        pEm->m733 = -1;
        if (pEm->mCondition2_old & 0x100000008) {
            return 0;
        }
        pEm->m738 = 1;
        break;
    case 1:
        pEm->m738 = 1;
        break;
    case 2:
        pEm->m4cd = -1;
        pEm->m738 = 8;
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        pEm->m733 = -1;
        if (pEm->mCondition2_old & 0x100000008) {
            return 0;
        }
        break;
    case 15:
        pEm->m733 = -1;
        if (pEm->mCondition2_old & 0x100000008) {
            return 0;
        }
        pEm->m71e = 3;
        break;
    case 16:
        break;
    case 17:
        pEm->m738 = 7;
        break;
    case 8:
        pEm->m4cd = 10;
        pWep = pEm->mpDamage_work;
        if (pWep && pWep->mGroup == 4 && pWep->mId == 25) {
            se_call(0x14300600, (unsigned int)pWep, pWep->mPos, 0, 0, 0);
        }
        return 0;
    case 9:
        break;
    case 6:
        break;
    case 7:
        break;
    case 10:
        pEm->m733 = -1;
        pEm->m738 = 5;
        break;
    case 11:
        pEm->m733 = -1;
        pEm->m738 = ((Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1) << 24) + 6;
        break;
    case 12:
        pEm->m733 = -1;
        break;
    case 13:
        switch (pEm->mHold_damage_type) {
        case 0:
            if ((pEm->mCondition2 & 0x100000000) || (pEm->mCondition2_old & 0x100000000)) {
                pEm->m738 = 0x1000003;
                break;
            }
            pChr = pEm->mpHold;
            if (!pChr->mpWeapon_hold || pChr->mpWeapon_hold->mId != 198) {
                pEm->mHold_damage_flag = 0;
                return 0;
            }
            if (pChr->aux_control_start((classOBJ_MODEL *)pEm, (void *)Com_attack_aux_control, 0, 0) < 0) {
                pEm->mHold_damage_flag = 0;
                return 0;
            }
            pEm->m738 = 2;
            break;
        default:
            pEm->mHold_damage_flag = 0;
            return 0;
        }
        break;
    case 128:
        break;
    }
    Human_damage_set_prepare(pEm);
    return 1;
}

#endif
