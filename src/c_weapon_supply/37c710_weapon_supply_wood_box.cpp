// Recovered from c_weapon_supply.cpp: weapon_supply_wood_box at 0x37c710, 740 bytes.
// weapon_supply_wood_box

#ifndef RECOVERED_WEAPON_SUPPLY_WOOD_BOX_CPP
#define RECOVERED_WEAPON_SUPPLY_WOOD_BOX_CPP

#include "include/vu0.h"

class classWORK_MAN;

class classCHARACTER {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x17];
    unsigned char m18;              // +0x18
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x90 - 0x1a];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x390 - 0xa0];
    float mSet_pos[3];              // +0x390
    unsigned char _pad_39c[0x3a2 - 0x39c];
    unsigned short mSet_rot;        // +0x3a2
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x8f];
    sceVu0FVECTOR mPos;             // +0x90
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;            // +0x0
    classEMNPC_CORE *pChar;         // +0x4
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList[16];
};

struct SUPPLY_LIST {
    unsigned char mKind;            // +0x0
    unsigned char mWep;             // +0x1
    unsigned char _pad_2[3];
    signed char mBox;               // +0x5
};

struct SUPPLY_POINT {
    sceVu0FVECTOR mPos;             // +0x0
    unsigned char _pad_10[2];
    unsigned short mRot;            // +0x12
    unsigned char _pad_14[0xc];
};

struct WEAPON_SUPPLY_TBL {
    unsigned char _pad_0[0x11];
    unsigned char mPoint_num;       // +0x11
    unsigned char _pad_12[0x2e];
};

class classWEAPON_SUPPLY {
public:
    unsigned char _pad_0[0xc];
    WEAPON_SUPPLY_TBL *mpTbl;       // +0xc
    unsigned char _pad_10[4];
    unsigned short mWep_supply_no;  // +0x14
    unsigned char _pad_16[0x40 - 0x16];
    classCHARACTER *mpBox[16];      // +0x40
    void weapon_supply_wood_box(SUPPLY_LIST * pSl, SUPPLY_POINT * pSp);
};

extern classWORK_MAN DAT_004e69e0;
extern sceVu0FMATRIX DAT_004d3ab0;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" unsigned int Get_area_gimmick(void);
extern "C" float Vu0_distance(float *, float *);
extern "C" classCHARACTER * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);

void classWEAPON_SUPPLY::weapon_supply_wood_box(SUPPLY_LIST * pSl, SUPPLY_POINT * pSp)
{
    WEAPON_SUPPLY_TBL * pWst;
    classPLAYER * pPl;
    WORK_MAN_LIST * pList;
    classEMNPC_CORE * pEm;
    classCHARACTER * pChar;
    sceVu0FVECTOR vec;
    short i;
    short near_no;
    float near_dist;
    float dist;
    int flag;

    pWst = &mpTbl[mWep_supply_no];
    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    near_dist = 100000.0f;
    near_no = -1;
    for (i = 0; i < pWst->mPoint_num; i++) {
        if (mpBox[i]) continue;
        Vu0CopyVector(vec, pSp[i].mPos);
        vec[3] = 200.0f;
        if (!(Vu0ViewClipFlag(DAT_004d3ab0, vec) & 0xf0)) continue;
        if (Get_area_gimmick() & 0x10000) {
            flag = 0;
            for (pList = DAT_004e69e0.mpList[2]; pList; pList = pList->next) {
                pEm = pList->pChar;
                if (pEm->mFlag & 8) continue;
                dist = Vu0_distance(pSp[i].mPos, pEm->mPos);
                dist = dist < 0.0f ? -dist : dist;
                if (dist < 150.0f) {
                    flag = 1;
                    break;
                }
            }
            if (flag) continue;
        }
        dist = Vu0_distance(pSp[i].mPos, pPl->mPos);
        if (!(near_dist <= dist)) {
            near_no = i;
            near_dist = dist;
        }
    }
    if (near_no < 0) return;
    pSp = &pSp[near_no];
    if (pSl->mKind == 255) return;
    pChar = malloc(&DAT_004e69e0, 8, pSl->mBox ? 24 : 14, 0, 0);
    if (pChar) {
        pChar->m18 = 1;
        pChar->m19 = pSl->mWep;
        pChar->mSet_pos[0] = pSp->mPos[0];
        pChar->mSet_pos[1] = pSp->mPos[1];
        pChar->mSet_pos[2] = pSp->mPos[2];
        pChar->mSet_rot = pSp->mRot;
        mpBox[near_no] = pChar;
    }
}

#endif
