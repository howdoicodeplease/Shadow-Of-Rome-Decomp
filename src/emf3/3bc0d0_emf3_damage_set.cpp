// Recovered from emf3.cpp: emf3_damage_set at 0x3bc0d0, 872 bytes.
// small clean C

// emf3_damage_set at 0x3bc0d0, 872 bytes.

#ifndef RECOVERED_EMF3_DAMAGE_SET_CPP
#define RECOVERED_EMF3_DAMAGE_SET_CPP

#include "include/vu0.h"

struct EMF3_FREE {
    unsigned char _pad_0[0x14];
    unsigned char m14; // +0x14
    unsigned char m15;
    unsigned char m16; // +0x16
    unsigned char m17; // +0x17
    unsigned char m18; // +0x18
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x38];
    unsigned long mCondition2_old; // +0x38
    unsigned char _pad_40[0x72];
    short mAng_y; // +0xb2
    unsigned char _pad_b4[0x2c];
    float (*mpWmat)[4]; // +0xe0
    unsigned char _pad_e4[0x384];
    unsigned short mDamage_dir; // +0x468
    unsigned char _pad_46a[4];
    unsigned char mCut_result; // +0x46e
    unsigned char _pad_46f[0x1f6];
    signed char mCom_damage_type; // +0x665
    unsigned char _pad_666[0xb8];
    signed char mDie_flag; // +0x71e
    unsigned char _pad_71f[0x19];
    unsigned char mRno[4]; // +0x738
    unsigned char _pad_73c[0x1e];
    short mDown_timer; // +0x75a
    unsigned char _pad_75c[0x244];
    EMF3_FREE mFree; // +0x9a0
};

extern int Dir_base_get(float (*)[4], int);
extern int Dir_face_get(int, int);
extern void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);

int emf3_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    EMF3_FREE *pFree;

    pEm->mDown_timer = 120;
    pEm->mRno[1] = 1;
    pFree = &pEm->mFree;
    pFree->m14 = 2;
    pFree->m17 = 0;
    switch (dmg_id) {
    case 0:
        Human_com_damage_set(pEm, 0, Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        break;
    case 1:
        Human_com_damage_set(pEm, 1, Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        break;
    case 2:
    case 25:
        pEm->mDie_flag = 3;
        Human_com_damage_set(pEm, 52, Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1, pEm->mDown_timer, 10, 0);
        break;
    case 3:
        pEm->mDie_flag = 3;
        Human_com_damage_set(pEm, 53, pEm->mCut_result % 3, pEm->mDown_timer, -1, 0);
        break;
    case 4:
        pEm->mDie_flag = 3;
        Human_com_damage_set(pEm, 55, 0, pEm->mDown_timer, -1, 0);
        break;
    case 5:
        pEm->mDie_flag = 3;
        Human_com_damage_set(pEm, 56, pEm->mCom_damage_type, 0, 10, 0);
        break;
    case 15:
        pEm->mDie_flag = 3;
        if (pEm->mCondition2_old & 8) {
            Human_com_damage_set(pEm, 54, pEm->mCom_damage_type, pEm->mDown_timer, 10, 0);
        } else {
            Human_com_damage_set(pEm, 54, 1, pEm->mDown_timer, 10, 0);
        }
        break;
    case 16:
        break;
    case 17:
        return 0;
    case 18:
        break;
    case 19:
        pFree->m16 = 1;
        pFree->m17 = 1;
        pFree->m18 = 0;
        Human_com_damage_set(pEm, 14, Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        break;
    case 20:
        *(int *)pEm->mRno = 259;
        Human_com_damage_set(pEm, 57, Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        break;
    case 8:
        Human_com_damage_set(pEm, 16, Dir_face_get(pEm->mAng_y, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        break;
    case 9:
        break;
    case 6:
    case 7:
        Human_com_damage_set(pEm, 15, Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    case 128:
        break;
    }
    return 1;
}

#endif
