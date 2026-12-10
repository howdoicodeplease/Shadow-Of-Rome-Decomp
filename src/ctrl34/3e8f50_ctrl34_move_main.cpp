// Recovered from ctrl34.cpp: ctrl34_move_main at 0x3e8f50, 1128 bytes.
// ctrl34_move_main

#ifndef RECOVERED_CTRL34_MOVE_MAIN_CPP
#define RECOVERED_CTRL34_MOVE_MAIN_CPP

#include "include/vu0.h"

class classCHARACTER {
public:
    unsigned char mFlag;           // +0x0
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    void *mpMotion;                // +0x21c
    unsigned char _pad_220[0x382 - 0x220];
    short mLife;                   // +0x382
    unsigned char _pad_384[0x3a6 - 0x384];
    short mSe_flag;                // +0x3a6
    unsigned char _pad_3a8[0x474 - 0x3a8];
    int m474;
    int m478;
    int m47c;
    int m480;
    unsigned char _pad_484[0x4c8 - 0x484];
    signed char m4c8;              // +0x4c8
    unsigned char _pad_4c9[4];
    signed char m4cd;              // +0x4cd
    unsigned char _pad_4ce[0x6c2 - 0x4ce];
    unsigned char mPad_no;         // +0x6c2
    unsigned char _pad_6c3[0x74f - 0x6c3];
    signed char m74f;              // +0x74f
};
typedef classCHARACTER classPLAYER;
typedef classCHARACTER classEMNPC_CORE;

struct CTRL34_FREE {
    classCHARACTER *pObj;
    float radius;
};

class classCTRL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x3b0 - 0xa0];
    CTRL34_FREE mFree;             // +0x3b0
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    classCHARACTER *pChar;
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList[16];
};

class classVIB;

extern classWORK_MAN DAT_004e69e0;
extern classVIB DAT_004b1ba4 __attribute__((section(".sdata")));

extern "C" float sqrtf(float);
extern "C" void com_damage_life_set(classCHARACTER *, int);
extern "C" void Se_kill(unsigned int, classCHARACTER *);
extern "C" void se_call(unsigned int, classCHARACTER *, float *, unsigned int, signed char, unsigned char);
extern "C" signed char set_common_vib(classVIB *, unsigned char, unsigned char, signed char);
extern "C" int kill_req(classEMNPC_CORE *);

void ctrl34_move_main(classCTRL * pCtrl)
{
    CTRL34_FREE *pFree = &pCtrl->mFree;
    WORK_MAN_LIST *pList;
    classPLAYER *pPl;
    classEMNPC_CORE *pEm;
    float dist;
    int se_flag;

    pFree->radius += 0.043055557f;
    if (pFree->radius >= 465.0f) pFree->radius = 465.0f;
    pFree->pObj->mPos[1] = pFree->radius;
    for (pList = DAT_004e69e0.mpList[0]; pList; pList = pList->next) {
        pPl = pList->pChar;
        if ((pPl->mFlag & 4) && !(pPl->mFlag & 8) && pPl->mpMotion && !pPl->m4c8
            && (dist = sqrtf((pPl->mPos[0] - pCtrl->mPos[0]) * (pPl->mPos[0] - pCtrl->mPos[0])
                           + (pPl->mPos[2] - pCtrl->mPos[2]) * (pPl->mPos[2] - pCtrl->mPos[2]))) < pFree->radius) {
            if (dist < 0.33333334f * pFree->radius) {
                com_damage_life_set(pPl, 2);
            } else {
                com_damage_life_set(pPl, 1);
            }
            se_flag = 1;
        } else {
            se_flag = 0;
        }
        if (pPl->m4cd) {
            if (se_flag && (pPl->mSe_flag & 0x100)) pPl->mSe_flag |= 0x4000;
        } else {
            if (pPl->mSe_flag & 0x4000) {
                se_flag = 1;
                pPl->mSe_flag &= ~0x4000;
                pPl->mSe_flag |= 0x100;
            }
            if (!se_flag) {
                Se_kill(0x33f0c00, pPl);
                pPl->mSe_flag &= ~0x100;
            }
        }
        if (se_flag) {
            if (!(pPl->mSe_flag & 0x100)) {
                se_call(0x33f0c00, pPl, pPl->mPos, 0, 0, 0);
                pPl->mSe_flag |= 0x100;
            }
            set_common_vib(&DAT_004b1ba4, pPl->mPad_no, 2, 1);
        } else {
            Se_kill(0x33f0c00, pPl);
            pPl->mSe_flag &= ~0x100;
        }
    }
    for (pList = DAT_004e69e0.mpList[2]; pList; pList = pList->next) {
        pEm = pList->pChar;
        if ((pEm->mFlag & 4) && !(pEm->mFlag & 8) && pEm->mpMotion && !pEm->m4c8 && !pEm->m74f
            && (dist = sqrtf((pEm->mPos[0] - pCtrl->mPos[0]) * (pEm->mPos[0] - pCtrl->mPos[0])
                           + (pEm->mPos[2] - pCtrl->mPos[2]) * (pEm->mPos[2] - pCtrl->mPos[2]))) < pFree->radius) {
            if (dist < 0.33333334f * pFree->radius) {
                com_damage_life_set(pEm, 2);
            } else {
                com_damage_life_set(pEm, 1);
            }
            if (pEm->mLife < 0) {
                pEm->m47c = 0;
                pEm->m480 = 0;
                pEm->m474 = 0;
                pEm->m478 = 0;
                kill_req(pEm);
            }
            se_flag = 1;
        } else {
            se_flag = 0;
        }
        if (pEm->m4cd) {
            if (se_flag && (pEm->mSe_flag & 0x100)) pEm->mSe_flag |= 0x4000;
        } else {
            if (pEm->mSe_flag & 0x4000) {
                se_flag = 1;
                pEm->mSe_flag &= ~0x4000;
                pEm->mSe_flag |= 0x100;
            }
            if (!se_flag) {
                Se_kill(0x53f0c00, pEm);
                pEm->mSe_flag &= ~0x100;
            }
        }
        if (se_flag) {
            if (!(pEm->mSe_flag & 0x100)) {
                se_call(0x53f0c00, pEm, pEm->mPos, 0, 0, 0);
                pEm->mSe_flag |= 0x100;
            }
        } else {
            Se_kill(0x53f0c00, pEm);
            pEm->mSe_flag &= ~0x100;
        }
    }
}

#endif
